// The skill tree: one path that winds down through seven regions.
import { api, address, h } from "./util.js";
import { sprite } from "./sprites.js";

const REGIONS = [
  [1, 7, "Foundations"], [8, 14, "Containers and sorting"], [15, 21, "Objects and memory"],
  [22, 29, "Lookup and order"], [30, 41, "Patterns"], [42, 47, "Links and recursion"], [48, 52, "Proving grounds"],
];

export async function map() {
  const days = await api("/map");
  const byDay = Object.fromEntries(days.map((d) => [d.day, d]));
  return h("div", { class: "page" }, h("h1", {}, "Skill tree"),
    h("p", { class: "soft" }, "Each node is a day. Finished days stay open, so you can go back to any lesson."),
    h("div", { class: "tree" }, REGIONS.map(([from, to, name]) => {
      const found = [];
      for (let n = from; n <= to; n++) if (byDay[n]) found.push(byDay[n]);
      if (!found.length) return null;
      const done = found.filter((d) => d.status === "finished").length;
      return h("section", { class: `region ${done === found.length ? "complete" : ""} ${found.some((d) => d.status !== "locked") ? "" : "dark"}` },
        h("div", { class: "regionname" }, h("h2", {}, name), h("span", { class: "tag" }, `${done} of ${found.length}`)),
        h("div", { class: "path" }, found.map(node)));
    })));
}

function node(d) {
  const locked = d.status === "locked";
  const inside = d.type !== "lesson" ? sprite(d.type === "boss" ? d.boss : "mock", 40) : h("b", {}, address(d.day));
  return h(locked ? "div" : "a", {
    class: `node ${d.status} ${d.type}`, href: locked ? null : `#/day/${d.day}`,
    title: `Day ${d.day}: ${d.title}${locked ? " (locked)" : ""}`,
  }, h("span", { class: "gemnode" }, inside), h("span", { class: "nodename" }, d.type === "boss" ? d.boss : d.title),
    locked ? null : h("small", {}, `${d.solved}/${d.exercises}`));
}
