"""The learning rules: what is open, what passing or failing does, reviews and fights."""
import datetime

from . import clock, content, db, grader, rewards, settings


class Refused(Exception):
    """The learner asked for something the rules do not allow."""


# --- state helpers ----------------------------------------------------------

def state_of(ex_id):
    db.run("INSERT OR IGNORE INTO exercises (id) VALUES (?)", ex_id)
    return db.row("SELECT * FROM exercises WHERE id=?", ex_id)


def current_day():
    """The first unfinished day. It moves when you finish it, never by the calendar."""
    finished = {r["day"] for r in db.rows("SELECT day FROM days WHERE finished IS NOT NULL")}
    return next((d for d in sorted(content.days()) if d not in finished), None)


def is_open(day):
    now = current_day()
    return day in content.days() and (now is None or day <= now)


def find(ex_id):
    exercise = content.exercise(ex_id)
    if not exercise:
        raise Refused("There is no such exercise.")
    if not is_open(exercise["day"]):
        raise Refused("That day is still locked.")
    if content.days()[exercise["day"]]["type"] != "lesson" and not db.value(
            "SELECT 1 FROM fights WHERE day=?", exercise["day"]):
        raise Refused("Start the battle to see its problems.")
    return exercise


def open_review(ex_id):
    return db.row("SELECT * FROM reviews WHERE exercise=? AND done IS NULL AND due<=?",
                  ex_id, clock.today().isoformat())


def schedule_review(ex_id):
    due = clock.today() + datetime.timedelta(days=settings.REVIEW_DELAY_DAYS)
    if not db.row("SELECT 1 FROM reviews WHERE exercise=? AND done IS NULL", ex_id):
        db.run("INSERT INTO reviews (exercise, due) VALUES (?,?)", ex_id, due.isoformat())


def review_queue():
    """Oldest first, and only as many as fit in today's review time. The rest wait."""
    today = clock.today().isoformat()
    spent = sum(settings.MINUTES[content.exercise(r["exercise"])["kind"]]
                for r in db.rows("SELECT exercise FROM reviews WHERE done=?", today)
                if content.exercise(r["exercise"]))
    queue = []
    for review in db.rows("SELECT * FROM reviews WHERE done IS NULL AND due<=? ORDER BY due, id", today):
        exercise = content.exercise(review["exercise"])
        if not exercise:
            continue
        minutes = settings.MINUTES[exercise["kind"]]
        if spent and spent + minutes > settings.REVIEW_MINUTES:
            break
        spent += minutes
        queue.append(exercise["id"])
    return queue


def warm_up():
    """With no reviews due, offer the solved exercise you have not touched for longest."""
    today = clock.today().isoformat()
    if db.value("SELECT 1 FROM events WHERE type='recall' AND date=?", today):
        return None
    for found in db.rows("""SELECT e.id FROM exercises e WHERE e.status='solved' AND e.solved_on<? ORDER BY
            (SELECT MAX(s.id) FROM submissions s WHERE s.exercise=e.id), e.id""", today):
        exercise = content.exercise(found["id"])
        if exercise and exercise["kind"] in ("write", "gap"):
            return exercise["id"]
    return None


# --- days ---------------------------------------------------------------------

def read_lesson(day):
    if not is_open(day):
        raise Refused("That day is still locked.")
    if content.days()[day]["type"] != "lesson":
        raise Refused("There is no lesson on this day.")
    db.run("INSERT OR IGNORE INTO days (day) VALUES (?)", day)
    if db.run("UPDATE days SET lesson_read=? WHERE day=? AND lesson_read IS NULL",
              clock.today().isoformat(), day).rowcount:
        rewards.event("lesson", str(day))
        rewards.mark_active()
        return rewards.earn_xp(settings.XP_LESSON, f"lesson:{day}", "Lesson read")
    return 0


def day_ready(day):
    """Can this day be finished? Unsolved exercises block it unless you set them aside."""
    info = content.days()[day]
    if info["type"] != "lesson":
        return bool(db.value("SELECT 1 FROM fights WHERE day=? AND status!='active'", day))
    saved = db.row("SELECT * FROM days WHERE day=?", day)
    return bool(saved and saved["lesson_read"]) and all(
        state_of(e)["status"] != "open" for e in info["exercises"])


def finish_day(day):
    """Finish the day if everything in it is settled. Returns True the first time."""
    if not is_open(day) or not day_ready(day):
        return False
    db.run("INSERT OR IGNORE INTO days (day) VALUES (?)", day)
    if not db.run("UPDATE days SET finished=? WHERE day=? AND finished IS NULL",
                  clock.today().isoformat(), day).rowcount:
        return False
    rewards.event("day", str(day))
    rewards.mark_active()
    rewards.earn("gems", settings.GEMS_LESSON_DAY, f"day:{day}", f"Finished day {day}")
    return True


# --- answering ------------------------------------------------------------------

def check_allowed(exercise, mode):
    """Raise Refused unless this kind of attempt makes sense right now."""
    ex_id, state = exercise["id"], state_of(exercise["id"])
    fight = active_fight()
    if fight:
        if mode != "fight" or fight["day"] != exercise["day"]:
            raise Refused("Finish or leave the timed battle first.")
    elif mode == "fight":
        raise Refused("Time is up, or the battle has not started.")
    if mode == "review" and not open_review(ex_id):
        raise Refused("This exercise is not due for review.")
    if mode == "warmup" and state["status"] != "solved":
        raise Refused("Only solved exercises can be a warm-up.")
    if mode == "learn" and state["status"] == "failed":
        raise Refused("This one comes back as a review. Try it again then.")


def submit(ex_id, mode, answer):
    """Grade an answer, then record it. Compiling happens outside the database lock."""
    with db.transaction():
        exercise = find(ex_id)
        check_allowed(exercise, mode)
        choose_quests()  # before anything counts towards them
    result = grader.grade(exercise, answer)
    with db.transaction():
        check_allowed(exercise, mode)  # a battle may have ended while compiling
        level = rewards.level_info()["level"]
        db.run("INSERT INTO submissions (exercise, mode, code, passed, total, ok, ts) VALUES (?,?,?,?,?,?,?)",
               ex_id, mode, answer, result["passed"], result["total"], int(result["ok"]), clock.now().isoformat())
        gained = {"xp": 0, "combo": rewards.combo()}
        if mode == "fight":
            record_hit(exercise, result, gained)
        elif result["ok"]:
            record_pass(exercise, mode, gained)
        else:
            record_miss(exercise, mode, result)
        if result["ok"]:
            result["explain"] = exercise["explain"]
            if exercise["kind"] != "predict":  # there, the solution is the code already on screen
                result["solution"] = exercise["solution"]
        finished = finish_day(exercise["day"]) if exercise["day"] == current_day() else False
        close_out(gained, level, exercise["day"] if finished else None)
    result["gained"] = gained
    return result


def choose_quests():
    """Pick today's three quests once, leaving out any that cannot be done today."""
    if rewards.quests_chosen():
        return
    now = current_day()
    impossible = set()
    if not review_queue() and not warm_up():
        impossible.add("recall")
    if now is None:
        impossible.add("day")
    if now is None or content.days()[now]["type"] != "lesson":
        impossible.add("lesson")
    rewards.choose_quests(impossible)


def close_out(gained, old_level, finished_day=None):
    """Collect everything the screen should celebrate."""
    choose_quests()
    gained["quests"] = rewards.pay_quests()
    gained["achievements"] = rewards.pay_achievements()
    gained["day_finished"] = finished_day
    level = rewards.level_info()["level"]
    gained["level_up"] = level if level > old_level else None
    gained["combo"] = rewards.combo()


def set_combo(count):
    db.set_meta("combo", count)
    if count > int(db.get_meta("best_combo", 0)):
        db.set_meta("best_combo", count)


def record_pass(exercise, mode, gained):
    ex_id, state = exercise["id"], state_of(exercise["id"])
    base = settings.XP[exercise["kind"]]
    if mode == "warmup":
        rewards.event("recall", ex_id)
        rewards.mark_active()
        return
    if mode == "review":
        review = open_review(ex_id)
        db.run("UPDATE reviews SET done=? WHERE id=?", clock.today().isoformat(), review["id"])
        db.run("UPDATE exercises SET status='solved', solved_on=? WHERE id=?", clock.today().isoformat(), ex_id)
        set_combo(rewards.combo() + 1 if review["fails"] == 0 else 0)
        rewards.event("recall", ex_id)
        rewards.event("comeback", ex_id)
        gained["xp"] = rewards.earn_xp(base, f"review:{review['id']}", f"Review: {exercise['title']}", True)
    else:
        if state["status"] == "solved":
            return  # solving it again is good practice, but pays nothing
        first_try = state["fails"] == 0
        db.run("UPDATE exercises SET status='solved', solved_on=? WHERE id=?", clock.today().isoformat(), ex_id)
        set_combo(rewards.combo() + 1 if first_try else 0)
        if first_try:
            rewards.event("first_try", ex_id)
        if state["fails"] >= 5:
            rewards.event("stubborn", ex_id)
        if state["attempt_limit"]:
            rewards.event("challenge", ex_id)
        gained["xp"] = rewards.earn_xp(base, f"pass:{ex_id}", exercise["title"], True)
    rewards.event("pass", ex_id)
    if exercise["kind"] == "write":
        rewards.event("write", ex_id)
    rewards.mark_active()


def record_miss(exercise, mode, result):
    ex_id, state = exercise["id"], state_of(exercise["id"])
    if mode == "review":
        db.run("UPDATE reviews SET fails=fails+1 WHERE id=?", open_review(ex_id)["id"])
    elif mode == "learn" and state["status"] != "solved":
        db.run("UPDATE exercises SET fails=fails+1 WHERE id=?", ex_id)
        limit = state["attempt_limit"]
        if limit and state["fails"] + 1 >= limit:
            db.run("UPDATE exercises SET status='failed' WHERE id=?", ex_id)
            schedule_review(ex_id)
            result["out_of_attempts"] = True


# --- choices on an exercise -------------------------------------------------------

def set_limit(ex_id, limit):
    """Challenge mode: only before the first attempt, so it cannot be changed midway."""
    find(ex_id)
    state = state_of(ex_id)
    if state["status"] != "open" or db.value("SELECT 1 FROM submissions WHERE exercise=?", ex_id):
        raise Refused("The attempt limit can only be set before your first attempt.")
    if limit is not None and not 1 <= limit <= 20:
        raise Refused("Choose between 1 and 20 attempts.")
    db.run("UPDATE exercises SET attempt_limit=? WHERE id=?", limit, ex_id)


def set_aside(ex_id):
    find(ex_id)
    state = state_of(ex_id)
    if state["status"] != "open" or state["fails"] < settings.SOLUTION_AFTER_FAILS:
        raise Refused("You can set an exercise aside after 3 failed attempts.")
    db.run("UPDATE exercises SET status='aside' WHERE id=?", ex_id)


def pay_for(item):
    if not rewards.take(item) and not rewards.spend(settings.PRICES[item], settings.ITEMS[item][0]):
        raise Refused(f"You need {settings.PRICES[item]} gems for that.")


def no_help_in_fights():
    if active_fight():
        raise Refused("No hints or solutions during a timed battle.")


def help_target(ex_id):
    """Hints and failed attempts are counted per review, so a review starts fresh."""
    review = open_review(ex_id)
    return ("reviews", review) if review else ("exercises", state_of(ex_id))


def buy_hint(ex_id):
    exercise = find(ex_id)
    no_help_in_fights()
    table, target = help_target(ex_id)
    if target["hints"] >= len(exercise["hints"]):
        raise Refused("There are no more hints for this one.")
    pay_for("hint")
    db.run(f"UPDATE {table} SET hints=hints+1 WHERE id=?", target["id"])


def reveal(ex_id):
    """Looking at the solution is the one thing that counts as failing."""
    exercise = find(ex_id)
    no_help_in_fights()
    state = state_of(ex_id)
    table, target = help_target(ex_id)
    already_seen = table == "exercises" and (state["revealed"] or state["status"] == "solved")
    if not already_seen:
        if target["fails"] < settings.SOLUTION_AFTER_FAILS and not (
                table == "exercises" and state["status"] == "failed"):
            raise Refused("Solutions open after 3 failed attempts.")
        pay_for("solution")
        set_combo(0)
        db.run("UPDATE exercises SET revealed=1, status='failed' WHERE id=?", ex_id)
        if table == "reviews":
            db.run("UPDATE reviews SET done=? WHERE id=?", clock.today().isoformat(), target["id"])
        schedule_review(ex_id)
    return {"solution": exercise["solution"], "explain": exercise["explain"]}


# --- timed battles (bosses and mock tests) ------------------------------------------

def active_fight():
    """The running fight, after closing it if its time is over."""
    fight = db.row("SELECT * FROM fights WHERE status='active'")
    if fight and datetime.datetime.fromisoformat(fight["ends"]) <= clock.now():
        db.run("UPDATE fights SET status='lost' WHERE id=?", fight["id"])
        return None
    return fight


def start_fight(day):
    if not is_open(day) or content.days()[day]["type"] == "lesson":
        raise Refused("There is no battle here.")
    if active_fight():
        raise Refused("A battle is already running.")
    ends = clock.now() + datetime.timedelta(minutes=settings.FIGHT_MINUTES)
    db.run("INSERT INTO fights (day, started, ends, status) VALUES (?,?,?,'active')",
           day, clock.now().isoformat(), ends.isoformat())


def leave_fight():
    fight = active_fight()
    if fight:
        db.run("UPDATE fights SET status='lost' WHERE id=?", fight["id"])


def fight_view(day):
    """Health is one point per test. Only your best result per exercise counts."""
    active_fight()
    fight = db.row("SELECT * FROM fights WHERE day=? ORDER BY id DESC LIMIT 1", day)
    totals = {e: len(content.exercise(e)["tests"]) for e in content.days()[day]["exercises"]}
    view = {"status": "none", "max": sum(totals.values()), "health": sum(totals.values()), "hits": {},
            "minutes": settings.FIGHT_MINUTES,
            "won": bool(db.value("SELECT 1 FROM fights WHERE day=? AND status='won'", day))}
    if fight:
        hits = {h["exercise"]: h["passed"] for h in db.rows("SELECT * FROM fight_hits WHERE fight=?", fight["id"])}
        left = datetime.datetime.fromisoformat(fight["ends"]) - clock.now()
        view.update(status=fight["status"], hits=hits, health=view["max"] - sum(hits.values()),
                    seconds=max(0, int(left.total_seconds())))
    return view


def record_hit(exercise, result, gained):
    ex_id, day = exercise["id"], exercise["day"]
    fight = active_fight()
    old = db.value("SELECT passed FROM fight_hits WHERE fight=? AND exercise=?", fight["id"], ex_id) or 0
    gained["damage"] = max(0, result["passed"] - old)
    db.run("INSERT INTO fight_hits VALUES (?,?,?) ON CONFLICT DO UPDATE SET passed=MAX(passed, excluded.passed)",
           fight["id"], ex_id, result["passed"])
    if result["ok"]:
        record_pass(exercise, "learn", gained)
    elif state_of(ex_id)["status"] != "solved":
        db.run("UPDATE exercises SET fails=fails+1 WHERE id=?", ex_id)
    if fight_view(day)["health"] == 0:
        db.run("UPDATE fights SET status='won' WHERE id=?", fight["id"])
        gained["fight_won"] = True
        info = content.days()[day]
        gained["xp"] += rewards.earn_xp(settings.XP_FIGHT_WON, f"fight:{day}", info["title"])
        if rewards.earn("gems", settings.GEMS_FIGHT_WON, f"fight-gems:{day}", info["title"]):
            rewards.add_chest(f"fight:{day}", "Boss chest" if info["type"] == "boss" else "Mock test chest")
            if info["type"] == "boss":
                rewards.event("boss", str(day))
