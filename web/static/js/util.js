// Small helpers shared by every screen.

export async function api(path, body) {
  const options = body === undefined ? {} : {
    method: "POST", headers: { "Content-Type": "application/json" }, body: JSON.stringify(body),
  };
  let response, data;
  try {
    response = await fetch("/api" + path, options);
    data = await response.json();
  } catch {
    throw new Error("Heapbound is not answering. Is it still running? Try ./heapbound up");
  }
  if (!response.ok) throw new Error(data.error || "That request was not valid.");
  return data;
}

// h("p", {class: "x", onclick: f}, "text", child) builds a DOM element.
// Text is always added as text, never as HTML.
export function h(tag, props = {}, ...children) {
  const element = document.createElement(tag);
  for (const [key, value] of Object.entries(props)) {
    if (value === null || value === undefined || value === false) continue;
    if (key.startsWith("on")) element.addEventListener(key.slice(2), value);
    else if (key === "html") element.innerHTML = value;   // only for Markdown rendered by our server
    else if (key === "style") element.style.cssText = value;
    else element.setAttribute(key, value === true ? "" : value);
  }
  element.append(...children.flat().filter((c) => c !== null && c !== undefined && c !== false));
  return element;
}

export function clock(seconds) {
  const s = Math.max(0, seconds);
  return `${Math.floor(s / 60)}:${String(s % 60).padStart(2, "0")}`;
}

export const address = (day) => "0x" + day.toString(16).toUpperCase().padStart(2, "0");

export const KIND = { predict: "Predict the output", fix: "Fix the bug", gap: "Fill the gap", write: "Write it" };

// Colour the C++ blocks inside rendered Markdown.
export function colourCode(root) {
  for (const code of root.querySelectorAll("pre code")) {
    if (!code.className.includes("cpp")) continue;
    const text = code.textContent;
    code.classList.add("cm-s-default");
    CodeMirror.runMode(text, "text/x-c++src", code);
  }
  return root;
}
