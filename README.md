# Heapbound

A C++ course that runs on your own computer: 52 days, one hour a day, from loops through classes and memory to easy LeetCode problems. It has 248 exercises, a built-in editor, and a game around it.

> **This project was made COMPLETELY by AI, to help with learning C++.** That includes the code, lessons, exercises, solutions, art and sounds. The only exceptions are the third-party editor and fonts listed under [Credits](#credits). AI can make mistakes, so if a lesson looks wrong, check it against a trusted source such as [cppreference](https://en.cppreference.com/).

## Start

```
sudo pacman -S --needed podman
./heapbound up
```

The first start downloads about 1.5 GB. After that it works offline. The app opens at http://127.0.0.1:8420, and only this computer can reach it.

You do not need g++ or Python on your system. They live inside the containers.

| Command | What it does |
|---|---|
| `./heapbound up` | build, start and open the app (also after you change its code) |
| `./heapbound down` | stop it |
| `./heapbound check` | compile every reference solution and run its tests (about a minute) |
| `./heapbound check 12` | the same for day 12 only |
| `./heapbound test` | run the app's own tests, including attacks on the sandbox |
| `./heapbound backup` | copy your progress into `backups/` |
| `./heapbound logs` | show messages from both containers |

Port taken? Use `HEAPBOUND_PORT=9000 ./heapbound up`.
To start over, run `./heapbound down` and delete `data/progress.db`.

## The rules

- **Your day moves when you finish it.** Skip a week, and the next lesson is still waiting. Nothing piles up.
- **Attempts are unlimited.** Wrong answers never count as failing. *Run* tries your code with your own input and is not an attempt.
- **Failing means looking at the solution.** It costs gems, needs 3 failed attempts first, and the exercise comes back blank 3 days later.
- **Challenge mode:** before your first attempt you can set a limit. If you run out, that counts as failing too.
- **Stuck?** After 3 failed attempts you can set an exercise aside, finish the day, and come back later for full XP.
- **Reviews** take at most 10 minutes a day. The rest wait. If none are due, you get an old exercise as a warm-up, without XP.
- **XP** is paid once per exercise and once per scheduled review.
- **Timed battles** last 35 minutes and allow no help. Losing does not block the next day, and you can try again.

## How it works

```
browser --> web container ------- Unix socket ------> runner container
            FastAPI, SQLite                           g++, your code
            127.0.0.1 only                            no network
```

The runner never sees expected outputs or solutions. It has a read-only disk and no network. Each job runs as its own unprivileged user with limits: 10 s to compile, 2 s per test, 256 MB, 64 KB of output.

| File | What is in it |
|---|---|
| `web/app/settings.py` | **every number in the game**: XP, prices, quests, chest odds |
| `web/app/course.py` | days, attempts, reviews, battles |
| `web/app/rewards.py` | XP, gems, streaks, quests, achievements |
| `web/app/grader.py` | compares your output with the expected output |
| `web/app/errors.py` | plain-English explanations of errors: a list you can extend |
| `web/app/main.py` | the web routes |
| `web/static/js/` | one file per screen |
| `runner/server.py` | compiles and runs code inside the sandbox |

## Add or change exercises

Lessons and exercises are plain files. A running app picks up changes as soon as you reload the page.

```
content/week1/day05/
  lesson.md
  ex1/  prompt.md  starter.cpp  solution.cpp  explain.md  tests.json  harness.cpp
```

`lesson.md` starts with a header. `practice` can appear several times. For a timed day, add `type: mock`, or `type: boss` plus `boss: Name`.

```
---
title: Arrays
topic: Indexes and bounds
practice: Two Sum | https://leetcode.com/problems/two-sum/
---
The lesson text, at most 900 words.
```

`prompt.md` works the same way. `kind` is `predict`, `fix`, `gap` or `write`:

```
---
title: Largest value
kind: write
hint: The first hint, a small push.
hint: The second hint, almost the answer.
---
The task.
```

`explain.md` is shown with the solution, and after you pass. It has no header. Say what the idea is, why it works, what it costs, and how it compares with a simpler way. Once one exercise of a day has it, `./heapbound check` wants it for the whole day.

`tests.json` is a list of inputs and expected outputs: `[{"in": "1 2 3\n", "out": "3\n"}]`.

- For a **full program**, leave out `harness.cpp`. The tests use normal input and output.
- For a **function**, add a `harness.cpp` that reads the input and calls it. `content/common/harness.h` does most of the work:

```cpp
#include "solution.cpp"
#include "harness.h"

int main() {
    auto nums = read<std::vector<int>>();   // one line per argument
    print(largest(nums));
}
```

For linked lists and trees, include `list.h` or `tree.h` before `solution.cpp`.
A `predict` exercise has the same code in `starter.cpp` and `solution.cpp`, one test, and an `explain:` line in its header.

Then run `./heapbound check`. It makes sure that each solution passes, that no starter code passes already, and that lessons are short enough.

## Credits

CodeMirror 5 (MIT), and the fonts Atkinson Hyperlegible, JetBrains Mono and Pixelify Sans (SIL Open Font License). The licence texts are next to the files in `web/static/`. All art, sounds, lessons and problem texts were made by AI for this project.
