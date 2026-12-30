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
  tap(x, ARP); tap(x, ARP); ok("pressed again, the next page", x.probe(5, 0) === 5); tap(x, SAVE); ok("SAVE tapped: PRESETS", x.probe(5, 0) === 21); tap(x, SAVE); ok("and back", x.probe(5, 0) === 5); }
{ // every card fits, and there is one for every knob; help changes nothing
  const x = mk(); ok("cards: " + x.cards(), x.cards() === 0); run(x, 0.5); const was = Array.from({ length: 46 }, (_, i) => x.probe(6, i)).join(); x.btn(UP, 1); for (let i = 0; i < 20; i++) x.panel(0.033); for (let p = 0; p < 22; p++) for (let k = 0; k < 7; k++) { x.enc(k, 1); x.panel(0.02); } for (let k = 0; k < 27; k++) { x.key_(k, 1); x.panel(0.02); x.key_(k, 0); } for (let b = 0; b < 13; b++) if (b !== SAVE) { x.btn(b, 1); x.panel(0.02); x.btn(b, 0); } x.btn(UP, 0); x.panel(0.02);
  ok("OCT+ held changes nothing", was === Array.from({ length: 46 }, (_, i) => x.probe(6, i)).join() && strings(x) === 4 && x.probe(8, 0) === 0 && x.probe(5, 0) === 0); }
{ // a macro lets go, and is kept
  const x = mk(); run(x, 0.2); x.key_(10, 1); x.enc(3, 20); run(x, 0.3); x.key_(10, 0); run(x, 2); ok("a macro let go changes nothing", x.probe(6, 0) === 0); x.key_(10, 1); x.enc(3, 10); key(x, LOCK); x.key_(10, 0); x.panel(0.02); ok("kept, it is the knob's", x.probe(6, 0) === 10); }
{ // every built-in drone: sound, no fault, not too loud; and loading one cuts nothing
  const x = mk(); for (let m = 0; m < x.probe(12, 0); m++) { const y = mk(); tap(y, SAVE); y.enc(3, m); y.enc(4, 1); tap(y, PLAY); const a = run(y, 9); ok(`drone ${m}: ${a.pk.toFixed(2)} ${a.rms.toFixed(3)}`, a.pk < 1 && a.rms > 0.03 && a.rms < 0.5); } }
{ // kept drones come back
  const x = mk(); run(x, 0.3); x.enc(2, 1); tap(x, SAVE); x.enc(3, -7); x.enc(5, 1); x.enc(5, 1); ok("SAVE twice saves", x.save_due() === 1); const b = new Uint8Array(x.memory.buffer, x.save_buf(), x.save_size()).slice(); const y = mk(); new Uint8Array(y.memory.buffer, y.save_buf(), y.save_size()).set(b); ok("and it opens", y.save_open() === 1); tap(y, SAVE); y.enc(3, -7); y.enc(4, 1); y.panel(0.02); ok("as it was", y.probe(7, 8) === 1);
  const z = mk(); new Uint8Array(z.memory.buffer, z.save_buf(), z.save_size()).fill(255); ok("nonsense is not opened", z.save_open() === 0); }
{ // any hands at all: no fault in twenty minutes of knocking about
  const x = mk(); let s = 7; const r = (k) => (s = (s * 1103515245 + 12345) >>> 0) % 65536 % k; let worst = 0; for (let i = 0; i < 9000; i++) { const w = r(10); if (w < 5) x.enc(r(7), r(2) ? r(4) + 1 : -r(4) - 1); else if (w < 7) x.btn(r(14), r(2)); else x.key_(r(27), r(2)); if (i % 3 === 0) worst = Math.max(worst, run(x, 0.03).pk); } ok("knocked about: " + worst, worst < 1.01); }
console.log(bad ? `${bad} of ${n} failed` : `all ${n} pass`); process.exit(bad ? 1 : 0);
