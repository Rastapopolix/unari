#!/usr/bin/env python3
"""docs/img: the icons, the page's mark and the picture a link shows, from web/img/logo.svg and web/mark*.png. python3 tools/site_art.py (needs playwright and Pillow; `make` first)"""
import base64, re, shutil, subprocess, tempfile
from pathlib import Path
from PIL import Image
from playwright.sync_api import sync_playwright
R = Path(__file__).resolve().parent.parent; I = R / "docs/img"; L = (R / "web/img/logo.svg").read_text(); NIGHT, DAY = "#FFE296", "#643C08"
svg = lambda ink, bg: re.sub(r'(<path fill=")[^"]*(" d="M0 0h32v32H0z"/>)', rf'\g<1>{bg}\2', L).replace(f'fill="{NIGHT}"', f'fill="{ink}"')
assert svg(DAY, "#fff") != L
for n, a, b in (("logo", NIGHT, "#000"), ("brand", NIGHT, "#111"), ("brand-day", DAY, "#ece4d0")): (I / f"{n}.svg").write_text(svg(a, b))
for n in ("mark", "mark-day"): Image.open(R / f"web/{n}.png").convert("RGB").resize((360, 360), 0).save(I / f"{n}.png", optimize=True)
JS = 'import fs from "fs";const x=new WebAssembly.Instance(new WebAssembly.Module(fs.readFileSync(process.argv[2]))).exports;x.init();x.boot_at(9999);x.show(21);for(let i=0;i<500;i++){x.quiet(46);x.panel(1/30)}const p=x.panel(0),c=x.colours(),m=new Uint8Array(x.memory.buffer),o=Buffer.alloc(43200);for(let i=0;i<14400;i++)for(let j=0;j<3;j++)o[i*3+j]=m[c+(m[p+i]&15)*3+j];fs.writeFileSync(process.argv[3],o)'
with tempfile.TemporaryDirectory() as t, sync_playwright() as p:
    Path(t, "a.mjs").write_text(JS); subprocess.run(["node", f"{t}/a.mjs", str(R / "build/unari.wasm"), f"{t}/o"], check=True); Image.frombytes("RGB", (120, 120), Path(t, "o").read_bytes()).resize((480, 480), 0).save(f"{t}/s.png")
    b = p.chromium.launch(); u = lambda f, k: f"data:{k};base64," + base64.b64encode(Path(f).read_bytes()).decode()
    def shot(html, w, h, out): g = b.new_page(viewport={"width": w, "height": h}); g.set_content(f'<style>@font-face{{font-family:T;src:url({u(R / "docs/tessera-mono.woff", "font/woff")})}}body{{margin:0;background:#000;color:{NIGHT};font-family:T}}svg,img{{display:block;image-rendering:pixelated}}</style>' + html); g.wait_for_timeout(300); g.screenshot(path=str(I / out)); g.close()
    big = lambda n: svg(NIGHT, "#000").replace("<svg ", f'<svg width="{n}" height="{n}" ')
    shot(big(32), 32, 32, "icon.png"); shot(f'<div style="padding:10px">{big(160)}</div>', 180, 180, "icon-180.png")
    shot(f'<div style="display:flex;align-items:center;gap:70px;padding:75px 80px">{"<img width=480 height=480 src=" + u(f"{t}/s.png", "image/png") + ">"}<div>{big(160)}<div style="font-size:112px;line-height:1;margin:36px 0 20px">UNARI</div><div style="font-size:32px;line-height:1.3">A DRONE YOU PLAY<br>BY TUNING IT</div></div></div>', 1200, 630, "og.png")
