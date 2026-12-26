---
title: queue
topic: First in, first out
practice: Number of Recent Calls | https://leetcode.com/problems/number-of-recent-calls/
practice: Implement Queue using Stacks | https://leetcode.com/problems/implement-queue-using-stacks/
practice: Time Needed to Buy Tickets | https://leetcode.com/problems/time-needed-to-buy-tickets/
---
A queue works like the line at a shop: you join at the back and leave from the front. The first one in is the first one out.

```cpp
#include <queue>
queue<int> q;
q.push(4);       // join at the back
q.push(9);
q.front();       // 4
q.pop();         // removes 4 and returns nothing
q.empty();       // false
```

As with a stack, check `empty()` before `front()` or `pop()`.

## Worked example

Players stand in a circle. Count from the front: every `k`-th player leaves. Who is left at the end?

```cpp
int lastPlayer(int n, int k) {
    queue<int> circle;
    for (int i = 1; i <= n; i++) circle.push(i);
    while (circle.size() > 1) {
        for (int i = 1; i < k; i++) {    // k - 1 players survive
            circle.push(circle.front()); // go to the back
            circle.pop();
        }
        circle.pop();                    // the k-th one leaves
    }
    return circle.front();
}
```

"Take from the front, put it at the back" turns a line into a circle.

## Stack or queue?

- Handle the **newest** first: stack.
- Handle the **oldest** first: queue.

Queues also help with time windows: new events join at the back, and events that are too old leave at the front. You will meet that again in the sliding window lessons, and once more with trees.

## Following the example

`n = 5`, `k = 2`, with the front on the left:

| the circle | leaves |
|---|---|
| 1 2 3 4 5 | 2 |
| 3 4 5 1 | 4 |
| 5 1 3 | 1 |
| 3 5 | 5 |
| 3 | nobody: 3 is left |

In each round `k - 1` players go to the back, and there are `n - 1` rounds. So it takes O(n · k) steps.

## Why not use a vector?

`v.erase(v.begin())` removes the first element, but all the others have to move up: O(n). `queue` does it in O(1), because inside it uses a `deque` (say "deck"), a container that is fast at **both** ends:

```cpp
deque<int> d = {4, 8};
d.push_front(1);       // 1 4 8
d.push_back(9);        // 1 4 8 9
d.pop_front();         // 4 8 9
d.pop_back();          // 4 8
cout << d[1];          // 8: indexes work too
```

Use a `deque` if you want to look inside, or if you work at both ends. Use a `queue` if the strict rule "in at the back, out at the front" is all you need.

## Time windows

Here is the pattern for "how many events in the last 10 seconds?":

```cpp
class Alarm {
public:
    bool tooMany(int now) {               // times only ever grow
        events.push(now);
        while (events.front() <= now - 10) events.pop();
        return events.size() > 3;
    }

private:
    queue<int> events;
};
```

The oldest event is always at the front. If it is still young enough, all the others are too, and you can stop. Each event enters once and leaves once, so on average a call costs O(1).

Think carefully about the border. Is an event from exactly 10 seconds ago still inside? Here it is not, because of `<=`.

## The priority_queue

In a hospital the most urgent case goes first, not the one who came first. That is a `priority_queue`. It lives in `<queue>` as well:

```cpp
priority_queue<int> urgent;
urgent.push(3);
urgent.push(9);
urgent.push(5);
cout << urgent.top();      // 9: always the largest
urgent.pop();              // removes the 9
```

`push` and `pop` take O(log n), and `top` takes O(1). If you want the smallest on top, write `priority_queue<int, vector<int>, greater<int>>`. It is made for questions such as "the k largest" and "always take the next best".

Three containers, three rules: a stack gives you the **newest**, a queue the **oldest**, and a priority_queue the **largest**.
