#!/usr/bin/env python3
"""The site's pages, docs/{index,install/index,manual/index}.html, from web/pages/: the head, the top and the foot are the same on each. python3 tools/pages.py (make does it)"""
from pathlib import Path
R = Path(__file__).resolve().parent.parent; W = R / "web/pages"; SITE = "https://rastapopolix.github.io/unari/"
FOOT = """<footer><div class="by"><img src="@img/mark.png" width="184" height="184" alt="The maker's mark: a herdboy plays his flute on an ox. Still strings cross the picture, and sound where they pass through the ox"><div><p class="px">BY <a href="https://rastapopolix.github.io/about.html">THEO DAINIS</a></p><p>Coded by Claude; designed with love and an obsessive attention to detail. GPL-3.0. On <a href="https://github.com/Rastapopolix/tessera">Tessera</a>'s FM-1 platform, which comes from Melodee by keremimo and Felucca by Leo Kuroshita, Hügelton Instruments. The echo, reverb and tape are <a href="https://rastapopolix.github.io/reel/">Reel</a>'s. No connection with M-VAVE.</p></div></div></footer>"""
def page(name, out, title, desc, up):
    here = lambda n: ' aria-current="page"' if n == name else ''
    nav = "".join(f'<a href="{up}{h}"{here(n)}>{t}</a>' for n, h, t in (("try", "try/", "PLAY"), ("manual", "manual/", "MANUAL"), ("install", "install/", "INSTALL")))
    s = f"""<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>{title}</title>
<meta name="description" content="{desc}">
<link rel="icon" href="{up}img/logo.svg" type="image/svg+xml">
<link rel="icon" href="{up}img/icon.png" type="image/png" sizes="32x32">
<link rel="apple-touch-icon" href="{up}img/icon-180.png">
<meta property="og:title" content="{title}">
<meta property="og:description" content="{desc}">
<meta property="og:image" content="{SITE}img/og.png">
<meta name="twitter:card" content="summary_large_image">
<script src="{up}theme.js"></script>
<link rel="stylesheet" href="{up}style.css">
</head>
<body>
<div class="wrap">
<header class="top"><a class="brand" href="{up or './'}"><img src="{up or './'}img/brand.svg" width="32" height="32" alt="">UNARI</a><nav aria-label="Pages">{nav}<a href="https://github.com/Rastapopolix/unari">SOURCE</a><button type="button" id="theme">DAY</button></nav></header>
<main>
{(W / (name + '.html')).read_text().replace('@@', up)}</main>
{FOOT.replace('@', up, 1)}
</div>
<script type="module" src="{up}unari.js"></script>
</body>
</html>
"""
    p = R / "docs" / out; p.parent.mkdir(exist_ok=True); p.write_text(s)
page("index", "index.html", "Unari, for the FM-1", "A drone you play by tuning it, for the M-VAVE FM-1: Indian, ambient, industrial, Tibetan and Japanese.", "")
page("manual", "manual/index.html", "Unari's manual", "Every page, knob, key, sound and scale of Unari, for the M-VAVE FM-1.", "../")
page("install", "install/index.html", "Install Unari on the FM-1", "Unari on the M-VAVE FM-1, from the browser over USB.", "../")
