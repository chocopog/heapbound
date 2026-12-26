"""The only place that asks what time it is, so tests can fake it."""
import datetime


def now():
    return datetime.datetime.now()


def today():
    return now().date()


def week_of(date):
    year, week, _ = date.isocalendar()
    return f"{year}-W{week:02d}"


def week_start(date):
    return date - datetime.timedelta(days=date.weekday())
