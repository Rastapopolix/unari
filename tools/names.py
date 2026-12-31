#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""app/un_names.h and un_names_end.h: in the FM-1's one unit every file-scope name of src/ gets an un_ in front, and its macros are its own, so that
none meets the platform's. Run it after adding a function, a variable or a macro (--check: are they current?). Needs clang. After Strofa's."""
import json, pathlib, re, subprocess, sys
R = pathlib.Path(__file__).resolve().parents[1]
def names_in(args, text=None):
    tree = json.loads(subprocess.run(["clang", "--target=wasm32", "-w", "-fsyntax-only", "-ffreestanding", "-fno-builtin", "-Xclang", "-ast-dump=json", *args], check=True, capture_output=True, text=True, input=text).stdout)
    n = set()
    for d in tree["inner"]:
        if d.get("isImplicit"): continue
        if d["kind"] in ("FunctionDecl", "VarDecl", "TypedefDecl") and "name" in d: n.add(d["name"])
        if d["kind"] == "EnumDecl": n |= {e["name"] for e in d.get("inner", []) if e["kind"] == "EnumConstantDecl"}
    return n
names = names_in([str(R / "src/unari.c")]) - names_in(["-xc", "-"], "#include <stdint.h>\n") - {"memcpy", "memset", "kp_read", "kp_write"}
HOOKS = {"EXPORT", "SW_DEVICE", "SW_HOT", "SW_POOL", "UN_DEVICE", "UN_BUILD", "UN_MIXN", "UN_SUBMIT", "UN_JOIN", "UN_SEND", "UN_PUBLISH"}      # the app sets these
macros = {m for f in (R / "src").glob("*.[ch]") for m in re.findall(r"^\s*#define (\w+)", f.read_text(), re.M)} - HOOKS
both = sorted(names | macros); top = "/* SPDX-License-Identifier: GPL-3.0-only */\n/* Made by tools/names.py: Unari's own names, so that none meets the platform's in the one unit */\n"
a = top + "".join(f'#pragma push_macro("{n}")\n#undef {n}\n' + (f"#define {n} un_{n}\n" if n in names else "") for n in both)
b = top + "".join(f'#undef {n}\n#pragma pop_macro("{n}")\n' for n in both)
bad = 0
for f, t in (("un_names.h", a), ("un_names_end.h", b)):
    p = R / "app" / f
    if "--check" in sys.argv: bad |= not p.exists() or p.read_text() != t
    else: p.write_text(t)
sys.exit("tools/names.py: app/un_names.h is out of date" if bad else 0)
