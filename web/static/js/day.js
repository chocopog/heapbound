// One day: a lesson with its exercises, or a timed battle.
import { api, address, clock, colourCode, h } from "./util.js";
import { celebrate, complain } from "./fx.js";
import { sprite } from "./sprites.js";
import { exerciseRow } from "./today.js";
import { refresh, show } from "./main.js";

export function healthBar(fight) {
  return h("div", { class: "bar health", role: "img", "aria-label": `Health ${fight.health} of ${fight.max}` },
    h("div", { class: "fill", style: `width:${(fight.health / fight.max) * 100}%` }),
    h("span", {}, `${fight.health} / ${fight.max}`));
}

// Counts down on screen. Returns a function that stops it.
export function countdown(element, seconds, atZero) {
  const end = Date.now() + seconds * 1000;
  const tick = () => {
    const left = Math.round((end - Date.now()) / 1000);
    element.textContent = clock(left);
    element.classList.toggle("urgent", left < 300);
    if (left <= 0) { clearInterval(timer); atZero(); }
  };
  const timer = setInterval(tick, 500);
  tick();
  return () => clearInterval(timer);
}

function battle(day) {
  const { fight } = day, boss = day.type === "boss", name = boss ? day.boss : "Mock test";
  const active = fight.status === "active";
  const timer = h("span", { class: "timer" });
  const act = (path) => async () => {
    try {
      const result = await api(path, {});
      if (result.gained) await celebrate(result.gained);
      show();
    } catch (error) { complain(error); }
  };
  const stories = {
    none: "Once you start, the clock runs until you win, leave or run out of time. Help is off.",
    active: "Every test you pass takes one health. Only your best result per problem counts.",
    won: `${boss ? "Defeated" : "Passed"}. You can play it again for practice, but the reward is paid only once.`,
    lost: "It got away this time. Practise the problems below without the clock, then try again. Losing does not block the next day.",
  };
  const list = fight.status === "none" ? null : h("div", {}, h("h2", {}, "Problems"), day.exercises.map((e) => {
    const row = exerciseRow(e, active ? "fight" : "learn");
    if (active) row.lastChild.textContent = `${fight.hits[e.id] ?? 0} / ${e.tests} tests`;
    return row;
  }));
  const node = h("div", { class: "arena" },
    h("p", { class: "soft address" }, `${address(day.day)} · Day ${day.day}`), h("h1", {}, name),
    h("div", { class: `monster ${fight.health === 0 ? "beaten" : ""}` }, sprite(boss ? day.boss : "mock", 200)),
    healthBar(fight), active ? timer : null,
    h("div", { class: "lesson", html: day.html }), h("p", {}, stories[fight.status]),
    active ? h("button", { onclick: act("/fight/leave") }, "Leave the battle")
      : h("button", { class: "main", onclick: act(`/day/${day.day}/fight`) },
        `${fight.status === "none" ? "Start" : "Try again"} (${fight.minutes} minutes)`),
    list);
  const stop = active ? countdown(timer, fight.seconds, act(`/day/${day.day}/finish`)) : null;
  return { node, leave: stop };
}

export async function day(state, number) {
  const info = await api(`/day/${number}`);
  if (info.type !== "lesson") return battle(info);

  const read = h("button", { class: "main" }, "I have read this");
  read.onclick = async () => {
    try {
      const { gained } = await api(`/day/${number}/read`, {});
      await refresh();
      await celebrate(gained);
      const next = info.exercises.find((e) => e.status === "open");
      location.hash = next ? `#/exercise/${next.id}/learn` : "#/today";
    } catch (error) { complain(error); }
  };
  return h("div", { class: "columns" },
    h("article", { class: "panel" }, h("p", { class: "soft address" }, `${address(info.day)} · ${info.topic}`),
      h("h1", {}, info.title), colourCode(h("div", { class: "lesson", html: info.html })),
      info.lesson_read ? h("p", { class: "soft" }, "You have read this lesson.") : read),
    h("aside", {}, h("section", { class: "panel" }, h("h2", {}, "Exercises"), info.exercises.map((e) => exerciseRow(e))),
      info.practice.length ? h("section", { class: "panel" }, h("h2", {}, "On LeetCode"),
        h("p", { class: "soft" }, "Optional practice that matches this lesson."),
        info.practice.map((p) => h("a", { class: "outside", href: p.url, target: "_blank", rel: "noreferrer" }, p.name))) : null));
}
