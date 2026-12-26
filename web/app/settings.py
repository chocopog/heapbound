"""Every number that shapes the game. Change them freely, then run ./heapbound up."""

# --- learning ---
REVIEW_DELAY_DAYS = 3
REVIEW_MINUTES = 10
MINUTES = {"predict": 2, "fix": 3, "gap": 3, "write": 5}  # rough time per exercise in a review
SOLUTION_AFTER_FAILS = 3   # failed attempts before a solution can be bought
FIGHT_MINUTES = 35

# --- XP ---
XP = {"predict": 10, "fix": 15, "gap": 15, "write": 30}
XP_LESSON = 10
XP_FIGHT_WON = 100
COMBO_STEP = 0.1           # each first-try pass in a row adds 10%
COMBO_MAX = 2.0
BOOST_FACTOR = 2
BOOST_MINUTES = 30


def xp_to_next(level):
    """XP needed to go from `level` to the next one."""
    return 100 + 40 * (level - 1)


# --- gems ---
START_GEMS = 30
GEMS_LESSON_DAY = 10       # finishing a day
GEMS_LEVEL_UP = 15
GEMS_QUEST = {"daily": 5, "weekly": 25}
GEMS_FIGHT_WON = 30

# --- shop ---
MAX_FREEZES = 3
PRICES = {"freeze": 30, "hint": 5, "solution": 25, "boost": 35}
ITEMS = {
    "freeze": ("Streak freeze", "Covers one missed day automatically. You can hold 3."),
    "hint": ("Hint scroll", "Opens one hint on any exercise. Hints can also be bought on the spot."),
    "solution": ("Solution key", "Opens one solution after 3 failed attempts. The exercise comes back in 3 days."),
    "boost": ("XP boost", "Doubles the XP you earn for 30 minutes once you activate it."),
}
THEMES = {"slate": ("Slate", 0), "paper": ("Paper", 40), "amber": ("Amber tube", 60),
          "moss": ("Moss", 60), "plum": ("Plum", 60)}

# --- chests: (weight, item, smallest amount, largest amount) ---
CHEST = [(50, "gems", 10, 30), (18, "hint", 1, 2), (12, "freeze", 1, 1),
         (10, "boost", 1, 1), (6, "solution", 1, 1), (4, "gems", 60, 60)]

# --- quests: key, text, event counted, target ---
DAILY_QUESTS = [
    ("pass3", "Pass 3 exercises", "pass", 3),
    ("first2", "Pass 2 exercises on the first try", "first_try", 2),
    ("lesson", "Read a lesson", "lesson", 1),
    ("write1", "Write one solution from a blank file", "write", 1),
    ("recall", "Finish a review or warm-up", "recall", 1),
    ("xp60", "Earn 60 XP", "xp", 60),
    ("day", "Finish today's day on the map", "day", 1),
]
WEEKLY_QUESTS = [
    ("days4", "Finish 4 days", "day", 4),
    ("pass15", "Pass 15 exercises", "pass", 15),
    ("write8", "Write 8 solutions from a blank file", "write", 8),
    ("xp400", "Earn 400 XP", "xp", 400),
]
