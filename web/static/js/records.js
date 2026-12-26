// Weekly XP against your own past weeks, and achievements.
import { api, h } from "./util.js";
import { sprite } from "./sprites.js";

export async function records(state) {
  const data = await api("/profile");
  const best = Math.max(1, ...data.weeks.map((w) => w.xp));
  const date = (text) => new Date(text + "T12:00").toLocaleDateString(undefined, { day: "numeric", month: "short" });
  const place = data.weeks.findIndex((w) => w.current) + 1;
  const facts = [["Exercises passed", data.passes], ["Written from blank", data.writes], ["Best combo", data.best_combo],
    ["Best streak", data.best_streak], ["Days finished", `${state.days_finished} of ${state.days_total}`], ["Total XP", state.xp]];
  return h("div", { class: "page" }, h("h1", {}, "Records"),
    h("dl", { class: "facts" }, facts.map(([name, value]) => h("div", {}, h("dt", {}, name), h("dd", {}, String(value))))),
    h("div", { class: "columns" },
      h("section", { class: "panel" }, h("h2", {}, "You against you"),
        h("p", { class: "soft" }, data.weeks.length > 1 ? `This week is number ${place} of your ${data.weeks.length} weeks.` : "Your first week sets the score to beat."),
        h("ol", { class: "weeks" }, data.weeks.map((w) => h("li", { class: w.current ? "current" : "" },
          h("span", {}, w.current ? "This week" : `Week of ${date(w.start)}`),
          h("div", { class: "bar" }, h("div", { class: "fill", style: `width:${(w.xp / best) * 100}%` })), h("b", {}, `${w.xp} XP`))))),
      h("section", { class: "panel" }, h("h2", {}, "Achievements"), data.achievements.map((a) =>
        h("div", { class: `badge ${a.date ? "" : "missing"}` }, sprite(a.date ? "trophy" : "lock", 32),
          h("div", {}, h("strong", {}, a.title), h("small", {}, a.date ? `${a.text} (${date(a.date)})` : a.text)))))));
}
