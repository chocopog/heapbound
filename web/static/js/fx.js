// Sounds, sparks and messages. Sounds are made in the browser: no audio files.
import { h } from "./util.js";
import { sprite } from "./sprites.js";

let audio = null;
let muted = false;
export const setMuted = (value) => { muted = value; };
const calm = () => matchMedia("(prefers-reduced-motion: reduce)").matches;

// Each sound is a list of notes: [frequency, start, length] in seconds.
const SOUNDS = {
  pass: [[523, 0, .09], [784, .08, .16]],
  fail: [[196, 0, .12], [165, .1, .18]],
  hit: [[140, 0, .06], [90, .05, .1]],
  level: [[523, 0, .1], [659, .1, .1], [784, .2, .1], [1047, .3, .3]],
  chest: [[392, 0, .08], [523, .08, .08], [659, .16, .08], [988, .26, .3]],
  buy: [[880, 0, .06], [1175, .06, .12]],
  win: [[392, 0, .12], [523, .12, .12], [659, .24, .12], [784, .36, .12], [1047, .5, .45]],
};

export function play(name) {
  if (muted) return;
  audio ??= new AudioContext();
  audio.resume();
  for (const [frequency, start, length] of SOUNDS[name]) {
    const at = audio.currentTime + start;
    const tone = audio.createOscillator();
    const volume = audio.createGain();
    tone.type = name === "hit" || name === "fail" ? "triangle" : "square";
    tone.frequency.value = frequency;
    volume.gain.setValueAtTime(tone.type === "square" ? .04 : .14, at);
    volume.gain.exponentialRampToValueAtTime(.0001, at + length);
    tone.connect(volume).connect(audio.destination);
    tone.start(at);
    tone.stop(at + length);
  }
}

export function sparks(amount = 50) {
  if (calm()) return;
  const canvas = document.getElementById("sparks");
  const pen = canvas.getContext("2d");
  canvas.width = innerWidth;
  canvas.height = innerHeight;
  const style = getComputedStyle(document.documentElement);
  const colours = ["--gold", "--pass", "--xp"].map((name) => style.getPropertyValue(name));
  const bits = Array.from({ length: amount }, () => ({
    x: innerWidth / 2, y: innerHeight * .4, size: 4 + 4 * Math.floor(Math.random() * 2),
    dx: (Math.random() - .5) * 16, dy: -Math.random() * 12 - 2,
    colour: colours[Math.floor(Math.random() * colours.length)],
  }));
  let frames = 0;
  (function draw() {
    pen.clearRect(0, 0, canvas.width, canvas.height);
    if (frames++ > 80) return;
    for (const bit of bits) {
      bit.x += bit.dx; bit.y += bit.dy; bit.dy += .45;
      pen.fillStyle = bit.colour;
      pen.fillRect(Math.round(bit.x / 4) * 4, Math.round(bit.y / 4) * 4, bit.size, bit.size);
    }
    requestAnimationFrame(draw);
  })();
}

export function toast(text, icon = null, kind = "") {
  const box = h("div", { class: `toast ${kind}` }, icon && sprite(icon, 28), h("span", {}, text));
  document.getElementById("toasts").append(box);
  setTimeout(() => box.classList.add("leaving"), 4200);
  setTimeout(() => box.remove(), 4600);
}

export const complain = (error) => toast(error.message, null, "bad");

export function dialog(title, ...content) {
  const close = h("button", { class: "main" }, "Continue");
  const box = h("dialog", {}, h("h2", {}, title), ...content, close);
  close.onclick = () => box.close();
  box.onclose = () => box.remove();
  document.body.append(box);
  box.showModal();
  return new Promise((done) => box.addEventListener("close", done));
}

const PRIZE = { gems: "gems", hint: "hint scroll", freeze: "streak freeze", boost: "XP boost", solution: "solution key" };

export function showPrize(prize) {
  play("chest");
  sparks(70);
  const icon = prize.item === "gems" ? "gem" : prize.item;
  const plural = prize.amount > 1 && prize.item !== "gems" ? "s" : "";
  return dialog("Chest opened", h("div", { class: "prize" }, sprite(icon, 96),
    h("p", { class: "big" }, `${prize.amount} ${PRIZE[prize.item]}${plural}`)));
}

// Show everything the server says was earned by one action.
export async function celebrate(gained) {
  if (gained.xp) toast(`+${gained.xp} XP`, "star", "good");
  for (const quest of gained.quests ?? []) toast(`Quest done: ${quest}`, "scroll", "good");
  for (const title of gained.achievements ?? []) toast(`Achievement: ${title}`, "trophy", "good");
  if (gained.level_up) {
    play("level");
    sparks(90);
    await dialog(`Level ${gained.level_up}`, h("div", { class: "prize" }, sprite("star", 96),
      h("p", {}, "You levelled up and found some gems.")));
  }
  if (gained.day_finished) {
    play("win");
    sparks(120);
    await dialog(`Day ${gained.day_finished} finished`, h("div", { class: "prize" }, sprite("flame", 96),
      h("p", {}, "That is today's work done. The next day is open whenever you are ready.")));
  }
}
