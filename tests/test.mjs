// The instrument itself (build/unari.wasm): its tuning, its rules, every screen and card. node tests/test.mjs
import fs from "fs"; import path from "path"; import { fileURLToPath } from "url";
const root = path.join(path.dirname(fileURLToPath(import.meta.url)), ".."), mod = new WebAssembly.Module(fs.readFileSync(root + "/build/unari.wasm"));
let bad = 0, n = 0; const ok = (what, v) => { n++; if (!v) { bad++; console.log("FAIL", what); } }, near = (a, b, e) => Math.abs(a - b) <= e;
const mk = () => { const x = new WebAssembly.Instance(mod).exports; x.init(); return x; };
const run = (x, s) => { let pk = 0, sum = 0, c = 0; for (let i = 0; i < s * 44100 / 1024; i++) { const p = x.mix(1024) >> 2, f = new Float32Array(x.memory.buffer, p * 4, 3072); for (let j = 0; j < 1024; j++) for (const v of [f[j], f[2048 + j]]) { if (!(Math.abs(v) <= 1.01)) pk = 99; pk = Math.max(pk, Math.abs(v)); sum += v * v; c++; } x.panel(1024 / 44100); } return { pk, rms: Math.sqrt(sum / c) }; };
const tap = (x, b) => { x.btn(b, 1); x.panel(0.03); x.btn(b, 0); x.panel(0.03); }, key = (x, k) => { x.key_(k, 1); x.panel(0.03); x.mix(1024); x.key_(k, 0); x.panel(0.03); }, chord = (x, b) => { x.btn(7, 1); x.panel(0.02); x.btn(b, 1); x.btn(b, 0); x.btn(7, 0); x.panel(0.02); };
const [FX, SEL, ENV, LFO, EDIT, GLO, HOME, SAVE, ARP, SEQ, PLAY, REC, DN, UP] = Array(14).keys(), PLUCK = 1, LOCK = 3, TWIN = 5, ERASE = 8, strings = (x) => [0, 1, 2, 3, 4, 5].filter((i) => x.probe(2, i)).length;
{ // the tuning: pure is pure, and a beat is a beat
  const x = mk(), sa = x.probe(9, 0); ok("SA is C3", near(sa, 130.813, 0.01)); run(x, 6); ok("A is the low SA", near(x.probe(0, 0), sa / 2, 0.005)); ok("B is Pa, 3/4 of SA", near(x.probe(0, 1), sa * 0.75, 0.005)); ok("B stands still", x.probe(3, 1) === 1);
  ok("D beats at half a beat a second", near(x.probe(1, 3), 0.5, 0.02)); for (let i = 0; i < 3; i++) x.enc(1, 1); ok("ALGORITHM goes to D", x.probe(4, 0) === 3); key(x, LOCK); run(x, 14); ok("LOCK brings it home", x.probe(3, 3) === 1 && near(x.probe(0, 3), sa, 0.005));
  chord(x, DN); run(x, 10); ok("UNDO puts the beat back", near(x.probe(1, 3), 0.5, 0.03)); chord(x, DN); run(x, 14); ok("and REDO", x.probe(3, 3) === 1);
  tap(x, ARP); x.enc(4, 2); run(x, 6); ok("BEAT is in beats a second", near(x.probe(1, 3), 1, 0.03)); }
{ // the keys
  const x = mk(); run(x, 1); ok("four strings to begin with", strings(x) === 4); key(x, 19); ok("a white key adds a string", strings(x) === 5 && x.probe(4, 0) === 4); key(x, 19); ok("and takes it off", strings(x) === 4);
  key(x, 19); key(x, 21); ok("six", strings(x) === 6); key(x, 23); ok("and no more", strings(x) === 6); key(x, ERASE); ok("ERASE", strings(x) === 5); key(x, TWIN); ok("TWIN of nothing is nothing", strings(x) === 5);
  const y = mk(); run(y, 1); y.enc(1, 1); key(y, TWIN); run(y, 5); ok("TWIN: half a beat above", strings(y) === 5 && near(y.probe(1, 4), 0.5, 0.03) && y.probe(4, 0) === 4);
  const z = mk(); run(z, 1); tap(z, REC); z.key_(11, 1); run(z, 1); z.key_(11, 0); ok("REC: a key retunes and adds none", strings(z) === 4 && !near(z.probe(0, 0), 65.4, 2)); }
{ // the pages: SELECT stops at the ends, a button comes back to where it was, a page goes back to HOME
  const x = mk(); tap(x, FX); ok("FX opens ECHO", x.probe(5, 0) === 12); x.enc(0, 1); x.enc(0, 1); x.enc(0, 1); x.enc(0, 1); x.enc(0, 1); ok("SELECT stops at GRIND", x.probe(5, 0) === 15); tap(x, ARP); tap(x, FX); ok("FX comes back to GRIND", x.probe(5, 0) === 15); for (let i = 0; i < 300; i++) x.panel(0.033); ok("and HOME after 8 s", x.probe(5, 0) === 0);
  tap(x, ARP); tap(x, ARP); ok("pressed again, the next page", x.probe(5, 0) === 5); tap(x, SAVE); ok("SAVE tapped: PRESETS", x.probe(5, 0) === 24); tap(x, SAVE); ok("and back", x.probe(5, 0) === 5); }
{ // every card fits, and there is one for every knob; help changes nothing
  const x = mk(); ok("cards: " + x.cards(), x.cards() === 0); run(x, 0.5); const was = Array.from({ length: 50 }, (_, i) => x.probe(6, i)).join(); x.btn(UP, 1); for (let i = 0; i < 20; i++) x.panel(0.033); for (let p = 0; p < x.probe(10, 0); p++) for (let k = 0; k < 7; k++) { x.enc(k, 1); x.panel(0.02); } for (let k = 0; k < 27; k++) { x.key_(k, 1); x.panel(0.02); x.key_(k, 0); } for (let b = 0; b < 13; b++) if (b !== SAVE) { x.btn(b, 1); x.panel(0.02); x.btn(b, 0); } x.btn(UP, 0); x.panel(0.02);
  ok("OCT+ held changes nothing", was === Array.from({ length: 50 }, (_, i) => x.probe(6, i)).join() && strings(x) === 4 && x.probe(8, 0) === 0 && x.probe(5, 0) === 0); }
{ // a macro lets go, and is kept
  const x = mk(); run(x, 0.2); x.key_(10, 1); x.enc(3, 20); run(x, 0.3); x.key_(10, 0); run(x, 2); ok("a macro let go changes nothing", x.probe(6, 0) === 0); x.key_(10, 1); x.enc(3, 10); key(x, LOCK); x.key_(10, 0); x.panel(0.02); ok("kept, it is the knob's", x.probe(6, 0) === 10); }
{ // every built-in drone: sound, no fault, not too loud; and loading one cuts nothing
  const x = mk(); for (let m = 0; m < x.probe(12, 0); m++) { const y = mk(); tap(y, SAVE); y.enc(3, m); y.enc(4, 1); tap(y, PLAY); const a = run(y, 9); ok(`drone ${m}: ${a.pk.toFixed(2)} ${a.rms.toFixed(3)}`, a.pk < 1 && a.rms > 0.03 && a.rms < 0.5); } }
{ // kept drones come back
  const x = mk(); run(x, 0.3); x.enc(2, 1); tap(x, SAVE); x.enc(3, -7); x.enc(5, 1); x.enc(5, 1); ok("SAVE twice saves", x.save_due() === 1); const b = new Uint8Array(x.memory.buffer, x.save_buf(), x.save_size()).slice(); const y = mk(); new Uint8Array(y.memory.buffer, y.save_buf(), y.save_size()).set(b); ok("and it opens", y.save_open() === 1); tap(y, SAVE); y.enc(3, -7); y.enc(4, 1); y.panel(0.02); ok("as it was", y.probe(7, 8) === 1);
  const z = mk(); new Uint8Array(z.memory.buffer, z.save_buf(), z.save_size()).fill(255); ok("nonsense is not opened", z.save_open() === 0); }
const J = { S: 1, r: 16 / 15, R: 9 / 8, g: 6 / 5, G: 5 / 4, m: 4 / 3, M: 45 / 32, P: 3 / 2, d: 8 / 5, D: 5 / 3, n: 9 / 5, N: 15 / 8 }, WHITE = [0, 2, 4, 6, 7, 9, 11, 12, 14, 16, 18, 19, 21, 23, 24, 26];
const SCALES = "SRGmPDN SRGmPDn SRgmPDn SRgmPdn SrgmPdn SrGmPdN SRGMPDN SrGMDN SrGMPdN SrgMPdN SRGPD SRmPD Sgmdn SRGPN SRgPD SRmPn SgmdN SRgmPdN SRGmPdn SRgMPDN SrGmPDn SrGmMdN SrmPn SrgMdN SRmPD SRGPD SrmPd SrmMn".split(" "), FIRST = "PPPPPPPNPPPPmPPPmPPPPmPNPPPm";
{ // every raga: the white keys are its notes and no others, pure; and the tanpura's first string is the one it wants
  for (let q = 0; q < SCALES.length; q++) { const x = mk(), sa = x.probe(9, 0); run(x, 0.3); x.show(19); x.enc(3, q + 1); ok("raga " + q, x.probe(6, 46) === q + 1); x.show(18); x.enc(3, 1); x.show(20); x.enc(4, -20); const s = SCALES[q]; let good = 1;
    run(x, 5); ok(`raga ${q}: first string ${FIRST[q]}`, near(x.probe(0, 1), sa * J[FIRST[q]] / 2, 0.05));
    WHITE.forEach((k, w) => { x.key_(k, 1); run(x, 0.1); const f = [4, 5].map((i) => x.probe(2, i) ? x.probe(0, i) : 0), want = sa * J[s[w % s.length]] * 2 ** (Math.floor(w / s.length) - 1); if (!f.some((v) => near(v, want, want * 0.0005))) good = 0; x.key_(k, 0); run(x, 0.1); }); ok(`raga ${q}: its keys`, good);
    x.show(4); x.enc(3, 40); const top = x.probe(7, 0); ok(`raga ${q}: RATIO stays in it`, top === { N: 18, n: 17, D: 14, d: 13 }[s.at(-1)]); } }
{ // meend: a held key slides to the next, in one string, and back
  const x = mk(), sa = x.probe(9, 0); x.show(18); x.enc(3, 1); x.show(19); x.enc(3, 1); run(x, 2); x.key_(WHITE[7], 1); run(x, 1.5); ok("one more string", strings(x) === 5 && near(x.probe(0, 4), sa, 0.05)); x.key_(WHITE[11], 1); run(x, 0.05); const mid = x.probe(0, 4); run(x, 4);
  ok("slides up to PA", strings(x) === 5 && mid > sa * 1.001 && mid < sa * 1.49 && near(x.probe(0, 4), sa * 1.5, 0.1)); x.key_(WHITE[11], 0); run(x, 4); ok("and back to SA", near(x.probe(0, 4), sa, 0.1)); x.key_(WHITE[7], 0); run(x, 30); ok("let go, it leaves", strings(x) === 4); }
{ // every sound, alone and as the keys' own: heard, no fault, none far louder than another
  for (let k = 0; k < 18; k++) { const x = mk(); x.show(6); x.enc(3, k); const f = x.probe(7, 8); ok("sound " + k, f === k); x.enc(1, 0); tap(x, PLAY); const a = run(x, 6); ok(`sound ${k}: ${a.pk.toFixed(2)}`, a.pk < 1 && a.rms > 0.02);
    const y = mk(); y.show(1); y.show(18); y.enc(3, 1); y.show(20); y.enc(3, k + 1); y.key_(12, 1); const b = run(y, 3); ok(`lead ${k}: ${b.pk.toFixed(2)}`, strings(y) === 5 && b.pk < 1); } }
{ // drones kept by the first browser version still open, and are the same drones
  const b = fs.readFileSync(root + "/tests/save1.bin"), x = mk(); ok("the old save is shorter", b.length < x.save_size()); new Uint8Array(x.memory.buffer, x.save_buf(), b.length).set(b); ok("and opens", x.save_open() === 1); x.show(24); x.enc(3, -7); x.enc(4, 1);
  const G = "10,6,9,16,10,16,6,0,0,20,8,10,12,10,10,5,13,16,9".split(",").map(Number); ok("with its settings", G.every((v, i) => x.probe(6, i + 1) === v) && x.probe(6, 46) === 0 && x.probe(6, 48) === 5 && strings(x) === 4); const a = run(x, 5); ok("and its sound", a.rms > 0.03); }
{ // and by the second, with its raga and the keys' sound
  const b = fs.readFileSync(root + "/tests/save2.bin"), x = mk(); new Uint8Array(x.memory.buffer, x.save_buf(), b.length).set(b); ok("the second version's save opens", x.save_open() === 1); x.show(24); x.enc(3, -7); x.enc(4, 1); ok("and is the same", x.probe(6, 46) === 7 && x.probe(6, 47) === 8 && x.probe(6, 48) === 10 && x.probe(6, 49) === 12 && strings(x) === 4); }
{ // breath: a voice alone stops for one, BREATH off never; the tuning underneath stays pure
  const env = (br) => { const x = mk(); key(x, ERASE); for (let i = 0; i < 3; i++) { x.enc(1, 1); } const y = mk(); y.show(24); y.enc(3, 18); y.enc(4, 1); tap(y, PLAY); for (let i = 0; i < 4; i++) { y.enc(1, 1); key(y, ERASE); } y.show(9); y.enc(6, br); run(y, 6); let lo = 9, hi = 0; for (let i = 0; i < 90; i++) { const r = run(y, 0.2).rms; lo = Math.min(lo, r); hi = Math.max(hi, r); } return [lo / hi, strings(y)]; };
  const a = env(0), b = env(-20); ok(`breath: ${a}`, a[0] < 0.25); ok(`none: ${b}`, b[0] > 0.45);
  const x = mk(); x.show(6); x.enc(3, 15); run(x, 12); ok("shomyo's shake leaves the tuning alone", x.probe(3, 0) === 1); }
{ // the landscape and the mark: to look at. The star comes when all is pure, a pluck lets a leaf fall, and nothing in the drone changes
  const x = mk(), all = () => Array.from({ length: 50 }, (_, i) => x.probe(6, i)).join(), has = (v, x0, y0, x1, y1) => { const p = x.panel(0), m = new Uint8Array(x.memory.buffer, p, 14400); let n = 0; for (let y = y0; y < y1; y++) for (let c = x0; c < x1; c++) n += m[y * 120 + c] === v; return n; };
  const look = (s) => { for (let i = 0; i < s * 30; i++) { x.mix(1472); x.panel(1 / 30); } }; const was = all(); tap(x, GLO); ok("GLO opens the landscape", x.probe(5, 0) === 21); look(5); ok("one string beats: no star", has(7, 90, 15, 108, 33) === 0); ok("four lines on the water", [1, 2, 3, 4].every((c) => has(c, 0, 80, 120, 120) > 40) && has(5, 0, 80, 120, 120) === 0);
  for (let i = 0; i < 3; i++) x.enc(1, 1); key(x, LOCK); look(16); ok("all pure: the star", has(7, 90, 15, 108, 33) > 8); ok("the water is flat", has(4, 0, 100, 120, 101) > 60); tap(x, PLAY); look(1.5); ok("a leaf falls", [1, 2, 3, 4].some((c) => has(c, 40, 20, 110, 80) > 5)); ok("and the page stays", x.probe(5, 0) === 21); ok("nothing changed", was === all());
  tap(x, GLO); ok("then ABOUT", x.probe(5, 0) === 22); x.enc(3, 1); ok("KNOB 1: the mark", x.probe(5, 0) === 23 && has(8, 0, 0, 120, 120) > 1500); x.enc(3, -1); ok("and back to ABOUT", x.probe(5, 0) === 22); }
{ // any hands at all: no fault in twenty minutes of knocking about
  const x = mk(); let s = 7; const r = (k) => (s = (s * 1103515245 + 12345) >>> 0) % 65536 % k; let worst = 0; for (let i = 0; i < 9000; i++) { const w = r(10); if (w < 5) x.enc(r(7), r(2) ? r(4) + 1 : -r(4) - 1); else if (w < 7) x.btn(r(14), r(2)); else x.key_(r(27), r(2)); if (i % 3 === 0) worst = Math.max(worst, run(x, 0.03).pk); } ok("knocked about: " + worst, worst < 1.01); }
console.log(bad ? `${bad} of ${n} failed` : `all ${n} pass`); process.exit(bad ? 1 : 0);
