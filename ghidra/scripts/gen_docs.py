#!/usr/bin/env python3
"""Generate docs/firmware/10_ram_map.md and 11_function_index.md.

Usage: python3 gen_docs.py <all_symbols.tsv> <functions.txt from Export.java> <docs/firmware dir>
"""
import re
import sys

sym_path, func_path, outdir = sys.argv[1:4]
syms = {}
for line in open(sym_path):
    p = line.rstrip("\n").split("\t") + [""] * 4
    syms.setdefault(int(p[0], 16), (p[1], p[2], p[3]))


def split_conf(c):
    m = re.search(r"\s*\[(confirmed|strong|working|unknown|open)[^\]]*\]\s*$", c)
    return (c[:m.start()].strip(), m.group(1)) if m else (c.strip(), "")


def esc(s):
    return s.replace("|", "\\|")


out = ["# 10 - RAM and I/O Register Map", "",
       "> Generated from the annotated Ghidra project (`ghidra/symbols/all_symbols.tsv`) by `ghidra/scripts/gen_docs.py`.",
       "> In chapter texts `57.7` = byte 0x57 bit 7; some generated comments write bits as hex masks (`57.80` = mask 0x80).", ""]
for title, lo, hi in [("Keep-alive RAM (not cleared at reset)", 0, 0x1F), ("Internal RAM", 0x20, 0x3FF),
                      ("MCU registers", 0x1000, 0x107F), ("IC7 PTM / IC4 PIA / IC3 input", 0x2000, 0x2BFF),
                      ("External SRAM (IC10)", 0x2C00, 0x2FFF)]:
    out += ["## " + title, "", "| Addr | Name | Meaning | Conf. |", "|---|---|---|---|"]
    for a, (k, n, c) in sorted(syms.items()):
        if lo <= a <= hi and k == "label":
            d, cf = split_conf(c)
            out.append("| `%04X` | `%s` | %s | %s |" % (a, n, esc(d), cf))
    out.append("")
open(outdir + "/10_ram_map.md", "w").write("\n".join(out))

f = ["# 11 - Function Index", "",
     "> Generated from the annotated Ghidra project by `ghidra/scripts/gen_docs.py`. Size in bytes. Descriptions are the plate comments (confidence in brackets).",
     "", "| Entry | Name | Size | Called by | Description |", "|---|---|---:|---|---|"]
for line in open(func_path):
    e, n, sz, cr, ce = line.rstrip("\n").split("\t")
    a = int(e, 16)
    callers = [c for c in cr.split("=", 1)[1].split(",") if c]
    cs = ", ".join(callers[:6]) + (" ..." if len(callers) > 6 else "")
    f.append("| `%04X` | `%s` | %s | %s | %s |" % (a, n, sz.split("=")[1], esc(cs), esc(syms.get(a, ("", "", ""))[2])))
open(outdir + "/11_function_index.md", "w").write("\n".join(f) + "\n")
print("ok")
