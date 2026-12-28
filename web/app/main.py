"""Web routes. The rules live in course.py and rewards.py."""
import datetime
from contextlib import asynccontextmanager
from urllib.parse import urlparse

from fastapi import FastAPI, Request
from fastapi.responses import FileResponse, JSONResponse
from fastapi.staticfiles import StaticFiles
from markdown_it import MarkdownIt
from pydantic import BaseModel, Field

from . import clock, content, course, db, grader, rewards, runner_client, settings

markdown = MarkdownIt("commonmark", {"html": False}).enable("table")
LOCAL_NAMES = {"127.0.0.1", "localhost", "testserver"}
MAX_CODE = 100_000


@asynccontextmanager
async def start(_):
    db.open_db()
    with db.transaction():
        rewards.earn("gems", settings.START_GEMS, "welcome", "Welcome gift")
    yield


app = FastAPI(lifespan=start, docs_url=None, redoc_url=None, openapi_url=None)


@app.middleware("http")
async def only_this_computer(request: Request, call_next):
    """Stop other websites open in your browser from talking to this app."""
    origin = request.headers.get("origin")
    if request.url.hostname not in LOCAL_NAMES or (
            origin and urlparse(origin).netloc != request.headers.get("host")):
        return JSONResponse({"error": "Only local requests are allowed."}, 403)
    response = await call_next(request)
    response.headers["Cache-Control"] = "no-cache"
    response.headers["Content-Security-Policy"] = (
        "default-src 'self'; style-src 'self' 'unsafe-inline'; img-src 'self' data:")
    return response


@app.exception_handler(course.Refused)
async def refused(_, error):
    return JSONResponse({"error": str(error)}, 409)


@app.exception_handler(runner_client.RunnerDown)
async def runner_down(_, error):
    return JSONResponse({"error": f"{error} Try ./heapbound up again."}, 503)


class Answer(BaseModel):
    mode: str = Field("learn", pattern="^(learn|review|warmup|fight)$")
    answer: str = Field("", max_length=MAX_CODE)


class RunRequest(BaseModel):
    code: str = Field(max_length=MAX_CODE)
    input: str = Field("", max_length=MAX_CODE)


class Limit(BaseModel):
    limit: int | None = None


class Setting(BaseModel):
    muted: bool | None = None
    theme: str | None = None


# --- reading ------------------------------------------------------------------

@app.get("/api/health")
def health():
    return {"ok": True}


def day_status(day, now):
    saved = db.row("SELECT * FROM days WHERE day=?", day)
    if saved and saved["finished"]:
        return "finished"
    return "current" if day == now else "locked"


@app.get("/api/state")
def state():
    with db.transaction():
        rewards.settle_streak()
        course.choose_quests()
        now, fight, xp = course.current_day(), course.active_fight(), rewards.total("xp")
        finished = db.value("SELECT COUNT(*) FROM days WHERE finished IS NOT NULL")
        return {
            "xp": xp, **rewards.level_info(xp), "gems": rewards.total("gems"),
            "combo": rewards.combo(), "combo_factor": rewards.combo_factor(rewards.combo()),
            "boost": rewards.boost_left(), "streak": rewards.streak_info(),
            "quests": rewards.quests(), "day": now, "days_finished": finished,
            "days_total": len(content.days()),
            "finished_today": db.value("SELECT COUNT(*) FROM days WHERE finished=?", clock.today().isoformat()),
            "reviews": [brief(e) for e in course.review_queue()],
            "warmup": brief(course.warm_up()),
            "chests": db.rows("SELECT id, label FROM chests WHERE opened IS NULL"),
            "inventory": {i: rewards.has(i) for i in settings.ITEMS},
            "fight": fight and fight["day"], "muted": db.get_meta("muted", "0") == "1",
            "theme": db.get_meta("theme", "slate"),
        }


def brief(ex_id):
    if not ex_id:
        return None
    exercise, saved = content.exercise(ex_id), course.state_of(ex_id)
    return {"id": ex_id, "title": exercise["title"], "kind": exercise["kind"], "day": exercise["day"],
            "status": saved["status"], "xp": settings.XP[exercise["kind"]], "tests": len(exercise["tests"])}


@app.get("/api/map")
def course_map():
    with db.transaction():
        now = course.current_day()
        return [{"day": d["day"], "title": d["title"], "topic": d["topic"], "type": d["type"],
                 "boss": d["boss"], "status": day_status(d["day"], now),
                 "solved": sum(course.state_of(e)["status"] == "solved" for e in d["exercises"]),
                 "exercises": len(d["exercises"])} for d in content.days().values()]


@app.get("/api/day/{day}")
def one_day(day: int):
    with db.transaction():
        if not course.is_open(day):
            raise course.Refused("That day is still locked.")
        info = content.days()[day]
        saved = db.row("SELECT * FROM days WHERE day=?", day)
        return {**{k: info[k] for k in ("day", "title", "topic", "type", "boss", "practice")},
                "html": markdown.render(info["body"]), "status": day_status(day, course.current_day()),
                "lesson_read": bool(saved and saved["lesson_read"]),
                "exercises": [brief(e) for e in info["exercises"]],
                "fight": course.fight_view(day) if info["type"] != "lesson" else None}


@app.get("/api/exercise/{ex_id}")
def one_exercise(ex_id: str, mode: str = "learn"):
    with db.transaction():
        exercise = course.find(ex_id)
        saved, review = course.state_of(ex_id), course.open_review(ex_id)
        fresh = mode in ("review", "warmup")
        target = review if mode == "review" and review else saved
        draft = (review or {}).get("draft") if mode == "review" else saved["draft"] if not fresh else None
        used = 0 if mode in ("warmup", "fight") else target["hints"]
        waiting = db.value("SELECT due FROM reviews WHERE exercise=? AND done IS NULL", ex_id)
        return {**brief(ex_id), "html": markdown.render(exercise["prompt"]), "starter": exercise["starter"],
                "draft": draft, "fails": target["fails"], "limit": saved["attempt_limit"],
                "can_limit": saved["status"] == "open" and mode == "learn" and not db.value(
                    "SELECT 1 FROM submissions WHERE exercise=?", ex_id),
                "hints": exercise["hints"][:used], "hints_total": len(exercise["hints"]),
                "revealed": bool(saved["revealed"]), "review_due": waiting,
                "has_harness": bool(exercise["harness"]),
                "sample": exercise["tests"][0]["in"] if exercise["kind"] != "predict" else "",
                "last": db.value("SELECT code FROM submissions WHERE exercise=? AND ok=1 ORDER BY id DESC", ex_id)
                if saved["status"] == "solved" and not fresh else None,
                "prices": settings.PRICES, "solution_after": settings.SOLUTION_AFTER_FAILS}


@app.get("/api/profile")
def profile():
    with db.transaction():
        return {"achievements": rewards.achievements(), "weeks": rewards.leaderboard(),
                "passes": rewards.count("pass"), "writes": rewards.count("write"),
                "best_combo": int(db.get_meta("best_combo", 0)), "best_streak": rewards.streak_info()["best"]}


@app.get("/api/shop")
def shop():
    with db.transaction():
        owned = {t for t in settings.THEMES if t == "slate" or rewards.has(f"theme:{t}")}
        return {"items": [{"key": k, "name": n, "text": t, "price": settings.PRICES[k], "owned": rewards.has(k)}
                          for k, (n, t) in settings.ITEMS.items()],
                "themes": [{"key": k, "name": n, "price": p, "owned": k in owned}
                           for k, (n, p) in settings.THEMES.items()],
                "max_freezes": settings.MAX_FREEZES}


# --- doing ----------------------------------------------------------------------

def celebrate(action):
    """Run an action, then report quests, achievements and level-ups it caused."""
    with db.transaction():
        level, gained = rewards.level_info()["level"], {"xp": 0}
        gained["xp"] = action() or 0
        now = course.current_day()
        finished = now if now and course.finish_day(now) else None
        course.close_out(gained, level, finished)
        return {"gained": gained}


def with_explanation(result):
    """Explanations are Markdown, like lessons. The page expects HTML."""
    if result.get("explain"):
        result["explain"] = markdown.render(result["explain"])
    return result


@app.post("/api/day/{day}/read")
def read_lesson(day: int):
    return celebrate(lambda: course.read_lesson(day))


@app.post("/api/day/{day}/fight")
def start_fight(day: int):
    with db.transaction():
        course.start_fight(day)
        return course.fight_view(day)


@app.post("/api/fight/leave")
def leave_fight():
    return celebrate(course.leave_fight)


@app.post("/api/day/{day}/finish")
def finish_day(day: int):
    return celebrate(lambda: None)


@app.post("/api/exercise/{ex_id}/submit")
def submit(ex_id: str, body: Answer):
    return with_explanation(course.submit(ex_id, body.mode, body.answer))


@app.post("/api/exercise/{ex_id}/run")
def try_out(ex_id: str, body: RunRequest):
    """Run with your own input. This is not an attempt, so nothing is recorded."""
    with db.transaction():
        exercise = course.find(ex_id)
    files, main = grader.files_for(exercise, body.code)
    result = runner_client.run(files, main, [body.input])
    result["compile"]["explained"] = grader.errors.explain_compiler(result["compile"]["stderr"])
    for run in result["runs"]:
        run["note"] = grader.errors.explain_run(run)
    return result


@app.post("/api/exercise/{ex_id}/draft")
def save_draft(ex_id: str, body: Answer):
    with db.transaction():
        course.find(ex_id)
        course.state_of(ex_id)
        if body.mode == "review":
            db.run("UPDATE reviews SET draft=? WHERE exercise=? AND done IS NULL", body.answer, ex_id)
        elif body.mode in ("learn", "fight"):
            db.run("UPDATE exercises SET draft=? WHERE id=?", body.answer, ex_id)
        return {"ok": True}


@app.post("/api/exercise/{ex_id}/limit")
def set_limit(ex_id: str, body: Limit):
    with db.transaction():
        course.set_limit(ex_id, body.limit)
        return {"ok": True}


@app.post("/api/exercise/{ex_id}/aside")
def set_aside(ex_id: str):
    return celebrate(lambda: course.set_aside(ex_id))


@app.post("/api/exercise/{ex_id}/hint")
def buy_hint(ex_id: str):
    with db.transaction():
        course.buy_hint(ex_id)
        return {"ok": True}


@app.post("/api/exercise/{ex_id}/solution")
def solution(ex_id: str):
    with db.transaction():
        result = course.reveal(ex_id)
    return {**with_explanation(result), **celebrate(lambda: None)}


@app.post("/api/shop/{item}")
def buy(item: str):
    with db.transaction():
        if item in settings.ITEMS:
            if item == "freeze" and rewards.has("freeze") >= settings.MAX_FREEZES:
                raise course.Refused("You already hold as many freezes as you can.")
            price, name, gift = settings.PRICES[item], settings.ITEMS[item][0], item
        elif item in settings.THEMES and not rewards.has(f"theme:{item}"):
            name, price = settings.THEMES[item]
            gift = f"theme:{item}"
        else:
            raise course.Refused("The shop does not sell that.")
        if not rewards.spend(price, name):
            raise course.Refused(f"You need {price} gems for that.")
        rewards.give(gift)
        return {"ok": True}


@app.post("/api/boost")
def use_boost():
    with db.transaction():
        if rewards.boost_left():
            raise course.Refused("A boost is already running.")
        if not rewards.take("boost"):
            raise course.Refused("You have no boosts.")
        db.set_meta("boost_until", (clock.now() + datetime.timedelta(minutes=settings.BOOST_MINUTES)).isoformat())
        return {"ok": True}


@app.post("/api/chest/{chest_id}")
def open_chest(chest_id: int):
    with db.transaction():
        prize = rewards.open_chest(chest_id)
        if not prize:
            raise course.Refused("That chest is already open.")
        return prize


@app.post("/api/settings")
def change_settings(body: Setting):
    with db.transaction():
        if body.muted is not None:
            db.set_meta("muted", int(body.muted))
        if body.theme:
            if body.theme != "slate" and not rewards.has(f"theme:{body.theme}"):
                raise course.Refused("You do not own that theme yet.")
            db.set_meta("theme", body.theme)
        return {"ok": True}


@app.get("/")
def index():
    return FileResponse("static/index.html")


app.mount("/static", StaticFiles(directory="static"), name="static")
