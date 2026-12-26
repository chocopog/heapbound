"""XP, gems, streaks, quests, chests and achievements.

Everything earned goes through earn(), which refuses to pay the same key twice."""
import datetime
import random

from . import clock, db, settings


# --- ledger ---------------------------------------------------------------

def earn(kind, amount, key, reason):
    """Add (or, for gems, spend) an amount. Returns False if `key` was already paid."""
    cursor = db.run("INSERT OR IGNORE INTO ledger (kind, amount, key, reason, date, ts) VALUES (?,?,?,?,?,?)",
                    kind, amount, key, reason, clock.today().isoformat(), clock.now().isoformat())
    return cursor.rowcount == 1


def total(kind):
    return db.value("SELECT COALESCE(SUM(amount),0) FROM ledger WHERE kind=?", kind)


def spend(amount, reason):
    if total("gems") < amount:
        return False
    earn("gems", -amount, f"spend:{clock.now().isoformat()}:{random.random()}", reason)
    return True


def level_info(xp=None):
    left, level = total("xp") if xp is None else xp, 1
    while left >= settings.xp_to_next(level):
        left -= settings.xp_to_next(level)
        level += 1
    return {"level": level, "into": left, "need": settings.xp_to_next(level)}


def event(kind, ref=""):
    db.run("INSERT INTO events (type, ref, date) VALUES (?,?,?)", kind, ref, clock.today().isoformat())


def boost_left():
    """Seconds left on an XP boost."""
    until = db.get_meta("boost_until")
    if not until:
        return 0
    return max(0, int((datetime.datetime.fromisoformat(until) - clock.now()).total_seconds()))


def combo():
    return int(db.get_meta("combo", 0))


def combo_factor(count):
    return min(settings.COMBO_MAX, 1 + settings.COMBO_STEP * max(0, count - 1))


def earn_xp(base, key, reason, use_combo=False):
    """Pay XP with multipliers. Returns the amount paid (0 if already paid)."""
    amount = base * (combo_factor(combo()) if use_combo else 1)
    if boost_left():
        amount *= settings.BOOST_FACTOR
    amount = round(amount)
    before = level_info()["level"]
    if not earn("xp", amount, key, reason):
        return 0
    for level in range(before + 1, level_info()["level"] + 1):
        earn("gems", settings.GEMS_LEVEL_UP, f"level:{level}", f"Reached level {level}")
    return amount


# --- inventory and chests ---------------------------------------------------

def has(item):
    return db.value("SELECT amount FROM inventory WHERE item=?", item) or 0


def give(item, amount=1):
    if item == "freeze":
        amount = min(amount, settings.MAX_FREEZES - has("freeze"))
    db.run("INSERT INTO inventory VALUES (?,?) ON CONFLICT(item) DO UPDATE SET amount=amount+excluded.amount",
           item, amount)


def take(item):
    """Use up one item if there is one."""
    return db.run("UPDATE inventory SET amount=amount-1 WHERE item=? AND amount>0", item).rowcount == 1


def add_chest(source, label):
    db.run("INSERT OR IGNORE INTO chests (source, label) VALUES (?,?)", source, label)


def open_chest(chest_id):
    if db.run("UPDATE chests SET opened=? WHERE id=? AND opened IS NULL",
              clock.now().isoformat(), chest_id).rowcount != 1:
        return None
    choice = random.choices(settings.CHEST, weights=[c[0] for c in settings.CHEST])[0]
    _, item, low, high = choice
    amount = random.randint(low, high)
    if item == "freeze" and has("freeze") >= settings.MAX_FREEZES:
        item, amount = "gems", settings.PRICES["freeze"]  # no room: pay its price instead
    if item == "gems":
        earn("gems", amount, f"chest:{chest_id}", "Chest")
    else:
        give(item, amount)
    return {"item": item, "amount": amount}


# --- streak -----------------------------------------------------------------

def settle_streak():
    """Fill missed days with freezes, but only if there are enough to save the streak."""
    today = clock.today()
    last = db.value("SELECT MAX(date) FROM streak")
    if not last:
        return
    missed = (today - datetime.date.fromisoformat(last)).days - 1
    if 0 < missed <= has("freeze"):
        for number in range(1, missed + 1):
            take("freeze")
            date = datetime.date.fromisoformat(last) + datetime.timedelta(days=number)
            db.run("INSERT INTO streak VALUES (?, 'freeze')", date.isoformat())


def mark_active():
    settle_streak()
    db.run("INSERT INTO streak VALUES (?, 'active') ON CONFLICT(date) DO UPDATE SET kind='active'",
           clock.today().isoformat())


def streak_info():
    kinds = {r["date"]: r["kind"] for r in db.rows("SELECT * FROM streak")}
    today = clock.today()

    def run_ending(date):
        count = 0
        while date.isoformat() in kinds:
            count += kinds[date.isoformat()] == "active"  # frozen days hold, but do not add
            date -= datetime.timedelta(days=1)
        return count
    done_today = today.isoformat() in kinds
    current = run_ending(today if done_today else today - datetime.timedelta(days=1))
    best = max([run_ending(datetime.date.fromisoformat(d)) for d in kinds], default=0)
    recent = [today - datetime.timedelta(days=n) for n in range(6, -1, -1)]
    return {"days": current, "best": best, "today": done_today,
            "recent": [{"date": d.isoformat(), "kind": kinds.get(d.isoformat(), "none")} for d in recent]}


# --- quests -----------------------------------------------------------------

def quests_chosen():
    return db.get_meta("quests", "").startswith(clock.today().isoformat())


def choose_quests(impossible=()):
    pool = [q[0] for q in settings.DAILY_QUESTS if q[0] not in impossible]
    picked = random.Random(clock.today().isoformat()).sample(pool, 3)
    db.set_meta("quests", " ".join([clock.today().isoformat(), *picked]))


def quests():
    """Today's three daily quests and the weekly one, with their progress."""
    if not quests_chosen():
        choose_quests()
    today = clock.today()
    week = clock.week_of(today)
    picked = db.get_meta("quests").split()[1:]
    daily = [q for q in settings.DAILY_QUESTS if q[0] in picked]
    weekly = random.Random(week).choice(settings.WEEKLY_QUESTS)
    result = []
    for period, since, chosen in (("daily", today, daily), ("weekly", clock.week_start(today), [weekly])):
        for key, text, kind, target in chosen:
            if kind == "xp":
                done = db.value("SELECT COALESCE(SUM(amount),0) FROM ledger WHERE kind='xp' AND date>=?", since.isoformat())
            else:
                done = db.value("SELECT COUNT(*) FROM events WHERE type=? AND date>=?", kind, since.isoformat())
            stamp = today.isoformat() if period == "daily" else week
            result.append({"key": f"quest:{period}:{stamp}:{key}", "text": text, "period": period,
                           "done": min(done, target), "target": target,
                           "gems": settings.GEMS_QUEST[period]})
    return result


def pay_quests():
    """Pay finished quests. Returns the ones finished just now."""
    current, new = quests(), []
    for quest in current:
        if quest["done"] >= quest["target"] and earn("gems", quest["gems"], quest["key"], quest["text"]):
            new.append(quest["text"])
            if quest["period"] == "weekly":
                add_chest(quest["key"], "Weekly quest chest")
    if all(q["done"] >= q["target"] for q in current if q["period"] == "daily"):
        add_chest(f"daily:{clock.today().isoformat()}", "Daily quest chest")
    return new


# --- achievements -----------------------------------------------------------

def count(kind):
    return db.value("SELECT COUNT(*) FROM events WHERE type=?", kind)


ACHIEVEMENTS = [  # key, title, description, test
    ("hello", "Hello, Heap", "Pass your first exercise", lambda: count("pass") >= 1),
    ("p25", "Warmed Up", "Pass 25 exercises", lambda: count("pass") >= 25),
    ("p100", "Triple Digits", "Pass 100 exercises", lambda: count("pass") >= 100),
    ("w10", "Blank Page Tamer", "Write 10 solutions from a blank file", lambda: count("write") >= 10),
    ("w50", "Ink in the Veins", "Write 50 solutions from a blank file", lambda: count("write") >= 50),
    ("combo5", "Clean Compile", "Reach a combo of 5", lambda: int(db.get_meta("best_combo", 0)) >= 5),
    ("combo12", "Untouchable", "Reach a combo of 12", lambda: int(db.get_meta("best_combo", 0)) >= 12),
    ("s3", "Kindling", "Keep a 3-day streak", lambda: streak_info()["best"] >= 3),
    ("s7", "Slow Burn", "Keep a 7-day streak", lambda: streak_info()["best"] >= 7),
    ("s30", "Eternal Flame", "Keep a 30-day streak", lambda: streak_info()["best"] >= 30),
    ("boss1", "Bug Squasher", "Defeat your first boss", lambda: count("boss") >= 1),
    ("boss6", "Exterminator", "Defeat six bosses", lambda: count("boss") >= 6),
    ("comeback", "Unfinished Business", "Pass an exercise you once failed", lambda: count("comeback") >= 1),
    ("stubborn", "Stubborn", "Pass after 5 or more failed attempts", lambda: count("stubborn") >= 1),
    ("dare", "Said and Done", "Pass a problem in challenge mode", lambda: count("challenge") >= 1),
    ("half", "Halfway Down", "Finish 26 days", lambda: count("day") >= 26),
    ("all", "Bottom of the Heap", "Finish all 52 days", lambda: count("day") >= 52),
]


def pay_achievements():
    new = []
    for key, title, _, reached in ACHIEVEMENTS:
        if not db.value("SELECT 1 FROM achievements WHERE key=?", key) and reached():
            db.run("INSERT INTO achievements VALUES (?,?)", key, clock.today().isoformat())
            new.append(title)
    return new


def achievements():
    dates = {r["key"]: r["date"] for r in db.rows("SELECT * FROM achievements")}
    return [{"key": k, "title": t, "text": d, "date": dates.get(k)} for k, t, d, _ in ACHIEVEMENTS]


def leaderboard():
    """XP per week, best first."""
    weeks = {}
    for entry in db.rows("SELECT date, amount FROM ledger WHERE kind='xp'"):
        start = clock.week_start(datetime.date.fromisoformat(entry["date"])).isoformat()
        weeks[start] = weeks.get(start, 0) + entry["amount"]
    this_week = clock.week_start(clock.today()).isoformat()
    weeks.setdefault(this_week, 0)
    ranked = sorted(weeks.items(), key=lambda w: (-w[1], w[0]))
    return [{"start": s, "xp": xp, "current": s == this_week} for s, xp in ranked]
