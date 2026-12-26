// The shop: items, boosts and colour themes.
import { api, h } from "./util.js";
import { complain, play } from "./fx.js";
import { sprite } from "./sprites.js";
import { show } from "./main.js";

export async function shop(state) {
  const { items, themes, max_freezes } = await api("/shop");
  const act = (path, body = {}) => async () => {
    try { await api(path, body); play("buy"); show(); } catch (error) { complain(error); }
  };
  const buy = (key, price, full = false) => h("button", { class: "main", disabled: full || state.gems < price, onclick: act(`/shop/${key}`) },
    full ? "Full" : `${price} gems`);
  return h("div", { class: "page" }, h("h1", {}, "Shop"),
    h("p", { class: "soft" }, `You have ${state.gems} gems. Lessons, quests, level-ups and chests earn more.`),
    h("div", { class: "wares" }, items.map((item) => h("section", { class: "panel ware" }, sprite(item.key, 56),
      h("div", { class: "grow" }, h("h2", {}, item.name), h("p", {}, item.text), h("p", { class: "soft" }, `You own ${item.owned}.`),
        h("div", { class: "actions" }, buy(item.key, item.price, item.key === "freeze" && item.owned >= max_freezes),
          item.key === "boost" && item.owned ? h("button", { disabled: state.boost > 0, onclick: act("/boost") }, state.boost ? "Running" : "Activate") : null))))),
    h("h2", {}, "Themes"),
    h("div", { class: "wares themes" }, themes.map((theme) => h("section", { class: "panel", "data-theme": theme.key },
      h("div", { class: "swatches" }, ["--gold", "--pass", "--xp", "--fail"].map((c) => h("span", { style: `background:var(${c})` }))),
      h("h3", {}, theme.name),
      theme.key === state.theme ? h("p", { class: "soft" }, "In use") : theme.owned
        ? h("button", { onclick: act("/settings", { theme: theme.key }) }, "Use") : buy(theme.key, theme.price)))));
}
