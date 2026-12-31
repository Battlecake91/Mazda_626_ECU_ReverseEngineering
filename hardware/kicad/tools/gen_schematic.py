#!/usr/bin/env python3
"""
Generate the KL05 ECU KiCad 9 schematic (hierarchical, label based) from netlist_data.py.

Usage:  python3 gen_schematic.py <output_dir>
Writes: KL05_ECU.kicad_pro, KL05_ECU.kicad_sch (root) + one sub-sheet per SHEETS entry,
        KL05_ECU_netlist.csv
Nets are drawn as global labels on every pin; label colour encodes the source of the connection
(black = measured, blue = datasheet standard pin, green = derived from firmware, red = uncertain).
"""
import csv
import textwrap
import os
import sys
import uuid

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import netlist_data as ND  # noqa: E402

PROJECT = "KL05_ECU"
NS = uuid.UUID("6b1f3c2e-5a4d-4e8b-9c0d-1f2e3a4b5c6d")
G = 2.54
FONT = 1.27
COLORS = {"M": (0, 0, 0), "D": (0, 0, 194), "F": (0, 132, 0), "U": (200, 0, 0)}
SRC_TEXT = {"M": "measured / documented", "D": "datasheet standard pin", "F": "derived from firmware", "U": "uncertain - verify"}


def uid(*parts):
    return str(uuid.uuid5(NS, "/".join(str(p) for p in parts)))


def q(s):
    return '"' + str(s).replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'


def snap(v, g=G):
    return round(round(v / g) * g, 4)


def text_len(s, size=FONT):
    return len(s) * size * 0.9 + 3.0


def effects(size=FONT, justify=None, hide=False, color=None, bold=False):
    f = f"(font (size {size} {size})"
    if bold:
        f += " (bold yes)"
    if color:
        f += f" (color {color[0]} {color[1]} {color[2]} 1)"
    f += ")"
    e = f"(effects {f}"
    if justify:
        e += f" (justify {justify})"
    if hide:
        e += " (hide yes)"
    return e + ")"


# ----------------------------------------------------------------- symbol geometry
class Sym:
    """Library symbol geometry for one part (unique symbol per part ref)."""

    def __init__(self, part):
        self.part = part
        self.name = f"{part.ref}_{part.value}".replace(" ", "_").replace("/", "_")
        self.pin_pos = {}   # pin number -> (x, y, angle)  lib coords (y up), connection point
        if part.kind in ("R", "C", "F", "X"):
            self.w, self.h = 2.54, 5.08
            self.pin_pos["1"] = (0, 3.81, 270)
            self.pin_pos["2"] = (0, -3.81, 90)
            self.pinlen = 1.27
            return
        left = [p for p in part.pins if p[2] == "L"]
        right = [p for p in part.pins if p[2] == "R"]
        n = max(len(left), len(right), 1)
        maxl = max([len(p[1]) for p in left] + [0])
        maxr = max([len(p[1]) for p in right] + [0])
        w = part.body_w or snap(max(15.24, (maxl + maxr) * FONT * 0.85 + 7.62), G * 2)
        self.w = w
        self.h = (n + 1) * G
        self.pinlen = G
        top = snap((n - 1) * G / 2)
        for i, (num, name, side) in enumerate(left):
            self.pin_pos[num] = (-w / 2 - G, top - i * G, 0)
        for i, (num, name, side) in enumerate(right):
            self.pin_pos[num] = (w / 2 + G, top - i * G, 180)

    def lib_sexpr(self, prefix="KL05:"):
        p = self.part
        two = p.kind in ("R", "C", "F", "X")
        pn = ('(pin_numbers (hide yes)) (pin_names (offset 0) (hide yes))' if two else
              '(pin_names (offset 1.016) (hide yes))' if p.kind == "conn" else '(pin_names (offset 1.016))')
        out = [f'(symbol {q(prefix + self.name)} {pn} (exclude_from_sim no) (in_bom yes) (on_board yes)']
        out.append(f'(property "Reference" {q(p.ref.rstrip("0123456789") or "U")} (at 0 0 0) {effects()})')
        out.append(f'(property "Value" {q(p.value)} (at 0 0 0) {effects()})')
        out.append(f'(property "Footprint" "" (at 0 0 0) {effects(hide=True)})')
        out.append(f'(property "Datasheet" "" (at 0 0 0) {effects(hide=True)})')
        out.append(f'(property "Description" {q(p.desc)} (at 0 0 0) {effects(hide=True)})')
        out.append(f'(symbol {q(self.name + "_0_1")}')
        if p.kind in ("R", "F"):
            out.append('(rectangle (start -1.016 2.54) (end 1.016 -2.54) (stroke (width 0.254) (type default)) (fill (type none)))')
        elif p.kind == "C":
            out.append('(polyline (pts (xy -2.032 0.762) (xy 2.032 0.762)) (stroke (width 0.508) (type default)) (fill (type none)))')
            out.append('(polyline (pts (xy -2.032 -0.762) (xy 2.032 -0.762)) (stroke (width 0.508) (type default)) (fill (type none)))')
            out.append('(polyline (pts (xy 0 2.54) (xy 0 0.762)) (stroke (width 0) (type default)) (fill (type none)))')
            out.append('(polyline (pts (xy 0 -2.54) (xy 0 -0.762)) (stroke (width 0) (type default)) (fill (type none)))')
        elif p.kind == "X":
            out.append('(rectangle (start -1.016 1.27) (end 1.016 -1.27) (stroke (width 0.254) (type default)) (fill (type none)))')
            out.append('(polyline (pts (xy -2.032 1.905) (xy 2.032 1.905)) (stroke (width 0.254) (type default)) (fill (type none)))')
            out.append('(polyline (pts (xy -2.032 -1.905) (xy 2.032 -1.905)) (stroke (width 0.254) (type default)) (fill (type none)))')
            out.append('(polyline (pts (xy 0 2.54) (xy 0 1.905)) (stroke (width 0) (type default)) (fill (type none)))')
            out.append('(polyline (pts (xy 0 -2.54) (xy 0 -1.905)) (stroke (width 0) (type default)) (fill (type none)))')
        else:
            out.append(f'(rectangle (start {-self.w/2} {self.h/2}) (end {self.w/2} {-self.h/2}) '
                       f'(stroke (width 0.254) (type default)) (fill (type background)))')
        out.append(')')
        out.append(f'(symbol {q(self.name + "_1_1")}')
        for num, name, side in p.pins:
            x, y, a = self.pin_pos[num]
            hide_name = p.kind in ("R", "C", "F", "X")
            ptype = "passive"
            out.append(f'(pin {ptype} line (at {x} {y} {a}) (length {self.pinlen}) '
                       f'(name {q(name)} {effects(hide=hide_name)}) (number {q(num)} {effects(hide=hide_name)}))')
        out.append(')')
        out.append('(embedded_fonts no))')
        return "\n".join(out)

    def extents(self):
        """Bounding box (dx_left, dx_right, dy_up, dy_down) in schematic mm incl. labels."""
        p = self.part
        if p.kind in ("R", "C", "F", "X"):
            l1 = text_len(p.conns.get("1", ("", ""))[0]) if "1" in p.conns else 0
            l2 = text_len(p.conns.get("2", ("", ""))[0]) if "2" in p.conns else 0
            return (5.0, 5.0, 3.81 + l1, 3.81 + l2)
        lw = max([text_len(p.conns[n][0]) for n, nm, s in p.pins if s == "L" and n in p.conns] + [0])
        rw = max([text_len(p.conns[n][0]) for n, nm, s in p.pins if s == "R" and n in p.conns] + [0])
        return (self.w / 2 + G + lw, self.w / 2 + G + rw, self.h / 2 + 4 * G, self.h / 2 + 3 * G)


# ----------------------------------------------------------------- sheet writer
class Sheet:
    def __init__(self, name, title, page, sheet_uuid, root_uuid):
        self.name, self.title, self.page = name, title, page
        self.uuid = uid("sheetfile", name)
        self.sheet_uuid, self.root_uuid = sheet_uuid, root_uuid
        self.items, self.syms = [], {}
        self.paper = "A1"

    def path(self):
        return f"/{self.root_uuid}/{self.sheet_uuid}"

    def add_part(self, part, x, y):
        s = Sym(part)
        self.syms[s.name] = s
        u = uid("sym", part.ref)
        bx, by = s.w / 2, s.h / 2
        if part.kind in ("R", "C", "F", "X"):
            ref_at, val_at, rj, vj = (x + 2.54, y - 1.27), (x + 2.54, y + 1.27), "left", "left"
        else:
            ref_at, val_at, rj, vj = (x - bx, y - by - 1.27), (x - bx, y + by + 1.27), "left", "left"
        lines = [f'(symbol (lib_id {q("KL05:" + s.name)}) (at {x} {y} 0) (unit 1) (exclude_from_sim no) (in_bom yes) '
                 f'(on_board yes) (dnp {"yes" if part.value == "n.b." else "no"}) (uuid {q(u)})',
                 f'(property "Reference" {q(part.ref)} (at {ref_at[0]} {ref_at[1]} 0) {effects(justify=rj, bold=True)})',
                 f'(property "Value" {q(part.value)} (at {val_at[0]} {val_at[1]} 0) {effects(justify=vj)})',
                 f'(property "Footprint" "" (at {x} {y} 0) {effects(hide=True)})',
                 f'(property "Datasheet" "" (at {x} {y} 0) {effects(hide=True)})',
                 f'(property "Description" {q(part.desc)} (at {x} {y} 0) {effects(hide=True)})']
        for num, name, side in part.pins:
            lines.append(f'(pin {q(num)} (uuid {q(uid("pin", part.ref, num))}))')
        lines.append(f'(instances (project {q(PROJECT)} (path {q(self.path())} (reference {q(part.ref)}) (unit 1))))')
        lines.append(')')
        self.items.append("\n".join(lines))
        # labels / no-connects at the pin ends
        for num, name, side in part.pins:
            if num not in part.conns:
                continue
            net, src = part.conns[num]
            px, py, ang = s.pin_pos[num]
            sx, sy = round(x + px, 4), round(y - py, 4)
            if net == "NC":
                self.items.append(f'(no_connect (at {sx} {sy}) (uuid {q(uid("nc", part.ref, num))}))')
                continue
            # label direction: away from the body
            la = {0: 180, 180: 0, 270: 90, 90: 270}[ang]
            just = {180: "right", 0: "left", 90: "left", 270: "right"}[la]
            shape = "passive"
            if net in ("+5V", "+12V", "GND"):
                shape = "input"
            col = COLORS.get(src)
            self.items.append(
                f'(global_label {q(net)} (shape {shape}) (at {sx} {sy} {la}) (fields_autoplaced yes) '
                f'{effects(justify=just, color=col)} (uuid {q(uid("gl", part.ref, num))}) '
                f'(property "Intersheetrefs" "${{INTERSHEET_REFS}}" (at {sx} {sy} 0) {effects(justify=just, hide=True)}))')

    def add_text(self, x, y, text, size=1.6, bold=False):
        self.items.append(f'(text {q(text)} (exclude_from_sim no) (at {x} {y} 0) '
                          f'{effects(size=size, justify="left top", bold=bold)} (uuid {q(uid("txt", self.name, x, y, text[:20]))}))')

    def write(self, path, date):
        out = [f'(kicad_sch (version 20250114) (generator "eeschema") (generator_version "9.0") (uuid {q(self.uuid)})',
               f'(paper {q(self.paper)})',
               f'(title_block (title {q("KL05 ECU - " + self.title)}) (date {q(date)}) (rev "stage 1") '
               f'(company "Mazda 626 KL V6 Denso ECU RE") '
               f'(comment 1 "Generated: hardware/kicad/tools/gen_schematic.py") '
               f'(comment 2 "Labels: black=measured blue=datasheet green=firmware red=uncertain"))',
               '(lib_symbols']
        out += [s.lib_sexpr() for s in self.syms.values()]
        out.append(')')
        out += self.items
        out.append('(embedded_fonts no))')
        with open(path, "w") as f:
            f.write("\n".join(out) + "\n")


def layout_sheet(sh, parts):
    """Simple flow layout: ICs/connectors first (row-wise), then two-pin parts in a grid."""
    widths = {"A3": (420, 297), "A2": (594, 420), "A1": (841, 594), "A0": (1189, 841)}
    margin_x, margin_y = 25.4, 30.48
    big = [p for p in parts if p.kind not in ("R", "C", "F", "X")]
    small = [p for p in parts if p.kind in ("R", "C", "F", "X")]
    for paper in ("A3", "A2", "A1", "A0"):
        W, H = widths[paper]
        placements = []
        x, y, row_h = margin_x, margin_y, 0
        ok = True
        for p in big:
            l, r, u, d = Sym(p).extents()
            if x + l + r > W - margin_x and x > margin_x:
                x, y, row_h = margin_x, y + row_h + 7.62, 0
            placements.append((p, snap(x + l), snap(y + u)))
            x += l + r + 10.16
            row_h = max(row_h, u + d)
        y += row_h + 12.7
        x, row_h = margin_x, 0
        for p in small:
            l, r, u, d = Sym(p).extents()
            wcol = 12.7
            if x + wcol > W - margin_x:
                x, y, row_h = margin_x, y + row_h + 5.08, 0
            placements.append((p, snap(x + l), snap(y + u)))
            x += wcol
            row_h = max(row_h, u + d)
        y += row_h
        nchars = sum(len(p.desc) + 30 for p in parts if p.desc and (p.kind not in ("R", "C", "F", "X") or "VERIFY" in p.desc
                                                                   or p.value == "n.b."))
        nchars += sum(len(n) + 10 for n in ND.SHEET_NOTES.get(sh.name, []))
        notes_h = 3.5 * (3 + nchars / (150 if paper == "A3" else 230))
        long_note = 0
        if (y + notes_h < H - 45 and long_note < W - 2 * margin_x) or paper == "A0":
            sh.paper = paper
            break
    for p, px, py in placements:
        sh.add_part(p, px, py)
    return y


def main(outdir):
    import datetime
    date = datetime.date.today().isoformat()
    os.makedirs(outdir, exist_ok=True)
    root_uuid = uid("root")
    sheets = []
    for i, (name, title) in enumerate(ND.SHEETS):
        sheets.append(Sheet(name, title, i + 2, uid("sheetsym", name), root_uuid))
    # parts per sheet
    for sh in sheets:
        parts = [p for p in ND.PARTS.values() if p.sheet == sh.name]
        y = layout_sheet(sh, parts)
        # part descriptions as a note block
        W = 841 if sh.paper == "A1" else 1189
        notes = [f"{p.ref} ({p.value}): {p.desc}" for p in parts if p.desc and p.kind not in ("R", "C", "F", "X")]
        notes += [f"{p.ref}: {p.desc}" for p in parts if p.desc and p.kind in ("R", "C", "F", "X") and ("VERIFY" in p.desc or "n.b." == p.value)]
        notes += ND.SHEET_NOTES.get(sh.name, [])
        if notes:
            width = 150 if sh.paper == "A3" else 230
            wrapped = []
            for n in notes:
                wrapped += textwrap.wrap(n, width=width, subsequent_indent="    ") or [""]
            sh.add_text(25.4, y + 7.62, "Notes:\n" + "\n".join(wrapped), size=1.4)
        sh.write(os.path.join(outdir, f"{sh.name}.kicad_sch"), date)

    # root sheet: sheet symbols + legend
    items = []
    x0, y0 = 25.4, 35.56
    for i, sh in enumerate(sheets):
        col, row = i % 3, i // 3
        x, y = x0 + col * 127.0, y0 + row * 45.72
        items.append(
            f'(sheet (at {x} {y}) (size 101.6 25.4) (exclude_from_sim no) (in_bom yes) (on_board yes) (dnp no) (fields_autoplaced yes) '
            f'(stroke (width 0.1524) (type solid)) (fill (color 0 0 0 0.0000)) (uuid {q(sh.sheet_uuid)}) '
            f'(property "Sheetname" {q(sh.title[:60])} (at {x} {y - 0.7} 0) {effects(justify="left bottom")}) '
            f'(property "Sheetfile" {q(sh.name + ".kicad_sch")} (at {x} {y + 26.0} 0) {effects(justify="left top")}) '
            f'(instances (project {q(PROJECT)} (path {q("/" + root_uuid)} (page {q(str(sh.page))})))))')
    legend = ("KL05 / Mazda 626 KL V6 Denso ECU - schematic, stage 1\n\n"
              "Built from the measured connections in docs/*.md (BOM.md, ic*.md, se*.md) and the firmware analysis in docs/firmware/.\n"
              "Nets are drawn as global labels on the pins. Label colour = source of the connection:\n"
              "  black = measured / documented continuity\n"
              "  blue  = standard datasheet pin (power pins, bus pins not explicitly measured)\n"
              "  green = name or wiring derived from the firmware (function known, copper path not traced)\n"
              "  red   = uncertain or conflicting documentation - verify on the board\n"
              "Pins without a label are not traced yet. Net names HDR_xn are pins of the board-to-board headers A/B and C/D.\n\n"
              "Known documentation conflicts:\n"
              "  - IC7 pin 18: BOM IC7 table says GND, data bus table + HD6840 datasheet say D7 (drawn as D7).\n"
              "  - IC4 pins 22/24 (CS0/CS1, active high) documented with pull-downs R26/R27 - would disable the PIA; must be pull-ups.\n"
              "  - IC4 pin 29 (D4) documented with pull-down R25.\n"
              "  - IC1 pins 49-56 listed as 'IO0-IO7 / D0-D7 context' in ic1_pin_mapping.md - not drawn (data bus is pins 28-35).\n"
              "  - IC1:6 -> IC701:7: the descending-pin hypothesis would make this PA3, but PA3/OC5 drives the idle air valve (firmware).\n\n"
              "Untraced main-board parts (not drawn): R1-R6, R11-R17, R19-R24, R29, R43, R44-R47, R64-R71, R73, R75, R82-R84, R95-R98,\n"
              "R101, R155, R601-R613 (except R606), R891, RA1, C3-C36, C080, C131-C137, C95, D95, D131-D137 (SOT-23 'C3').")
    items.append(f'(text {q(legend)} (exclude_from_sim no) (at 25.4 180.34 0) {effects(size=1.6, justify="left top")} '
                 f'(uuid {q(uid("legend"))}))')
    root = [f'(kicad_sch (version 20250114) (generator "eeschema") (generator_version "9.0") (uuid {q(root_uuid)})',
            '(paper "A3")',
            f'(title_block (title "KL05 ECU schematic - overview") (date {q(date)}) (rev "stage 1") '
            f'(company "Mazda 626 KL V6 Denso ECU - reverse engineering") (comment 1 "See sub-sheets"))',
            '(lib_symbols)'] + items + ['(sheet_instances (path "/" (page "1")))', '(embedded_fonts no))']
    with open(os.path.join(outdir, f"{PROJECT}.kicad_sch"), "w") as f:
        f.write("\n".join(root) + "\n")
    with open(os.path.join(outdir, f"{PROJECT}.kicad_pro"), "w") as f:
        f.write('{\n  "meta": {"filename": "%s.kicad_pro", "version": 1},\n  "sheets": [%s]\n}\n'
                % (PROJECT, ", ".join(['["%s", ""]' % root_uuid] + ['["%s", "%s"]' % (s.sheet_uuid, s.title) for s in sheets])))
    # symbol library + library table (symbols are also embedded in the sheets)
    with open(os.path.join(outdir, "KL05.kicad_sym"), "w") as f:
        f.write('(kicad_symbol_lib (version 20241209) (generator "kicad_symbol_editor") (generator_version "9.0")\n')
        for p in sorted(ND.PARTS.values(), key=lambda p: p.ref):
            f.write(Sym(p).lib_sexpr(prefix="") + "\n")
        f.write(")\n")
    with open(os.path.join(outdir, "sym-lib-table"), "w") as f:
        f.write('(sym_lib_table\n  (version 7)\n  (lib (name "KL05")(type "KiCad")(uri "${KIPRJMOD}/KL05.kicad_sym")'
                '(options "")(descr "KL05 ECU reverse-engineering symbols"))\n)\n')
    # netlist CSV
    with open(os.path.join(outdir, f"{PROJECT}_netlist.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["net", "ref", "pin", "pin_name", "part_value", "sheet", "source", "source_text"])
        rows = []
        for p in ND.PARTS.values():
            names = {n: nm for n, nm, s in p.pins}
            for pin, (net, src) in p.conns.items():
                rows.append([net, p.ref, pin, names.get(pin, ""), p.value, p.sheet, src, SRC_TEXT[src]])
        for r in sorted(rows, key=lambda r: (r[0], r[1], r[2])):
            w.writerow(r)
    print("wrote", outdir, "sheets:", [(s.name, s.paper) for s in sheets])


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else ".")
