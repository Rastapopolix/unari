#!/usr/bin/env python3
"""ABOUT's QR code (src/about_qr.h): the manual's address, after Reel's. Run it again if that changes (pip install segno)."""
from pathlib import Path
import segno
URL = "https://rastapopolix.github.io/unari/manual/"
rows = [[int(c) for c in r] for r in segno.make(URL, error="l", micro=False, boost_error=False).matrix]; n = len(rows)
v = [f"0x{int(''.join(map(str, r)), 2):08X}u" for r in rows]
(Path(__file__).resolve().parent.parent / "src/about_qr.h").write_text(f"/* made by tools/about_qr.py: a QR code of {URL} */\nenum {{ ABOUT_QR_N = {n} }};\nstatic const u32 ABOUT_QR[ABOUT_QR_N] = {{      /* a row each, its left module the highest bit */\n" + ",\n".join("    " + ", ".join(v[i:i + 6]) for i in range(0, n, 6)) + "};\n"); print(URL, n)
