"""SQLite storage. One connection guarded by one lock: there is only one learner."""
import os
import sqlite3
import threading
from contextlib import contextmanager

PATH = os.environ.get("HEAPBOUND_DB", "data/progress.db")
SCHEMA = """
CREATE TABLE IF NOT EXISTS meta (key TEXT PRIMARY KEY, value TEXT);
-- Every XP and gem change. `key` is unique, so nothing can be earned twice.
CREATE TABLE IF NOT EXISTS ledger (
  id INTEGER PRIMARY KEY, kind TEXT, amount INTEGER, key TEXT UNIQUE,
  reason TEXT, date TEXT, ts TEXT);
-- Things that happened: pass, first_try, write, lesson, day, recall. Quests count these.
CREATE TABLE IF NOT EXISTS events (id INTEGER PRIMARY KEY, type TEXT, ref TEXT, date TEXT);
CREATE TABLE IF NOT EXISTS exercises (
  id TEXT PRIMARY KEY, status TEXT DEFAULT 'open',      -- open, solved, failed, aside
  fails INTEGER DEFAULT 0, attempt_limit INTEGER,       -- NULL means unlimited
  hints INTEGER DEFAULT 0, revealed INTEGER DEFAULT 0, solved_on TEXT, draft TEXT);
CREATE TABLE IF NOT EXISTS submissions (
  id INTEGER PRIMARY KEY, exercise TEXT, mode TEXT, code TEXT, passed INTEGER,
  total INTEGER, ok INTEGER, ts TEXT);
CREATE TABLE IF NOT EXISTS reviews (
  id INTEGER PRIMARY KEY, exercise TEXT, due TEXT, done TEXT,
  fails INTEGER DEFAULT 0, hints INTEGER DEFAULT 0, draft TEXT);
CREATE TABLE IF NOT EXISTS days (day INTEGER PRIMARY KEY, lesson_read TEXT, finished TEXT);
CREATE TABLE IF NOT EXISTS streak (date TEXT PRIMARY KEY, kind TEXT);  -- active or freeze
CREATE TABLE IF NOT EXISTS inventory (item TEXT PRIMARY KEY, amount INTEGER);
CREATE TABLE IF NOT EXISTS chests (id INTEGER PRIMARY KEY, source TEXT UNIQUE, label TEXT, opened TEXT);
CREATE TABLE IF NOT EXISTS achievements (key TEXT PRIMARY KEY, date TEXT);
CREATE TABLE IF NOT EXISTS fights (
  id INTEGER PRIMARY KEY, day INTEGER, started TEXT, ends TEXT,
  status TEXT);                                         -- active, won, lost
CREATE TABLE IF NOT EXISTS fight_hits (fight INTEGER, exercise TEXT, passed INTEGER,
  PRIMARY KEY (fight, exercise));
"""
_lock = threading.RLock()
_connection = None


def open_db(path=None):
    global _connection
    _connection = sqlite3.connect(path or PATH, check_same_thread=False, isolation_level=None)
    _connection.row_factory = sqlite3.Row
    _connection.executescript(SCHEMA)


@contextmanager
def transaction():
    """Everything inside happens completely or not at all."""
    with _lock:
        _connection.execute("BEGIN")
        try:
            yield
            _connection.execute("COMMIT")
        except BaseException:
            _connection.execute("ROLLBACK")
            raise


def run(sql, *values):
    return _connection.execute(sql, values)


def rows(sql, *values):
    return [dict(row) for row in run(sql, *values).fetchall()]


def row(sql, *values):
    found = run(sql, *values).fetchone()
    return dict(found) if found else None


def value(sql, *values):
    found = run(sql, *values).fetchone()
    return found[0] if found else None


def get_meta(key, default=None):
    found = value("SELECT value FROM meta WHERE key=?", key)
    return default if found is None else found


def set_meta(key, new_value):
    run("INSERT INTO meta VALUES (?,?) ON CONFLICT(key) DO UPDATE SET value=excluded.value",
        key, str(new_value))
