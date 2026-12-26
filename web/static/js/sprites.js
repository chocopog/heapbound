// Original pixel art. Each picture is rows of letters; each letter is a colour.
// Rows marked `half` are mirrored, so monsters only need their left side.
const COLOURS = {
  k: "#3d4668", w: "#f4f1e6", r: "#e4574f", o: "#ef8d3c", y: "#f2b84b", n: "#8a5a34", m: "#5e3b25",
  g: "#5fbf7f", d: "#2f7a55", b: "#6aa9ff", v: "#3a5fb5", p: "#b07ce8", q: "#6a3fa0", s: "#aeb6c8", t: "#6b738a",
};

const ART = {
  gem: ["..bbbb..", ".bwbbvb.", "bwbbbbvv", "bbbbbvvv", ".bbbvvv.", "..bbvv..", "...bv..."],
  flame: ["...r....", "..rr..r.", ".rrorrr.", ".roooorr", "rroyyoor", "royywyor", ".rywwyr.", "..ryyr.."],
  star: ["...yy...", "...yy...", "yyywyyyy", ".yywyyy.", "..yyyy..", ".yyyyyy.", ".yy..yy.", "yy....yy"],
  freeze: ["b..bb..b", ".b.bb.b.", "..bwwb..", "bbwwwwbb", "bbwwwwbb", "..bwwb..", ".b.bb.b.", "b..bb..b"],
  hint: [".nnnnnn.", "nwwwwwwn", ".wtttsw.", ".wwwwww.", ".wttssw.", ".wwwwww.", "nwwwwwwn", ".nnnnnn."],
  scroll: [".nnnnnn.", "nwwwwwwn", ".wrrrrw.", ".wwwwww.", ".wrrrww.", ".wwwwww.", "nwwwwwwn", ".nnnnnn."],
  solution: [".yyy....", "yy.yy...", "y...y...", "yy.yyyyy", ".yyyyyyy", ".....y.y", ".....y.y", "........"],
  boost: ["..ssss..", "...ss...", "...ss...", "..swws..", ".spppps.", "spwpppps", "sppppwps", ".ssssss."],
  chest: ["..nnnnnn..", ".nmmmmmmn.", "nmmmmmmmmn", "nyyyyyyyyn", "nmmmyymmmn", "nmmmyymmmn", "nmmmmmmmmn", "nnnnnnnnnn"],
  trophy: ["yyyyyyyy", "y.ywyy.y", "y.ywyy.y", ".yywyyy.", "..yyyy..", "...yy...", "...yy...", "..nnnn.."],
  lock: ["..ssss..", ".ss..ss.", ".s....s.", "tttttttt", "tttkkttt", "tttkkttt", "tttttttt", "tttttttt"],

  // The Off-by-One: a beetle with one leg too many on each side.
  "Off-by-One Beetle": { half: [
    "....k...", ".....k..", "......kr", ".....krr", "..k.krwk", ".k..krrk", "k..krrrr", "..krrrkr", "kkkrrrrr", "...krkrr",
    "kkkrrrrr", "...krrkr", "kkkkrrrr", "k...krrr", "kkk..kkk", "k......."] },
  // The Iterator Hydra: heads that keep pointing at places that moved.
  "Iterator Hydra": { half: [
    ".kkk....", "kgggk..k", "kgwkk.kg", "kggggkkg", ".kkggkgw", "...kggkg", "...kgggk", "....kggg", "....kggg", "...kgggd",
    "..kgggdd", ".kgggddd", ".kggdddd", "kgggdddd", "kggggggg", "kkkkkkkk"] },
  // The Dangling Phantom: it still points at something that is long gone.
  "Dangling Phantom": { half: [
    "....kkkk", "..kkwwww", ".kwwwwww", ".kwwwwww", "kwwkkwww", "kwwkrwww", "kwwkkwww", "kwwwwwww", "kwwwwwkk", "kwwwwkrr",
    "kswwwwkk", "ksswwwww", "kssswwww", "kssksssw", "ksk.kssk", ".k...kk."] },
  // The Hash Collider: two bodies stuck in one bucket.
  "Hash Collider": { half: [
    "..kkkk..", ".kppppk.", "kpwkpppk", "kpkkpppk", "kppppppq", ".kpwwpqq", "..kppqqq", ".kttttkk", "ktsssstt", "ktstttts",
    "ktsttttt", "ktssssss", ".ktttttt", ".kt.t.tt", "..kkkkkk", "........"] },
  // The Endless Loop: a snake that caught its own tail.
  "Endless Loop": { half: [
    "....kkkk", "..kkbbbb", ".kbbbvvv", "kbbvkkkk", "kbvk....", "kbvk....", "kbbk....", "kbvk....", "kbvk....", "kbbk....",
    "kbvk....", "kbbvkkkk", ".kbbbvbw", "..kkbbbk", "....kkbb", "......kr"] },
  // The Midpoint Mimic: a chest that is never quite in the middle.
  "Midpoint Mimic": { half: [
    "...kkkkk", "..knnnnn", ".knmmmmm", ".knmkwkm", ".knmkkkm", ".kyyyyyy", ".kwkwkwk", ".kkkkkkk", ".krrrrrr", ".kwkwkwk",
    ".kyyyyyy", ".knmmmyy", ".knmmmyk", ".knmmmmm", ".knnnnnn", "..kkkkkk"] },
  // The Stack Colossus: a tower that keeps calling itself.
  "Stack Colossus": { half: [
    "....kkkk", "...ksssw", "...kskkw", "...kssss", "..kkkkkk", ".kttttts", ".ktskkss", ".ktsssss", "kkkkkkkk", "ktttttss",
    "kttskkks", "kttsssss", "kttkkkkk", "kttttsss", "kttk.ktt", "kkkk.kkk"] },
  mock: { half: [
    "...kkkkk", "..kyyyyy", ".kyywwww", "kyywwwwk", "kywwwwwk", "kywwwwwk", "kywwwwwk", "kywwwwwk", "kywwwwwr", "kywwwwww",
    "kywwwwww", "kyywwwww", ".kyywwww", "..kyyyyy", "...kkkkk", "..kk...."] },
};

export function sprite(name, size = 32) {
  const art = ART[name] ?? ART.star;
  const rows = Array.isArray(art) ? art : art.half.map((row) => row + [...row].reverse().join(""));
  const width = rows[0].length;
  const svg = document.createElementNS("http://www.w3.org/2000/svg", "svg");
  svg.setAttribute("viewBox", `0 0 ${width} ${rows.length}`);
  svg.setAttribute("width", size);
  svg.setAttribute("height", Math.round(size * rows.length / width));
  svg.setAttribute("shape-rendering", "crispEdges");
  svg.setAttribute("aria-hidden", "true");
  svg.classList.add("sprite");
  rows.forEach((row, y) => [...row].forEach((letter, x) => {
    if (letter === ".") return;
    const dot = document.createElementNS("http://www.w3.org/2000/svg", "rect");
    for (const [key, value] of Object.entries({ x, y, width: 1.02, height: 1.02, fill: COLOURS[letter] })) dot.setAttribute(key, value);
    svg.append(dot);
  }));
  return svg;
}
