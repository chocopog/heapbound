// The home screen: today's hour in three steps, plus quests, chests and streak.
import { api, address, h, KIND } from "./util.js";
import { complain, showPrize } from "./fx.js";
import { sprite } from "./sprites.js";
import { show } from "./main.js";

export function exerciseRow(e, mode = "learn") {
  const label = { solved: "Solved", failed: "Returns for review", aside: "Set aside", open: `${e.xp} XP` }[e.status];
  const text = mode === "learn" ? label : mode === "review" ? "Due now" : "No XP";
  return h("a", { class: `row ${mode === "learn" ? e.status : "open"}`, href: `#/exercise/${e.id}/${mode}` },
    h("span", { class: "mark" }), h("span", { class: "grow" }, h("strong", {}, e.title), h("small", {}, KIND[e.kind])),
    h("span", { class: "tag" }, text));
}

function step(minutes, title, ...body) {
  return h("section", { class: "step" }, h("div", { class: "minutes" }, h("b", {}, minutes), "min"),
    h("div", { class: "grow" }, h("h2", {}, title), ...body));
}

function reviewStep(state) {
  if (state.reviews.length) return step(10, "Review", state.reviews.map((e) => exerciseRow(e, "review")));
  if (state.warmup) {
    return step(10, "Review", h("p", {}, "Nothing is due. Rewrite this one from memory to warm up."), exerciseRow(state.warmup, "warmup"));
  }
  return step(10, "Review", h("p", { class: "soft" }, "Nothing to review today. Spend the time on the lesson."));
}

function quests(state) {
  return h("section", { class: "panel" }, h("h2", {}, "Quests"),
    state.quests.map((q) => h("div", { class: `quest ${q.done >= q.target ? "done" : ""}` },
      h("div", { class: "line" }, h("span", {}, q.text), h("span", { class: "tag" }, q.period === "weekly" ? `Weekly, ${q.gems} gems` : `${q.gems} gems`)),
      h("div", { class: "bar", title: `${q.done} of ${q.target}` }, h("div", { class: "fill", style: `width:${(q.done / q.target) * 100}%` })))),
    h("p", { class: "soft" }, "Finish all three daily quests for a chest."));
}

function streak(state) {
  const names = ["S", "M", "T", "W", "T", "F", "S"];
  const held = state.inventory.freeze;
  return h("section", { class: "panel" }, h("h2", {}, `${state.streak.days}-day streak`),
    h("div", { class: "week" }, state.streak.recent.map((d) =>
      h("div", { title: d.date }, h("span", { class: `dot ${d.kind}` }), names[new Date(d.date + "T12:00").getDay()]))),
    h("p", { class: "soft" }, `${state.streak.today ? "Today counts already." : "Pass one exercise to keep it going."} `
      + `You hold ${held} streak freeze${held === 1 ? "" : "s"}.`));
}

export async function today(state) {
  const chests = state.chests.map((chest) => h("button", {
    class: "chest", onclick: async () => {
      try { await showPrize(await api(`/chest/${chest.id}`, {})); show(); } catch (error) { complain(error); }
    },
  }, sprite("chest", 56), h("span", {}, `Open: ${chest.label}`)));

  const side = h("aside", {}, chests.length ? h("section", { class: "panel" }, chests) : null, quests(state), streak(state));
  if (!state.day) {
    return h("div", { class: "columns" }, h("div", {}, h("h1", {}, "You finished the course"),
      h("p", {}, `All ${state.days_total} days are done. Reviews still arrive when they are due, and every lesson stays open on the map.`),
      reviewStep(state)), side);
  }

  const day = await api(`/day/${state.day}`);
  const steps = [reviewStep(state)];
  if (day.type === "lesson") {
    steps.push(step(15, day.lesson_read ? "Lesson (read)" : "Lesson", h("p", {}, day.topic),
      h("a", { class: day.lesson_read ? "button" : "button main", href: `#/day/${day.day}` }, day.lesson_read ? "Read it again" : "Read the lesson")));
    steps.push(step(35, "Coding", day.exercises.map((e) => exerciseRow(e))));
  } else {
    const boss = day.type === "boss";
    steps.push(step(day.fight.minutes, boss ? `Boss: ${day.boss}` : "Mock test",
      h("div", { class: "line" }, sprite(boss ? day.boss : "mock", 96),
        h("p", { class: "grow" }, boss ? "Mixed problems against the clock, with no hints. Every test you pass takes one health."
          : "Mixed problems against the clock, with no hints, like a real interview round.")),
      h("a", { class: "button main", href: `#/day/${day.day}` }, boss ? "Go to the boss" : "Go to the test")));
  }
  return h("div", { class: "columns" }, h("div", {},
    h("p", { class: "soft address" }, `${address(day.day)} · Day ${day.day} of ${state.days_total}`),
    h("h1", {}, day.title),
    state.finished_today ? h("p", { class: "notice" }, "You already finished a day today. This is tomorrow's work: start early only if you feel like it.") : null,
    ...steps), side);
}
