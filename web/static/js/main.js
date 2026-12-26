// Starts the app: top bar, navigation and which screen to show.
import { api, clock, h } from "./util.js";
import { complain, setMuted } from "./fx.js";
import { sprite } from "./sprites.js";
import { today } from "./today.js";
import { day } from "./day.js";
import { exercise } from "./exercise.js";
import { map } from "./map.js";
import { shop } from "./shop.js";
import { records } from "./records.js";

const SCREENS = { "": today, today, day, exercise, map, shop, records };
const LINKS = [["today", "Today"], ["map", "Map"], ["shop", "Shop"], ["records", "Records"]];
let shownXp = null;   // where the XP bar stood last time, so it can animate from there
let boostTimer = null;

// Fetch the learner's state and redraw the top bar. Screens call this after every change.
export async function refresh() {
  const state = await api("/state");
  document.documentElement.dataset.theme = state.theme;
  setMuted(state.muted);
  drawTop(state);
  return state;
}

function stat(icon, text, label, extra = "") {
  return h("span", { class: `stat ${extra}`, title: label, "aria-label": `${label}: ${text}` }, sprite(icon, 20), String(text));
}

function drawTop(state) {
  const here = location.hash.slice(2).split("/")[0] || "today";
  const share = (state.into / state.need) * 100;
  const levelled = shownXp && shownXp.level !== state.level;
  const start = shownXp === null ? share : levelled ? 0 : shownXp.share;
  const fill = h("div", { class: "fill", style: `width:${start}%` });
  const boost = state.boost ? stat("boost", clock(state.boost), "Double XP time left", "boosting") : null;
  document.getElementById("top").replaceChildren(
    h("a", { class: "brand", href: "#/today" }, "Heapbound"),
    h("nav", { "aria-label": "Main" }, LINKS.map(([key, text]) =>
      h("a", { href: `#/${key}`, "aria-current": key === here ? "page" : null }, text))),
    h("div", { class: "stats" },
      h("div", { class: "level", title: `${state.into} of ${state.need} XP to the next level` },
        h("span", {}, `Level ${state.level}`), h("div", { class: "bar xp" }, fill)),
      state.combo > 1 ? h("span", { class: "stat combo", title: "First-try passes in a row" }, `Combo ${state.combo} (x${state.combo_factor.toFixed(1)})`) : null,
      boost,
      stat("flame", state.streak.days, "Day streak", state.streak.today ? "" : "waiting"),
      stat("gem", state.gems, "Gems"),
      h("button", {
        class: "quiet", "aria-pressed": String(state.muted),
        onclick: async () => { await api("/settings", { muted: !state.muted }).catch(complain); refresh(); },
      }, state.muted ? "Sound off" : "Sound on")));
  if (start !== share) {
    fill.parentElement.classList.add("glow");
    fill.getBoundingClientRect();              // make the browser notice the starting width
    fill.style.width = share + "%";
  }
  shownXp = { level: state.level, share };
  clearInterval(boostTimer);
  if (boost) {
    let left = state.boost;
    boostTimer = setInterval(() => {
      left -= 1;
      if (left <= 0) { clearInterval(boostTimer); refresh(); } else boost.lastChild.textContent = clock(left);
    }, 1000);
  }
}

let leave = null;   // a screen may return a function to clean up timers
let visit = 0;
export async function show() {
  const turn = ++visit;
  const [name, ...rest] = location.hash.slice(2).split("/");
  const view = document.getElementById("view");
  if (leave) { leave(); leave = null; }
  try {
    const state = await refresh();
    const screen = await (SCREENS[name] ?? today)(state, ...rest);
    if (turn !== visit) { screen.leave?.(); return; }   // the learner already moved on
    leave = screen.leave ?? null;
    view.replaceChildren(screen.node ?? screen);
    screen.ready?.();
    scrollTo(0, 0);
  } catch (error) {
    view.replaceChildren(h("div", { class: "panel narrow" }, h("h1", {}, "That did not load"),
      h("p", {}, error.message), h("a", { class: "button", href: "#/today" }, "Back to today")));
  }
}

addEventListener("hashchange", show);
show();
