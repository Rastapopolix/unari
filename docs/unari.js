// SPDX-License-Identifier: GPL-3.0-only
// The site's pictures: the firmware's own C (unari.wasm, made by `make`), moving with no sound. A press stops and starts one; still under reduced motion.
const still = matchMedia("(prefers-reduced-motion: reduce)"), day = () => document.documentElement.classList.contains("day"), FX = 0, SAVE = 7, PLAY = 10, LOCK = 3;
const mod = await WebAssembly.compile(await (await fetch(new URL("unari.wasm", import.meta.url))).arrayBuffer());
const make = () => { const x = new WebAssembly.Instance(mod).exports; x.init(); x.boot_at(9999); return x; };
const paint = (c, x, p) => { if (c.width !== 120) c.width = c.height = 120; const g = c.getContext("2d"), im = g.createImageData(120, 120), m = new Uint8Array(x.memory.buffer), k = x.colours(); for (let i = 0; i < 14400; i++) { const v = k + 3 * (m[p + i] & 15); im.data[4 * i] = m[v]; im.data[4 * i + 1] = m[v + 1]; im.data[4 * i + 2] = m[v + 2]; im.data[4 * i + 3] = 255; } g.putImageData(im, 0, 0); };
const tap = (x, b) => { x.btn(b, 1); x.panel(.03); x.btn(b, 0); x.panel(.03); }, key = (x, k) => { x.key_(k, 1); x.panel(.02); x.key_(k, 0); x.panel(.02); }, held = (x, r, d) => { x.btn(SAVE, 1); x.enc(r, d); x.btn(SAVE, 0); };
/* pages by number, as in src/panel.c */
const P = { DRONE: 0, STRING: 4, HARM: 7, SCALE: 19, LAND: 21, PRESETS: 25 };
const string = (x, i) => { while (x.probe(4, 0) !== i) x.enc(1, 1); };
const apart = (x) => { x.show(P.STRING); [0, 2, -3, 1].forEach((d, i) => { string(x, i); if (d) x.enc(4, d); }); }, home = (x) => { for (let i = 0; i < 4; i++) { string(x, i); key(x, LOCK); } string(x, 0); };
/* what each picture does: set, once; then turn, every so many seconds. x.panel(3) lets a word on the screen pass */
const DO = {
  land: { set: (x) => { tap(x, PLAY); apart(x); string(x, 0); x.show(P.LAND); x.panel(3); }, every: 14, turn: (x, n) => { n % 2 ? home(x) : apart(x); string(x, 0); x.show(P.LAND); x.panel(3); } },
  beat: { set: (x) => { tap(x, PLAY); apart(x); string(x, 0); x.show(P.DRONE); x.panel(3); } },
  lock: { set: (x) => { apart(x); x.show(P.DRONE); string(x, 2); x.panel(3); }, every: 5, turn: (x, n) => { if (n % 2) key(x, LOCK); else { x.show(P.STRING); x.enc(4, -3); x.show(P.DRONE); x.panel(1.3); } } },
  lace: { set: (x) => { tap(x, PLAY); x.show(P.DRONE); x.panel(3); }, every: 2.4, turn: (x) => x.enc(1, 1) },
  kinds: { set: (x) => { tap(x, PLAY); x.panel(3); }, every: 3.2, turn: (x, n) => { if (n % 5) held(x, 0, 1); else for (let i = 0; i < 4; i++) held(x, 0, -1); } },
  scale: { set: (x) => { x.show(P.SCALE); x.enc(3, 7); x.panel(3); }, every: 2.4, turn: (x) => x.enc(3, 1) },
  voice: { set: (x) => { for (let i = 0; i < 3; i++) held(x, 0, 1); tap(x, PLAY); x.show(P.HARM); x.panel(3); } },
};
function live(c) {
  const x = make(), d = DO[c.dataset.do]; let on = !still.matches, seen = false, was = 0, n = 0, left = d.every || 1e9;
  const run = (s) => x.quiet(Math.round(s * 1378)), draw = (dt) => { if (x.is_day() !== +day()) x.set_day(+day()); paint(c, x, x.panel(dt)); };
  run(1); d.set(x); run(c.dataset.do === "land" ? 4 : 1.5); draw(.03);
  new IntersectionObserver((r) => { seen = r[0].isIntersecting; }).observe(c); c.addEventListener("click", () => { on = !on; }); addEventListener("themechange", () => draw(0));
  const tick = (t) => { requestAnimationFrame(tick); const dt = Math.min((t - was) / 1000, .1); if (!on || !seen || document.hidden) { was = t; return; } if (dt < .032) return; was = t; run(dt); if ((left -= dt) < 0) { left = d.every; d.turn(x, ++n); } draw(dt); }; requestAnimationFrame(tick);
}
/* the install page's: the logo (src/boot.c). c.prog says how far the writing has got, { at, failed }; with none it is made once, and rests. It follows smoothly */
function way(c) {
  const x = make(); let t = 0, was = 0, shown = 0, seen = false;
  const step = (dt) => { const p = c.prog; if (x.is_day() !== +day()) x.set_day(+day()); if (p && !seen) shown = Math.min(shown, p.at); seen = !!p; if (!p?.failed) t += dt;
    const want = p ? p.at : still.matches ? 1 : Math.min(1, shown + dt / 3); if (still.matches || p?.failed) shown = want; else if (p) shown += (want - shown) * Math.min(1, dt * 6); else shown = want; if (Math.abs(want - shown) < .001) shown = want;
    paint(c, x, x.logo(Math.round(shown * 1000), p?.failed ? 1 : 0, t)); };
  c.redraw = () => { if (p0()) step(0); }; const p0 = () => still.matches; if (still.matches) shown = 1; step(0); addEventListener("themechange", () => step(0));
  const tick = (n) => { requestAnimationFrame(tick); const dt = Math.min((n - was) / 1000, .1); if (dt < .032 || document.hidden || still.matches) return; was = n; step(dt); }; requestAnimationFrame(tick);
}
for (const c of document.querySelectorAll("canvas[data-do]")) (c.dataset.do === "install" ? way : live)(c);
