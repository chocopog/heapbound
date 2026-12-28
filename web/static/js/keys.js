// Keys for the code editor. Enter looks at the line you are on, not at the braces
// around it, so code you placed by hand stays where you put it.
// vendor/closebrackets.js closes brackets and quotes.

const UNIT = 4;
const width = (text) => text.match(/^\s*/)[0].length;

// The code on a line up to `end`, without comments and outer spaces.
function codeOn(cm, line, end = Infinity) {
  return cm.getLineTokens(line).filter((t) => !/\bcomment\b/.test(t.type ?? ""))
    .map((t) => t.string.slice(0, Math.max(0, end - t.start))).join("").trim();
}

// True for "if (...)", "for (...)", "while (...)", "else" and "do" without a {
function opensOneLine(code) {
  const text = code.replace(/^}\s*/, "");
  if (/^(else|do)$/.test(text)) return true;
  const head = text.match(/^(?:else\s+)?(?:if(?:\s+constexpr)?|for|while)\s*(?=\()/);
  if (!head) return false;
  let depth = 0;
  for (let i = head[0].length; i < text.length; i++) {
    if (text[i] === "(") depth++;
    if (text[i] === ")" && --depth === 0) return i === text.length - 1;
  }
  return false;
}

function indentAfter(cm, { line, ch }) {
  const own = width(cm.getLine(line));
  const code = codeOn(cm, line, ch);
  if (/[{(\[]$/.test(code) || opensOneLine(code) || /^(case\b.*|default\s*):$/.test(code)) return own + UNIT;
  if (/^(public|private|protected)\s*:$/.test(code)) {
    let block = cm.getStateAfter(line).context;
    while (block && block.type !== "}") block = block.prev;
    return block ? Math.max(own, block.indented + UNIT) : own;
  }
  // The single statement under an if or loop is finished: go back to the if.
  let back = own;
  if (code.endsWith(";")) {
    for (let above = line - 1; above >= 0; above--) {
      const text = codeOn(cm, above);
      if (!text) continue;
      const there = width(cm.getLine(above));
      if (there >= back || !opensOneLine(text)) break;
      back = there;
    }
  }
  return back;
}

export function newline(cm) {
  cm.operation(() => {
    const spots = cm.listSelections().map((range) => {
      const from = range.from(), to = range.to();
      const before = cm.getLine(from.line).slice(0, from.ch);
      if (!before.trim()) return { from, to, text: "\n" + before };
      const rest = cm.getLine(to.line).slice(to.ch);
      const end = { line: to.line, ch: to.ch + width(rest) };
      const inner = indentAfter(cm, from);
      const outer = "\n" + " ".repeat(Math.max(0, inner - UNIT));
      // {|} opens up into three lines, with the cursor on the middle one
      const pair = codeOn(cm, from.line, from.ch).slice(-1) + rest.trim().slice(0, 1);
      if (["{}", "()", "[]"].includes(pair)) return { from, to: end, text: "\n" + " ".repeat(inner) + outer, up: true };
      return { from, to: end, text: rest.trim().startsWith("}") ? outer : "\n" + " ".repeat(inner) };
    });
    cm.setSelections(spots.map((s) => ({ anchor: s.from, head: s.to })));
    cm.replaceSelections(spots.map((s) => s.text), "end", "+input");
    cm.setSelections(cm.listSelections().map(({ head }, i) => {
      const line = head.line - (spots[i]?.up ? 1 : 0);
      const at = spots[i]?.up ? { line, ch: cm.getLine(line).length } : head;
      return { anchor: at, head: at };
    }));
    cm.scrollIntoView(null);
  });
}

// In the spaces before the code, Backspace removes one whole step.
export function backspace(cm) {
  const { line, ch } = cm.getCursor();
  const before = cm.getLine(line).slice(0, ch);
  if (cm.listSelections().length > 1 || cm.somethingSelected() || !/^ +$/.test(before)) return CodeMirror.Pass;
  cm.replaceRange("", { line, ch: ch - (ch % UNIT || UNIT) }, { line, ch }, "+delete");
}

// Quotes stay single in a comment and after a backslash, as in "say \"hi\"".
const quote = (mark) => (cm) => {
  if (cm.listSelections().length > 1 || cm.somethingSelected()) return CodeMirror.Pass;
  const at = cm.getCursor();
  const escaped = cm.getLine(at.line).slice(0, at.ch).match(/\\*$/)[0].length % 2 === 1;
  if (!escaped && !/\bcomment\b/.test(cm.getTokenTypeAt(at) ?? "")) return CodeMirror.Pass;
  cm.replaceSelection(mark, "end", "+input");
};
export const quotes = { "'\"'": quote('"'), "'''": quote("'") };

function chosenLines(cm) {
  const { anchor, head } = cm.listSelections()[0];
  const [from, to] = CodeMirror.cmpPos(anchor, head) < 0 ? [anchor, head] : [head, anchor];
  const last = to.line > from.line && to.ch === 0 ? to.line - 1 : to.line;
  const shift = (by) => cm.setSelection({ line: anchor.line + by, ch: anchor.ch }, { line: head.line + by, ch: head.ch });
  return { first: from.line, last, shift };
}

// Swaps the chosen lines with the line above (-1) or below (1).
export const moveLines = (by) => (cm) => cm.operation(() => {
  const { first, last, shift } = chosenLines(cm);
  const top = by < 0 ? first - 1 : first, bottom = by < 0 ? last : last + 1;
  if (top < 0 || bottom > cm.lastLine()) return;
  const end = { line: bottom, ch: cm.getLine(bottom).length };
  const lines = cm.getRange({ line: top, ch: 0 }, end).split("\n");
  if (by < 0) lines.push(lines.shift()); else lines.unshift(lines.pop());
  cm.replaceRange(lines.join("\n"), { line: top, ch: 0 }, end, "+move");
  shift(by);
});

// Repeats the chosen lines and leaves the cursor in the upper (-1) or lower (1) copy.
export const copyLines = (by) => (cm) => cm.operation(() => {
  const { first, last, shift } = chosenLines(cm);
  const text = cm.getRange({ line: first, ch: 0 }, { line: last, ch: cm.getLine(last).length });
  cm.replaceRange(text + "\n", { line: first, ch: 0 }, undefined, "+copy");
  shift(by < 0 ? 0 : last - first + 1);
});

// Selects the word at the cursor, then adds the next place it appears.
export function selectNext(cm) {
  if (!cm.somethingSelected()) {
    const { anchor, head } = cm.findWordAt(cm.getCursor());
    return cm.setSelection(anchor, head);
  }
  const spots = cm.listSelections(), text = cm.getValue(), word = cm.getSelections()[0];
  if (!word) return;
  const taken = new Set(spots.map((s) => cm.indexFromPos(s.from())));
  let at = text.indexOf(word, cm.indexFromPos(spots[spots.length - 1].to()));
  if (at < 0) at = text.indexOf(word);
  if (!taken.has(at)) cm.addSelection(cm.posFromIndex(at), cm.posFromIndex(at + word.length));
}
