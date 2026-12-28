"""Tests the learning rules and rewards with a fake clock and a fake grader."""
import datetime
import json

import pytest

from app import clock, content, course, db, grader, rewards, settings


@pytest.fixture
def world(tmp_path, monkeypatch):
    """A tiny course: days 1-2 are lessons with two exercises, day 3 is a boss."""
    for day in (1, 2, 3):
        folder = tmp_path / "content" / "week1" / f"day{day:02d}"
        folder.mkdir(parents=True)
        extra = "type: boss\nboss: Tester\n" if day == 3 else ""
        (folder / "lesson.md").write_text(f"---\ntitle: Day {day}\ntopic: T\n{extra}---\nHi")
        for number, kind in ((1, "gap"), (2, "write")):
            ex = folder / f"ex{number}"
            ex.mkdir()
            (ex / "prompt.md").write_text(f"---\ntitle: E\nkind: {kind}\nhint: a\nhint: b\n---\nDo it")
            (ex / "solution.cpp").write_text("x")
            (ex / "tests.json").write_text(json.dumps([{"in": "", "out": "1"}] * 3))
    monkeypatch.setattr(content, "ROOT", tmp_path / "content")
    time = {"now": datetime.datetime(2026, 1, 5, 18, 0)}  # a Monday
    monkeypatch.setattr(clock, "now", lambda: time["now"])
    # The "code" is simply how many of the 3 tests it should pass.
    monkeypatch.setattr(grader, "grade", lambda e, code: {
        "ok": code == "3", "passed": int(code), "total": 3, "compile": None, "tests": []})
    db.open_db(tmp_path / "test.db")

    class World:
        def later(self, **amount):
            time["now"] += datetime.timedelta(**amount)

        def do(self, action, *args):
            with db.transaction():
                return action(*args)

        def submit(self, ex, code="3", mode="learn"):
            return course.submit(ex, mode, code)["gained"]

        def finish(self, day):
            self.do(course.read_lesson, day)
            for number in (1, 2):
                self.submit(f"d{day:02d}ex{number}")
    return World()


def test_xp_is_paid_once(world):
    assert world.submit("d01ex1")["xp"] == 15
    assert world.submit("d01ex1")["xp"] == 0
    assert rewards.total("xp") == 15


def test_wrong_answers_never_fail_by_default(world):
    for _ in range(30):
        world.submit("d01ex1", "0")
    assert course.state_of("d01ex1")["status"] == "open"
    assert db.rows("SELECT * FROM reviews") == []
    assert world.submit("d01ex1")["xp"] > 0


def test_challenge_limit_fails_and_schedules_a_review(world):
    world.do(course.set_limit, "d01ex1", 2)
    world.submit("d01ex1", "0")
    with pytest.raises(course.Refused):
        world.do(course.set_limit, "d01ex1", None)  # too late to change it
    world.submit("d01ex1", "0")
    assert course.state_of("d01ex1")["status"] == "failed"
    with pytest.raises(course.Refused):
        world.submit("d01ex1")
    assert db.value("SELECT due FROM reviews") == "2026-01-08"


def test_solution_needs_three_fails_and_gems(world):
    rewards.earn("gems", 25, "gift", "")
    with pytest.raises(course.Refused):
        world.do(course.reveal, "d01ex1")
    for _ in range(3):
        world.submit("d01ex1", "0")
    world.do(course.reveal, "d01ex1")
    assert course.state_of("d01ex1")["status"] == "failed"
    assert rewards.total("gems") == 0
    assert world.do(course.reveal, "d01ex1")  # looking again is free


def fail(world, ex):
    rewards.earn("gems", 25, f"gift{ex}", "")
    for _ in range(3):
        world.submit(ex, "0")
    world.do(course.reveal, ex)


def test_failed_exercise_returns_after_three_days_and_pays_then(world):
    fail(world, "d01ex1")
    world.later(days=2)
    assert course.review_queue() == []
    with pytest.raises(course.Refused):
        world.submit("d01ex1", mode="review")
    world.later(days=1)
    assert course.review_queue() == ["d01ex1"]
    with pytest.raises(course.Refused):
        world.do(course.reveal, "d01ex1")  # a review starts fresh
    assert world.submit("d01ex1", mode="review")["xp"] == 15
    assert course.review_queue() == []
    with pytest.raises(course.Refused):
        world.submit("d01ex1", mode="review")


def test_review_time_is_capped(world, monkeypatch):
    fail(world, "d01ex1")
    fail(world, "d01ex2")
    world.later(days=10)
    monkeypatch.setattr(settings, "REVIEW_MINUTES", 4)
    assert course.review_queue() == ["d01ex1"]
    world.submit("d01ex1", mode="review")
    assert course.review_queue() == []  # today's time is used up
    world.later(days=1)
    assert course.review_queue() == ["d01ex2"]


def test_missed_days_shift_the_schedule(world):
    world.finish(1)
    world.later(days=9)
    assert course.current_day() == 2
    with pytest.raises(course.Refused):
        world.submit("d03ex1")


def test_day_needs_lesson_and_exercises_and_aside_unblocks(world):
    world.submit("d01ex1")
    world.submit("d01ex2", "0")
    world.do(course.read_lesson, 1)
    assert not world.do(course.finish_day, 1)
    with pytest.raises(course.Refused):
        world.do(course.set_aside, "d01ex2")
    world.submit("d01ex2", "0")
    world.submit("d01ex2", "0")
    world.do(course.set_aside, "d01ex2")
    assert world.do(course.finish_day, 1)
    assert course.current_day() == 2
    assert world.submit("d01ex2")["xp"] == 30  # still worth coming back to


def test_combo_grows_and_resets(world):
    world.finish(1)
    assert rewards.combo() == 2
    assert world.submit("d02ex1")["xp"] == round(15 * 1.2)
    world.submit("d02ex2", "0")
    assert rewards.combo() == 3
    world.submit("d02ex2")
    assert rewards.combo() == 0


def test_streak_freeze_and_break(world):
    world.do(rewards.mark_active)
    world.later(days=1)
    world.do(rewards.mark_active)
    assert rewards.streak_info()["days"] == 2
    world.do(rewards.give, "freeze", 1)
    world.later(days=2)  # one missed day
    world.do(rewards.settle_streak)
    assert rewards.streak_info()["days"] == 2 and rewards.has("freeze") == 0
    world.do(rewards.mark_active)
    assert rewards.streak_info()["days"] == 3
    world.do(rewards.give, "freeze", 1)
    world.later(days=4)  # three missed days: one freeze cannot save this, so keep it
    world.do(rewards.settle_streak)
    assert rewards.streak_info()["days"] == 0 and rewards.has("freeze") == 1
    assert rewards.streak_info()["best"] == 3


def test_boss_fight(world):
    world.finish(1)
    world.finish(2)
    with pytest.raises(course.Refused):
        world.submit("d03ex1")  # hidden until the battle starts
    world.do(course.start_fight, 3)
    with pytest.raises(course.Refused):
        world.do(course.buy_hint, "d03ex1")
    assert world.submit("d03ex1", "2", "fight")["damage"] == 2
    assert world.submit("d03ex1", "1", "fight")["damage"] == 0  # best result counts
    assert course.fight_view(3)["health"] == 4
    world.submit("d03ex1", "3", "fight")
    final = world.submit("d03ex2", "3", "fight")
    assert final["fight_won"] and final["day_finished"] == 3
    assert db.value("SELECT COUNT(*) FROM chests WHERE label='Boss chest'") == 1


def test_boss_runs_out_of_time_then_rematch(world):
    world.finish(1)
    world.finish(2)
    world.do(course.start_fight, 3)
    world.later(minutes=36)
    with pytest.raises(course.Refused):
        world.submit("d03ex1", "3", "fight")
    assert world.do(course.fight_view, 3)["status"] == "lost"
    assert world.do(course.finish_day, 3)  # losing does not trap you
    world.do(course.start_fight, 3)
    assert world.do(course.fight_view, 3)["health"] == 6


def test_quests_pay_once_and_are_possible(world):
    world.do(course.choose_quests)
    assert "recall" not in db.get_meta("quests")  # nothing to review on day one
    world.finish(1)
    world.finish(2)
    paid = db.value("SELECT COUNT(*) FROM ledger WHERE key LIKE 'quest:daily%'")
    done = sum(q["done"] >= q["target"] for q in rewards.quests() if q["period"] == "daily")
    assert paid == done > 0
    world.do(rewards.pay_quests)
    assert db.value("SELECT COUNT(*) FROM ledger WHERE key LIKE 'quest:daily%'") == paid


def test_boost_doubles_xp_until_it_ends(world):
    db.set_meta("boost_until", (clock.now() + datetime.timedelta(minutes=30)).isoformat())
    assert world.submit("d01ex1")["xp"] == 30
    world.later(minutes=31)
    assert world.submit("d01ex2")["xp"] == round(30 * 1.1)


def test_chest_opens_once(world):
    world.do(rewards.add_chest, "a", "A")
    assert world.do(rewards.open_chest, 1)
    assert world.do(rewards.open_chest, 1) is None


def test_warm_up_pays_no_xp(world):
    world.finish(1)
    assert course.warm_up() is None  # solved today, too fresh
    world.later(days=1)
    before = rewards.total("xp")
    assert course.warm_up() == "d01ex1"
    world.submit("d01ex1", mode="warmup")
    assert rewards.total("xp") == before and course.warm_up() is None


def test_leaderboard_groups_by_week(world):
    world.submit("d01ex1")
    world.later(days=7)
    world.submit("d01ex2")
    weeks = rewards.leaderboard()
    assert [w["current"] for w in weeks] == [True, False] and weeks[0]["start"] == "2026-01-12"


def test_solution_and_explanation_come_only_with_a_pass(world):
    (content.ROOT / "week1" / "day01" / "ex1" / "explain.md").write_text("**Because** it works.\n")
    missed = course.submit("d01ex1", "learn", "0")
    assert "explain" not in missed and "solution" not in missed
    passed = course.submit("d01ex1", "learn", "3")
    assert passed["explain"] == "**Because** it works." and passed["solution"] == "x"
