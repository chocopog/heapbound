// The exercise screen: problem on the left, editor and results on the right.
import { api, colourCode, h, KIND } from "./util.js";
import { celebrate, complain, dialog, play, sparks } from "./fx.js";
import { countdown, healthBar } from "./day.js";
import { backspace, copyLines, moveLines, newline, quotes, selectNext } from "./keys.js";
import { sprite } from "./sprites.js";
import { refresh, show } from "./main.js";

const BLANK = "// Start from here. Nothing is filled in on purpose.\n\n";

export async function exercise(state, id, mode = "learn") {
  const info = await api(`/exercise/${id}?mode=${mode}`);
  const day = mode === "fight" ? await api(`/day/${info.day}`) : null;
  const predict = info.kind === "predict";
  const original = info.starter || BLANK;
  const results = h("div", { class: "results", "aria-live": "polite" });
  const page = {};

  // --- the editor (or the answer box for predictions)
  let read, editor = null, input;
  const box = h("div", { class: "editor" });
  let saveTimer = null;
  const save = () => api(`/exercise/${id}/draft`, { mode, answer: read() }).catch(() => {});
  const saveSoon = () => { clearTimeout(saveTimer); saveTimer = setTimeout(() => { saveTimer = null; save(); }, 800); };
  if (predict) {
    input = h("textarea", { rows: 6, spellcheck: "false", "aria-label": "Your prediction", placeholder: "Type exactly what the program prints" });
    input.value = info.draft ?? "";
    input.oninput = saveSoon;
    read = () => input.value;
    box.append(h("pre", { class: "given" }, h("code", { class: "cpp" }, info.starter)), input);
    colourCode(box);
  } else {
    editor = CodeMirror(box, {
      value: info.draft ?? info.last ?? original, mode: "text/x-c++src", lineNumbers: true, indentUnit: 4,
      smartIndent: true,  // typing } moves it back; Enter has its own rules in keys.js
      matchBrackets: true, styleActiveLine: true, autoCloseBrackets: { explode: "" },  // "": Enter is ours
      screenReaderLabel: "Code editor",
      extraKeys: {
        "Ctrl-Enter": () => submit(), "Ctrl-/": "toggleComment",
        Tab: (cm) => cm.somethingSelected() ? cm.indentSelection("add") : cm.execCommand("insertSoftTab"),
        Enter: newline, Backspace: backspace, "Shift-Tab": "indentLess", Esc: () => submitButton.focus(),
        "Alt-Up": moveLines(-1), "Alt-Down": moveLines(1), "Ctrl-D": selectNext,
        "Shift-Alt-Up": copyLines(-1), "Shift-Alt-Down": copyLines(1),
        Insert: () => {},  // otherwise it switches to overwrite mode, where typing replaces the next letter
      },
    });
    editor.addKeyMap(quotes);  // asked before the bracket closer
    editor.on("change", saveSoon);
    read = () => editor.getValue();
  }

  // --- submitting
  const submitButton = h("button", { class: "main", onclick: () => submit() }, predict ? "Check my answer" : "Submit");
  const custom = h("textarea", { rows: 3, spellcheck: "false", "aria-label": "Your own input" });
  custom.value = info.sample;
  const runButton = h("button", { onclick: tryOut }, "Run");
  let busy = false;

  async function whileBusy(button, text, work) {
    if (busy) return;
    busy = true;
    const old = button.textContent;
    button.textContent = text;
    submitButton.disabled = runButton.disabled = true;
    try { await work(); } catch (error) { complain(error); }
    button.textContent = old;
    submitButton.disabled = runButton.disabled = false;
    busy = false;
  }

  function submit() {
    return whileBusy(submitButton, "Checking...", async () => {
      const result = await api(`/exercise/${id}/submit`, { mode, answer: read() });
      showResult(result);
      state = await refresh();
      const { gained } = result;
      if (gained.damage) {
        play("hit");
        page.monster?.classList.add("hurt");
        setTimeout(() => page.monster?.classList.remove("hurt"), 400);
      } else play(result.ok ? "pass" : "fail");
      if (result.ok) sparks(40);
      if (mode === "fight") {
        const fresh = await api(`/day/${info.day}`);
        page.health.replaceChildren(healthBar(fresh.fight));
        if (gained.fight_won) {
          page.stop();
          play("win");
          sparks(160);
          await dialog(day.type === "boss" ? `${day.boss} defeated` : "Mock test passed",
            h("div", { class: "prize" }, sprite("chest", 96), h("p", {}, "A chest is waiting on the Today screen.")));
        }
      }
      await celebrate(gained);
      if (gained.fight_won) location.hash = "#/today";
      else if (mode === "learn" || (mode === "review" && !result.ok)) drawSide(await api(`/exercise/${id}?mode=${mode}`));
      if (result.out_of_attempts) show();
    });
  }

  function tryOut() {
    return whileBusy(runButton, "Running...", async () => {
      const result = await api(`/exercise/${id}/run`, { code: read(), input: custom.value });
      const run = result.runs[0];
      results.replaceChildren(...compilerReport(result.compile), run ? h("div", { class: "test" },
        h("b", {}, "Your run"), run.note ? h("p", { class: "note" }, run.note) : null,
        h("pre", {}, run.stdout || "(it printed nothing)"), rawBlock(run.stderr)) : "");
    });
  }

  // --- results
  const rawBlock = (text) => text ? h("details", {}, h("summary", {}, "Raw message"), h("pre", {}, text)) : null;

  function compilerReport(compile) {
    if (!compile || (!compile.stderr && compile.ok)) return [];
    const jump = (line) => { if (line && editor) { editor.setCursor(line - 1, 0); editor.focus(); } };
    return [h("div", { class: `compiler ${compile.ok ? "warned" : "broken"}` },
      h("h3", {}, compile.ok ? "It compiled, with warnings" : "It did not compile"),
      compile.explained.length > 1 && !compile.ok ? h("p", { class: "soft" }, "Fix the first one first. The others often disappear with it.") : null,
      h("div", { class: "sidebyside" },
        h("ol", {}, compile.explained.map((e) => h("li", {},
          e.line ? h("button", { class: "link", onclick: () => jump(e.line) }, `Line ${e.line}`) : null, " ", e.plain))),
        h("pre", {}, compile.stderr)))];
  }

  function testReport(test, number) {
    const cell = (label, text) => h("div", {}, h("small", {}, label), h("pre", {}, text || "(nothing)"));
    return h("details", { class: `test ${test.ok ? "good" : "bad"}`, open: !test.ok && number === firstBad },
      h("summary", {}, `Test ${number + 1}: ${test.ok ? "passed" : { wrong: "wrong output", skipped: "not run" }[test.status] ?? "stopped"}`),
      test.note ? h("p", { class: "note" }, test.note) : null,
      h("div", { class: "cells" }, cell("Input", test.input), cell("Expected", test.expected), cell("Your output", test.actual)),
      rawBlock(test.stderr));
  }

  const explanation = (result) => result.explain
    ? colourCode(h("div", { class: "lesson explain", html: result.explain })) : "";
  const referenceSolution = (result) => result.solution
    ? h("details", { open: true }, h("summary", {}, "Compare with the reference solution"),
      colourCode(h("pre", { class: "given" }, h("code", { class: "cpp" }, result.solution)))) : "";

  let firstBad = -1;
  function showResult(result) {
    firstBad = result.tests.findIndex((t) => !t.ok);
    const heading = result.ok ? (mode === "warmup" ? "Still got it." : "All tests passed.")
      : predict ? "Not quite. Trace it line by line, writing down each variable." : `${result.passed} of ${result.total} tests passed.`;
    results.replaceChildren(
      h("div", { class: `verdict ${result.ok ? "good" : "bad"}` }, h("strong", {}, heading),
        result.ok ? h("button", { class: "main", onclick: next }, "Next") : null),
      ...(result.ok ? [referenceSolution(result), explanation(result)] : []),
      ...compilerReport(result.compile), ...result.tests.map(testReport));
    results.scrollIntoView({ block: "nearest", behavior: "smooth" });
  }

  async function next() {
    if (mode === "fight") { location.hash = `#/day/${info.day}`; return; }
    if (mode !== "learn") { location.hash = "#/today"; return; }
    const { exercises } = await api(`/day/${info.day}`);
    const open = exercises.find((e) => e.status === "open");
    location.hash = open ? `#/exercise/${open.id}/learn` : "#/today";
  }

  // --- help: hints, solution, challenge mode
  const side = h("div", { class: "help" });
  function drawSide(now) {
    const act = (path, body = {}) => async () => {
      try {
        const result = await api(`/exercise/${id}/${path}`, body);
        play("buy");
        state = await refresh();
        if (path === "solution") {
          await dialog("Solution", h("p", {}, now.status === "solved" || now.revealed ? "" : "This exercise comes back blank in 3 days. Read this slowly, then close it and try to retell it."),
            colourCode(h("pre", { class: "given" }, h("code", { class: "cpp" }, result.solution))), explanation(result));
          await celebrate(result.gained);
          if (!now.revealed && now.status !== "solved") {   // it just became a failed exercise
            if (mode === "review") location.hash = "#/today"; else show();
            return;
          }
        }
        if (path === "aside") { await celebrate(result.gained); return next(); }
        drawSide(await api(`/exercise/${id}?mode=${mode}`));
      } catch (error) { complain(error); }
    };
    const parts = [];
    if (now.can_limit) {
      const pick = h("select", { "aria-label": "Attempt limit" },
        [[0, "Unlimited attempts"], [1, "1 attempt"], [2, "2 attempts"], [3, "3 attempts"], [5, "5 attempts"], [10, "10 attempts"]]
          .map(([n, text]) => h("option", { value: n, selected: (now.limit ?? 0) === n }, text)));
      pick.onchange = () => act("limit", { limit: Number(pick.value) || null })();
      parts.push(h("label", {}, "Challenge mode ", pick),
        h("p", { class: "soft" }, "You can change this only before your first attempt. If you run out, the exercise counts as failed."));
    } else if (now.limit && now.status === "open") {
      parts.push(h("p", { class: "notice" }, `Challenge: ${now.limit - now.fails} of ${now.limit} attempts left.`));
    }
    if (mode === "learn" || mode === "review") {
      now.hints.forEach((hint, i) => parts.push(h("p", { class: "hint" }, h("b", {}, `Hint ${i + 1}. `), hint)));
      const left = now.hints_total - now.hints.length;
      const owned = state.inventory;
      if (left && now.status !== "solved" && (mode === "review" || now.status !== "failed")) {
        parts.push(h("button", { onclick: act("hint") }, owned.hint ? "Use a hint scroll" : `Hint (${now.prices.hint} gems)`));
      }
      const free = mode === "learn" && (now.revealed || now.status === "solved");
      const unlocked = free || now.fails >= now.solution_after || (mode === "learn" && now.status === "failed");
      if (unlocked) {
        parts.push(h("button", { onclick: act("solution") },
          free ? "See the solution" : owned.solution ? "Use a solution key" : `See the solution (${now.prices.solution} gems)`));
        if (!free) parts.push(h("p", { class: "soft" }, "Looking counts as failing: no XP today, and it returns in 3 days."));
      } else if (!predict || now.fails) {
        parts.push(h("p", { class: "soft" }, `The solution unlocks after ${now.solution_after} failed attempts (${now.fails} so far).`));
      }
      if (mode === "learn" && now.status === "open" && now.fails >= now.solution_after) {
        parts.push(h("button", { onclick: act("aside") }, "Set aside for now"),
          h("p", { class: "soft" }, "This lets you finish the day. You can come back any time for full XP."));
      }
    }
    side.replaceChildren(...parts);
  }
  if (mode !== "fight" && mode !== "warmup") drawSide(info);

  // --- put the page together
  const waiting = mode === "learn" && info.status === "failed";
  if (waiting) submitButton.hidden = true;
  const timer = h("span", { class: "timer" });
  if (day) {
    page.monster = h("div", { class: "monster" }, sprite(day.type === "boss" ? day.boss : "mock", 72));
    page.health = h("div", { class: "grow" }, healthBar(day.fight));
    page.stop = countdown(timer, day.fight.seconds, () => { location.hash = `#/day/${info.day}`; });
  }
  const back = day ? `#/day/${info.day}` : "#/today";
  const node = h("div", {},
    day ? h("div", { class: "fightbar" }, page.monster, page.health, timer) : null,
    h("div", { class: "workbench" },
      h("article", { class: "panel" },
        h("p", { class: "soft address" }, h("a", { href: back }, "Back"), ` · ${KIND[info.kind]} · ${mode === "warmup" ? "warm-up, no XP" : `${info.xp} XP`}`),
        h("h1", {}, info.title), colourCode(h("div", { class: "lesson", html: info.html })),
        waiting ? h("p", { class: "notice" }, `This one returns blank on ${info.review_due}. You can experiment here until then, but not submit.`) : null,
        side),
      h("div", {}, box,
        h("div", { class: "actions" }, submitButton, predict ? null : runButton,
          predict ? null : h("span", { class: "soft" }, "Ctrl+Enter submits. Run is free and never counts as an attempt."),
          predict ? null : h("button", {
            class: "quiet", onclick: () => { if (confirm("Replace your code with the original?")) editor.setValue(original); },
          }, "Reset")),
        predict ? null : h("details", { class: "custom" }, h("summary", {}, "Input for Run"), custom),
        results)));
  return {
    node,
    ready: () => { editor?.refresh(); (editor ?? input).focus(); },
    leave: () => { page.stop?.(); if (saveTimer) { clearTimeout(saveTimer); save(); } },
  };
}
