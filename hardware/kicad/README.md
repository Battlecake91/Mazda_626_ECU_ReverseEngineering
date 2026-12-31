# KL05 ECU Schematic (KiCad 9) - Stage 1

Schematic of the main board and the known parts of the secondary board. It is generated from the measured connections
in `docs/*.md` (mainly `BOM.md`) and the firmware analysis in `docs/firmware/`.

| File | Content |
|---|---|
| `KL05_ECU_schematic.pdf` | Rendered schematic, 8 pages (overview + 7 sheets) |
| `KL05_ECU.kicad_pro` / `KL05_ECU.kicad_sch` | KiCad 9 project, root sheet |
| `mcu_memory`, `glue_logic`, `peripherals`, `inputs_analog`, `output_drivers`, `board_connectors`, `secondary_board` `.kicad_sch` | Sub-sheets |
| `KL05.kicad_sym` + `sym-lib-table` | Project symbol library (symbols are also embedded in the sheets) |
| `KL05_ECU_netlist.csv` | Every connection: net, part, pin, sheet, **source** |
| `tools/netlist_data.py` | Source data: parts, pins, connections with source tag |
| `tools/gen_schematic.py` | Generator: `python3 tools/gen_schematic.py hardware/kicad` |

## How to read it

- Nets are drawn as **global labels** on the pins, without wires. Labels with the same name are connected, also across sheets.
- **Label colour = source of the connection**

  | Colour | Source | Count |
  |---|---|---|
  | black | measured / documented continuity | 410 |
  | blue | standard datasheet pin (power pins, bus pins not explicitly measured) | 22 |
  | green | name or wiring derived from the firmware (function known, copper path not traced) | 17 |
  | red | uncertain or conflicting documentation - verify on the board | 47 |

- Pins without a label are not traced yet. `HDR_xn` nets are pins of the board-to-board headers (silkscreen A1-A20/B1-B20, C1-C20/D1-D20).
- Firmware functions are written into the net names where the path is measured, for example `PIA_PB2_VRIS1` or `PIA_PB4_PRC`.
- IC1 functions whose pins are not yet known (PA0-PA7, PD1, the custom ports) are listed as a note on the MCU sheet.

## Verification

- `kicad-cli sch export netlist` gives exactly the 496 connections of `KL05_ECU_netlist.csv` (0 mismatches).
- The remaining ERC messages are all expected:
  - 114 untraced pins;
  - 18 labels with only one connection, which are firmware-derived names whose other end has not been traced yet.

## Documentation conflicts found while building the schematic

- **IC7 pin 18:** the IC7 table in `BOM.md` says GND; the data bus table and the HD6840 datasheet say D7. It is drawn as D7.
- **IC4 pins 22 and 24 (CS0, CS1):** both are active high, but they are documented with pull-downs R26/R27. With pull-downs the PIA would never be selected, so they must be pull-ups. Marked red.
- **IC4 pin 29 (D4):** documented with pull-down R25. Marked red.
- **IC1 pins 49-56:** listed as "IO0-IO7 / D0-D7 context". Not drawn; the data bus is on pins 28-35.
- **IC1:6 -> IC701:7:** the descending-pin hypothesis would make this pin PA3, but PA3/OC5 drives the idle air valve.
- **Silkscreen IC001 (SE134)** is drawn as `IC_001`, because KiCad reads `IC001` as a duplicate of `IC1`.

## Next stage

Stage 2 adds connections traced from the PCB scans (`Pictures/Top..png`, `Pictures/Bottom.png`) with their own source
tag, followed by a list of connections to check with a multimeter. Extend `tools/netlist_data.py` and re-run the
generator; do not hand-edit the generated `.kicad_sch` if you want to keep regenerating.
