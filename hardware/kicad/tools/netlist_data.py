"""
KL05 / Mazda 626 KL V6 Denso ECU - schematic source data (stage 1).

Every connection carries a source tag:
  M  = measured / documented continuity (docs/*.md, BOM.md)
  D  = standard part pinout from the datasheet (power pins, unlisted bus pins)
  F  = function name or wiring derived from the firmware analysis (docs/firmware/)
  U  = uncertain / conflicting documentation - verify on the board
Untraced pins are simply left unconnected.

Parts: dict ref -> Part. Each Part has pins [(number, name, side)], side = 'L' or 'R',
and conns {pin_number: (net, source)}.
"""

PARTS = {}
SHEET_NOTES = {
    "mcu_memory": [
        "IC1 functions known from the firmware whose IC1 pin numbers are NOT traced yet (see docs/firmware/01_memory_map_and_io.md):",
        "PA0 = TIC3 vehicle speed in | PA1 = TIC2 cam (G) in | PA2 = TIC1 crank (Ne) in | PA3 = OC5 idle air valve (3Q) | "
        "PA4/PA5/PA6 = OC4/OC3/OC2 injectors A/C/E (-> IC700) | PA7 = OC1 IGT ignition output",
        "PD1 = MIL lamp | PD5 = latch strobe of SPI knock-threshold device | PD3/PD4 = SPI MOSI/SCK | "
        "AN0 airflow meter | AN1 TPS | AN2 digital level | AN3 EGR position | AN4 unused | AN5/AN6 O2 sensors | AN7 = IC13 mux output",
        "$1002: b1 rpm<500 (fuel pump relay candidate, 3T), b4/b5/b6 fan relays, b7 crank signal select NE1/NE2 | "
        "$1031: b3 TEN input, b1 ignition/knock window | $1033: b0 EGR vent (PWM1), b1 EGR vacuum (PWM2), "
        "b2 purge, b3 diagnosis monitor (PWM3+4), b5-b7 IC13 select A/B/C",
        "These signals reach the drivers via IC1 pins 3/4/5/6/25/26/27/57/58/59/60/80 (drawn) - which bit is on which pin is open.",
    ],
}
SHEETS = [
    ("mcu_memory", "MCU, clock and memory"),
    ("glue_logic", "Address decoder, glue logic, timer clock"),
    ("peripherals", "PIA, PTM injector timer, input buffer"),
    ("inputs_analog", "Level shifter IC6, analog mux IC13"),
    ("output_drivers", "SE123 output drivers IC5 / IC800"),
    ("board_connectors", "Board-to-board headers A/B, C/D"),
    ("secondary_board", "Secondary board 079721-3521 (partial)"),
]


class Part:
    def __init__(self, ref, value, sheet, pins, conns=None, desc="", kind="ic", body_w=None):
        self.ref, self.value, self.sheet, self.pins = ref, value, sheet, pins
        self.conns = conns or {}
        self.desc, self.kind, self.body_w = desc, kind, body_w
        PARTS[ref] = self


def C(net, src="M"):
    return (net, src)


def two_pin(ref, value, sheet, net1, net2, src1="M", src2="M", desc="", kind="R"):
    Part(ref, value, sheet, [("1", "1", "T"), ("2", "2", "B")],
         {"1": (net1, src1), "2": (net2, src2)}, desc=desc, kind=kind)


VCC, GND, V12 = "+5V", "GND", "+12V"

# ---------------------------------------------------------------- MCU + memory
ic1_pins = [
    ("78", "A0", "L"), ("77", "A1", "L"), ("76", "A2", "L"), ("75", "A3", "L"), ("74", "A4", "L"),
    ("73", "A5", "L"), ("72", "A6", "L"), ("71", "A7", "L"), ("21", "A8", "L"), ("20", "A9", "L"),
    ("19", "A10", "L"), ("18", "A11", "L"), ("17", "A12", "L"), ("16", "A13", "L"), ("15", "A14", "L"),
    ("28", "D0", "L"), ("29", "D1", "L"), ("30", "D2", "L"), ("31", "D3", "L"), ("32", "D4", "L"),
    ("33", "D5", "L"), ("34", "D6", "L"), ("35", "D7", "L"),
    ("47", "R/W", "L"), ("48", "E", "L"), ("14", "ROM/IO_SEL", "L"), ("44", "XTAL", "L"), ("45", "EXTAL", "L"),
    ("3", "P3=PA6/OC2?", "R"), ("4", "P4=PA5/OC3?", "R"), ("5", "P5=PA4/OC4?", "R"),
    ("6", "P6", "R"), ("26", "P26", "R"), ("9", "P9", "R"), ("11", "P11", "R"),
    ("25", "P25", "R"), ("27", "P27", "R"), ("57", "P57", "R"), ("58", "P58", "R"), ("59", "P59", "R"),
    ("60", "P60", "R"), ("80", "P80", "R"),
    ("22", "VDD", "R"), ("41", "VDD", "R"), ("66", "VDD", "R"), ("83", "VDD", "R"),
    ("23", "VSS", "R"), ("40", "VSS", "R"), ("46", "VSS", "R"),
]
ic1 = {f"{n}": C(name) for n, name, s in ic1_pins if name.startswith(("A", "D")) and len(name) <= 3}
ic1.update({
    "47": C("RW_MCU"), "48": C("E_MCU"), "14": C("ROMSEL_E1_N"), "44": C("XTAL1"), "45": C("XTAL2"),
    "3": C("HDR_D6"), "4": C("HDR_C6"), "5": C("HDR_C5"), "6": C("HDR_C17"), "26": C("HDR_C8"),
    "9": C("IC6_OUT1_INV"), "11": C("IC1_P11"),
    "25": C("IC800_IN4"), "27": C("IC800_IN5"), "57": C("IC800_IN8"), "58": C("IC800_IN9"), "59": C("IC800_IN10"),
    "60": C("IC5_IN4"), "80": C("IC5_IN5"),
    "22": C(VCC), "41": C(VCC), "66": C(VCC), "83": C(VCC), "23": C(GND), "40": C(GND), "46": C(GND),
})
Part("IC1", "SC402617FN", "mcu_memory", ic1_pins, ic1,
     desc="Custom Motorola/Denso 68HC11 derivative, QFP. Only traced pins shown. "
          "P3/P4/P5 port-bit names are a hypothesis (descending pin order).", body_w=30.48)

rom_pins = ([(p, f"A{i}", "L") for i, p in enumerate(["10", "9", "8", "7", "6", "5", "4", "3", "25", "24", "21", "23", "2", "26", "27"])]
            + [("20", "~{CE}", "L"), ("22", "~{OE}", "L"), ("1", "VPP", "L")]
            + [(p, f"D{i}", "R") for i, p in enumerate(["11", "12", "13", "15", "16", "17", "18", "19"])]
            + [("28", "VCC", "R"), ("14", "GND", "R")])
rom = {p: C(n) for p, n, s in rom_pins if n[0] in "AD" and n[1:].isdigit()}
rom.update({"20": C("ROM_CE_N"), "22": C("RD_OE_N"), "28": C(VCC, "D"), "14": C(GND, "D")})
Part("IC11", "27C256", "mcu_memory", rom_pins, rom, desc="32 KiB program EPROM, CPU 0x8000-0xFFFF. VPP not traced.")

ram_pins = ([(p, f"A{i}", "L") for i, p in enumerate(["10", "9", "8", "7", "6", "5", "4", "3", "25", "24", "21", "23", "2"])]
            + [("20", "~{CE1}", "L"), ("26", "CE2", "L"), ("22", "~{OE}", "L"), ("27", "~{WE}", "L"), ("1", "NC", "L")]
            + [(p, f"D{i}", "R") for i, p in enumerate(["11", "12", "13", "15", "16", "17", "18", "19"])]
            + [("28", "VCC", "R"), ("14", "GND", "R")])
ram = {}
for p, n, s in ram_pins:
    if n[0] in "AD" and n[1:].isdigit():
        # A8..A12 and the data pins are measured; A0..A7 are "shared bus" in the docs -> datasheet pins
        src = "D" if (n[0] == "A" and int(n[1:]) < 8) else "M"
        ram[p] = C(n, src)
ram.update({"20": C("RAM_CE1_N"), "26": C("E"), "22": C("RD_OE_N"), "27": C("RW"),
            "28": C(VCC, "D"), "14": C(GND, "D")})
Part("IC10", "TC5564APL", "mcu_memory", ram_pins, ram, desc="8K x 8 SRAM, visible window 0x2C00-0x2FFF.")

Part("X1", "8 MHz", "mcu_memory", [("1", "1", "T"), ("2", "2", "B")], {"1": C("XTAL1"), "2": C("XTAL2")}, kind="X")
two_pin("C1", "40p C0G", "mcu_memory", "XTAL1", GND, "M", "U", desc="load capacitor, GND side assumed", kind="C")
two_pin("C2", "40p C0G", "mcu_memory", "XTAL2", GND, "M", "U", desc="load capacitor, GND side assumed", kind="C")
for i, r in enumerate(["R55", "R54", "R53", "R52", "R51", "R50", "R49", "R48"]):
    two_pin(r, "10k", "mcu_memory", VCC, f"D{i}", "U", "M", desc="data bus pull-up (VCC side assumed)")
for a, r in [("A14", "R57"), ("A13", "R58"), ("A12", "R59"), ("A11", "R60"), ("A10", "R61"), ("A9", "R62"), ("A8", "R63")]:
    two_pin(r, "10k", "mcu_memory", VCC, a, "U", "M", desc="address pull-up (VCC side assumed)")
two_pin("F3", "link", "mcu_memory", "RW_MCU", "RW", kind="F")
two_pin("F4", "link", "mcu_memory", "E_MCU", "E", kind="F")

# ---------------------------------------------------------------- glue logic
dec_pins = [("1", "A", "L"), ("2", "B", "L"), ("3", "C", "L"), ("4", "~{E1}", "L"), ("5", "~{E2}", "L"), ("6", "E3", "L"),
            ("15", "~{Y0}", "R"), ("14", "~{Y1}", "R"), ("13", "~{Y2}", "R"), ("12", "~{Y3}", "R"), ("11", "~{Y4}", "R"),
            ("10", "~{Y5}", "R"), ("9", "~{Y6}", "R"), ("7", "~{Y7}", "R"), ("16", "VCC", "R"), ("8", "GND", "R")]
Part("IC17", "74HC138AP", "glue_logic", dec_pins, {
    "1": C("A10"), "2": C("A11"), "3": C("A12"), "4": C("ROMSEL_E1_N"), "5": C("A14"), "6": C("A13"),
    "15": C("PTM_CS0_N"), "14": C("PIA_CS2_N"), "13": C("INBUF_OE1_N"), "12": C("RAM_CE1_N"),
    "11": C("NC"), "10": C("NC"), "9": C("NC"), "7": C("NC"), "16": C(VCC, "D"), "8": C(GND, "D")},
    desc="Y0 0x2000 PTM, Y1 0x2400 PIA, Y2 0x2800 input buffer, Y3 0x2C00 SRAM. Active: E1=0, A14=0, A13=1.")
nand_pins = [("1", "1A", "L"), ("2", "1B", "L"), ("4", "2A", "L"), ("5", "2B", "L"), ("9", "3A", "L"), ("10", "3B", "L"),
             ("12", "4A", "L"), ("13", "4B", "L"), ("3", "1Y", "R"), ("6", "2Y", "R"), ("8", "3Y", "R"), ("11", "4Y", "R"),
             ("14", "VCC", "R"), ("7", "GND", "R")]
Part("IC20", "74HC00AP", "glue_logic", nand_pins, {
    "1": C("RW"), "2": C("E"), "3": C("OE_N_RAW"),
    "4": C("IC6_OUT1"), "5": C("IC6_OUT1"), "6": C("IC6_OUT1_INV"),
    "9": C("HDR_C10"), "10": C("HDR_C10"), "8": C("IC20_G3_OUT"),
    "12": C("ROMSEL_E1_N"), "13": C("ROMSEL_E1_N"), "11": C("ROM_CE_N"),
    "14": C(VCC), "7": C(GND, "D")},
    desc="G1 = NAND(R/W,E) -> read strobe; G2 inverts IC6 out1 -> IC1:9; G3 C10 node -> IC1:11; G4 ROM /CE.")
ff_pins = [("1", "~{1CLR}", "L"), ("2", "1D", "L"), ("3", "1CLK", "L"), ("4", "~{1PRE}", "L"),
           ("13", "~{2CLR}", "L"), ("12", "2D", "L"), ("11", "2CLK", "L"), ("10", "~{2PRE}", "L"),
           ("5", "1Q", "R"), ("6", "~{1Q}", "R"), ("9", "2Q", "R"), ("8", "~{2Q}", "R"), ("14", "VCC", "R"), ("7", "GND", "R")]
Part("IC9", "74HC74AP", "glue_logic", ff_pins, {
    "1": C(VCC), "13": C(VCC), "4": C(VCC), "10": C(VCC), "11": C("E"),
    "12": C("IC9_D2"), "8": C("IC9_D2"), "9": C("IC9_E_DIV2"), "3": C("IC9_E_DIV2"),
    "2": C("IC9_D1"), "6": C("IC9_D1"), "5": C("IC9_E_DIV4"), "14": C(VCC, "D"), "7": C(GND, "D")},
    desc="Two toggle stages: E/2, E/4 -> PTM clock (2 us).")
two_pin("F1", "link", "glue_logic", "IC9_E_DIV4", "PTM_CLK", kind="F")
two_pin("F2", "link", "glue_logic", "OE_N_RAW", "RD_OE_N", kind="F")
two_pin("R56", "10k", "glue_logic", VCC, "ROMSEL_E1_N", desc="pull-up on IC1:14 / decoder enable")
two_pin("R606", "1k", "glue_logic", "IC20_G3_OUT", "IC1_P11")

# ---------------------------------------------------------------- peripherals
pia_pins = ([(str(2 + i), f"PA{i}", "L") for i in range(8)] + [(str(10 + i), f"PB{i}", "L") for i in range(8)]
            + [("40", "CA1", "L"), ("39", "CA2", "L"), ("18", "CB1", "L"), ("19", "CB2", "L"), ("38", "~{IRQA}", "L"), ("37", "~{IRQB}", "L")]
            + [(str(33 - i), f"D{i}", "R") for i in range(8)]
            + [("35", "RS1", "R"), ("36", "RS0", "R"), ("21", "R/~{W}", "R"), ("25", "E", "R"), ("22", "CS0", "R"),
               ("24", "CS1", "R"), ("23", "~{CS2}", "R"), ("34", "~{RESET}", "R"), ("20", "VCC", "R"), ("1", "VSS", "R")])
pia = {str(33 - i): C(f"D{i}") for i in range(8)}
pia.update({
    "2": C("PIA_PA0_STARTER", "F"), "3": C("PIA_PA1_IDLE_SW", "F"), "4": C("PIA_PA2_CODE0", "F"), "5": C("PIA_PA3_CODE1", "F"),
    "6": C("PIA_PA4_ACT_MONITOR", "F"),
    "7": C("PIA_PA5_STRAP"), "8": C("PIA_PA6_STRAP"), "9": C("PIA_PA7_STRAP"),
    "10": C("PIA_PB0_AC_RELAY"), "11": C("PIA_PB1_SPARE"), "12": C("PIA_PB2_VRIS1"), "13": C("PIA_PB3_VRIS2"),
    "14": C("PIA_PB4_PRC"), "15": C("PIA_PB5_OUT"), "16": C("HDR_B8"), "17": C("HDR_A20_WDOG"),
    "40": C(GND), "18": C(GND), "19": C("PIA_CB2"), "37": C("NC"), "38": C("NC"),
    "35": C("A0"), "36": C("A1"), "21": C("RW"), "25": C("E"), "22": C("PIA_CS0", "U"), "24": C("PIA_CS1", "U"),
    "23": C("PIA_CS2_N"), "34": C("HDR_D7_RESET_N"), "20": C(VCC, "D"), "1": C(GND, "D")})
Part("IC4", "HD63BP21P", "peripherals", pia_pins, pia,
     desc="PIA at 0x2400. RS swapped: RS1=A0, RS0=A1. DDRA=00 (inputs), DDRB=BF. PB7 = external watchdog strobe.")
pullups = [("R30", "HDR_A20_WDOG"), ("R31", "PIA_PB5_OUT"), ("R32", "PIA_PB4_PRC"), ("R33", "PIA_PB3_VRIS2"),
           ("R34", "PIA_PB2_VRIS1"), ("R35", "PIA_PB1_SPARE"), ("R36", "PIA_PB0_AC_RELAY"),
           ("R39", "PIA_PA5_STRAP"), ("R38", "PIA_PA6_STRAP")]
for r, net in pullups:
    two_pin(r, "10k", "peripherals", VCC, net, "U", "M", desc="pull-up (VCC side assumed)")
two_pin("R37", "n.b.", "peripherals", VCC, "PIA_PA7_STRAP", "U", "M", desc="not populated - variant strap")
two_pin("R42", "n.b.", "peripherals", "PIA_PA5_STRAP", GND, "M", "U", desc="not populated - variant strap")
two_pin("R41", "n.b.", "peripherals", "PIA_PA6_STRAP", GND, "M", "U", desc="not populated - variant strap")
two_pin("R40", "10k", "peripherals", "PIA_PA7_STRAP", GND, "M", "U", desc="pull-down - variant strap")
two_pin("R28", "10k", "peripherals", "PIA_CB2", GND, "M", "U", desc="pull-down on CB2")
two_pin("R26", "?", "peripherals", "PIA_CS0", GND, "M", "U",
        desc="documented as pull-down, but CS0 is active-high - must be a pull-up for the PIA to work. VERIFY")
two_pin("R27", "?", "peripherals", "PIA_CS1", GND, "M", "U",
        desc="documented as pull-down, but CS1 is active-high - must be a pull-up for the PIA to work. VERIFY")
two_pin("R25", "10k", "peripherals", "D4", GND, "U", "U", desc="documented as pull-down on IC4:29 (= D4). VERIFY")

ptm_pins = [("28", "~{C1}", "L"), ("4", "~{C2}", "L"), ("7", "~{C3}", "L"), ("26", "~{G1}", "L"), ("2", "~{G2}", "L"), ("5", "~{G3}", "L"),
            ("10", "RS0", "L"), ("11", "RS1", "L"), ("12", "RS2", "L"), ("13", "R/~{W}", "L"), ("17", "E", "L"),
            ("15", "~{CS0}", "L"), ("16", "CS1", "L"), ("8", "~{RESET}", "L"),
            ("27", "O1", "R"), ("3", "O2", "R"), ("6", "O3", "R"), ("9", "~{IRQ}", "R")]
ptm_pins += [(str(25 - i), f"D{i}", "R") for i in range(8)] + [("14", "VCC", "R"), ("1", "VSS", "R")]
ptm = {str(25 - i): C(f"D{i}") for i in range(8)}
ptm.update({"28": C("PTM_CLK"), "4": C("PTM_CLK"), "7": C("PTM_CLK"), "26": C(GND), "2": C(GND), "5": C(GND),
            "10": C("A0"), "11": C("A1"), "12": C("A2"), "13": C("RW"), "17": C("E"), "15": C("PTM_CS0_N"),
            "16": C(VCC), "8": C("HDR_D7_RESET_N"), "27": C("HDR_C14"), "3": C("HDR_C15"), "6": C("HDR_C16"),
            "9": C("NC"), "14": C(VCC), "1": C(GND, "D")})
Part("IC7", "HD63B40P", "peripherals", ptm_pins, ptm,
     desc="PTM at 0x2000, single-shot mode: O1/O2/O3 = injector channels B/D/F (firmware). "
          "Pin 18 is D7 (datasheet + bus table); IC7 table in BOM says GND - conflict.")
two_pin("R85", "10k", "peripherals", VCC, "HDR_C14", "U", "U", desc="pull-up O1 (R85/R86 assignment from 'context')")
two_pin("R86", "?", "peripherals", VCC, "HDR_C15", "U", "U", desc="pull-up O2 (R85/R86 assignment from 'context')")
two_pin("R87", "10k", "peripherals", VCC, "HDR_C16", "U", "M", desc="pull-up O3")

buf_pins = [("1", "~{OE1}", "L"), ("19", "~{OE2}", "L")] + [(str(2 + i), f"A{i+1}", "L") for i in range(8)] \
    + [(str(18 - i), f"Y{i+1}", "R") for i in range(8)] + [("20", "VCC", "R"), ("10", "GND", "R")]
Part("IC3", "74HC541", "peripherals", buf_pins, {
    "1": C("INBUF_OE1_N"), "19": C("RD_OE_N"),
    "2": C("HDR_A5"), "3": C("HDR_A4"), "4": C("HDR_B5"), "5": C("HDR_B6"), "6": C("IC6_OUT7"),
    "7": C("HDR_B7"), "8": C("HDR_A6"), "9": C("HDR_B9"),
    "18": C("D7"), "17": C("D6"), "16": C("D5"), "15": C("D4"), "14": C("D3"), "13": C("D2"), "12": C("D1"), "11": C("D0"),
    "20": C(VCC, "D"), "10": C(GND, "D")},
    desc="Input port 0x2800 -> MODE_FLAGS_53 (debounced switch inputs).")

# ---------------------------------------------------------------- inputs / analog
ls_pins = [("23", "IN0/REF", "L"), ("22", "IN1", "L"), ("21", "IN2", "L"), ("20", "IN3", "L"), ("19", "IN4", "L"),
           ("18", "IN5", "L"), ("17", "IN6", "L"), ("16", "IN7", "L"), ("15", "IN8", "L"), ("14", "IN9", "L"), ("13", "IN10", "L"),
           ("2", "OUT1", "R"), ("3", "OUT2", "R"), ("4", "OUT3", "R"), ("5", "OUT4", "R"), ("6", "OUT5", "R"), ("7", "OUT6", "R"),
           ("8", "OUT7", "R"), ("9", "OUT8", "R"), ("10", "OUT9", "R"), ("11", "OUT10", "R"),
           ("1", "V12", "R"), ("24", "V5", "R"), ("12", "GND", "R")]
Part("IC6", "D151821-0020", "inputs_analog", ls_pins, {
    "22": C("IC6_IN1"), "2": C("IC6_OUT1"), "8": C("IC6_OUT7"), "1": C(V12), "24": C(VCC), "12": C(GND)},
    desc="Denso comparator / level shifter. OUT1 = comparator IN1 vs IN0. Other channels untraced.")
two_pin("R99", "5.1k", "inputs_analog", VCC, "IC6_IN1", "U", "M", desc="pull-up at IC6:22 (rail assumed +5V)")
two_pin("R100", "5.1k", "inputs_analog", "IC6_IN1", GND, "M", "U", desc="pull-down at IC6:22")

mux_pins = [("13", "X0", "L"), ("14", "X1", "L"), ("15", "X2", "L"), ("12", "X3", "L"), ("1", "X4", "L"), ("5", "X5", "L"),
            ("2", "X6", "L"), ("4", "X7", "L"), ("11", "A", "L"), ("10", "B", "L"), ("9", "C", "L"), ("6", "~{INH}", "L"),
            ("3", "X", "R"), ("16", "VDD", "R"), ("8", "VSS", "R"), ("7", "VEE", "R")]
Part("IC13", "TC4051BP", "inputs_analog", mux_pins, {
    "13": C("MUX_X0_UNUSED", "F"), "14": C("MUX_X1_KNOCK_IF_BIAS", "F"), "15": C("MUX_X2_BARO", "F"),
    "12": C("MUX_X3_VBATT", "F"), "1": C("MUX_X4_COOLANT", "F"), "5": C("MUX_X5_FAN_THERMO", "F"),
    "2": C("MUX_X6_IAT", "F"), "4": C("MUX_X7_VBATT", "F"),
    "11": C("MUX_SEL_A_P1033_5", "F"), "10": C("MUX_SEL_B_P1033_6", "F"), "9": C("MUX_SEL_C_P1033_7", "F"),
    "3": C("MCU_AN7_MUX_OUT", "F")},
    desc="Channel functions and select bits from firmware (select value 0x20 per channel). Pins not traced.")
Part("IC21", "TLC272", "inputs_analog", [("3", "1IN+", "L"), ("2", "1IN-", "L"), ("5", "2IN+", "L"), ("6", "2IN-", "L"),
                                         ("1", "1OUT", "R"), ("7", "2OUT", "R"), ("8", "VDD", "R"), ("4", "GND", "R")], {},
     desc="Dual op-amp, connections not traced yet.")
Part("IC8", "74HC595", "inputs_analog", [("14", "SER", "L"), ("11", "SRCLK", "L"), ("12", "RCLK", "L"), ("10", "~{SRCLR}", "L"),
                                         ("13", "~{OE}", "L"), ("15", "QA", "R"), ("1", "QB", "R"), ("2", "QC", "R"), ("3", "QD", "R"),
                                         ("4", "QE", "R"), ("5", "QF", "R"), ("6", "QG", "R"), ("7", "QH", "R"), ("9", "QH'", "R"),
                                         ("16", "VCC", "R"), ("8", "GND", "R")], {},
     desc="Shift register, connections not traced yet. Firmware has no bit-banged shift output - "
          "possibly driven by the SPI (knock threshold, PD5 latch strobe).")

# ---------------------------------------------------------------- output drivers
se123_pins = ([(str(n), f"IN{n}", "L") for n in range(2, 11)] + [("1", "VCC", "L"), ("13", "VCC", "L")]
              + [(str(n), f"OUT{n}", "R") for n in range(14, 23)] + [("23", "NC", "R"), ("24", "V12", "R"),
                                                                     ("11", "GND", "R"), ("12", "GND", "R")])
Part("IC5", "SE123", "output_drivers", se123_pins, {
    "4": C("IC5_IN4"), "5": C("IC5_IN5"), "6": C("PIA_PB0_AC_RELAY"), "7": C("PIA_PB4_PRC"), "8": C("PIA_PB2_VRIS1"),
    "9": C("PIA_PB3_VRIS2"), "10": C("PIA_PB1_SPARE"),
    "14": C("HDR_C4"), "15": C("HDR_C11"), "16": C("HDR_C12"), "17": C("HDR_D16"), "18": C("HDR_D14"),
    "19": C("HDR_A10"), "20": C("HDR_B12"), "21": C("HDR_A1"), "22": C("NC"), "23": C("NC"),
    "1": C(VCC), "13": C(VCC), "24": C(V12), "11": C(GND), "12": C(GND)},
    desc="Hypothesised channel pairs IN n <-> OUT (24-n). With firmware: PB0 A/C relay -> OUT18 (D14), "
         "PB4 PRC -> OUT17 (D16), PB2 VRIS1 -> OUT16 (C12), PB3 VRIS2 -> OUT15 (C11), PB1 spare -> OUT14 (C4).")
Part("IC800", "SE123", "output_drivers", se123_pins, {
    "4": C("IC800_IN4"), "5": C("IC800_IN5"), "7": C("PIA_PB5_OUT"), "8": C("IC800_IN8"), "9": C("IC800_IN9"), "10": C("IC800_IN10"),
    "14": C("HDR_C4"), "15": C("HDR_D12"), "16": C("HDR_D19"), "17": C("HDR_D18"), "18": C("HDR_A9"),
    "19": C("HDR_C20"), "20": C("HDR_D13"), "21": C("HDR_D15"), "22": C("HDR_C19"), "23": C("NC"),
    "1": C(VCC), "13": C(VCC), "24": C(V12), "11": C(GND), "12": C(GND)},
    desc="Second SE123. PB5 -> IN7 -> OUT17 (D18) by channel hypothesis. IN4/5/8/9/10 come from IC1 port pins "
         "(fans, fuel pump, MIL, purge, EGR candidates - pin mapping not yet known).")

# ---------------------------------------------------------------- secondary board (partial)
se074_pins = [("4", "IN4", "L"), ("5", "IN5", "L"), ("6", "IN6", "L"), ("7", "IN7/EN?", "L"), ("1", "COM1", "L"), ("2", "COM2", "L"),
              ("10", "P10", "R"), ("11", "OUT11", "R"), ("12", "OUT12", "R"), ("13", "OUT13", "R"),
              ("9", "V12", "R"), ("16", "P16", "R"), ("3", "P3", "R"), ("14", "P14", "R"), ("8", "P8", "R"), ("15", "P15", "R")]
Part("IC700", "SE074", "secondary_board", se074_pins, {
    "4": C("HDR_C5"), "5": C("HDR_C6"), "6": C("HDR_D6"), "7": C("HDR_C8"), "1": C("HDR_C3"), "2": C("HDR_C3"),
    "13": C("IC700_OUT13"), "12": C("IC700_OUT12"), "11": C("IC700_OUT11"),
    "9": C(V12), "16": C(VCC), "3": C(GND), "8": C(GND), "14": C(GND)},
    desc="Injector pre-driver, channels A/C/E from HC11 OC4/OC3/OC2 (firmware), via IC1 pins 5/4/3 (measured).")
Part("IC701", "SE074", "secondary_board", se074_pins, {
    "4": C("HDR_C14"), "5": C("HDR_C15"), "6": C("HDR_C16"), "7": C("HDR_C17"), "1": C("HDR_C3"), "2": C("HDR_C3"),
    "10": C("IC701_P10"), "13": C("IC701_OUT13"), "12": C("IC701_OUT12"), "11": C("IC701_OUT11"),
    "9": C(V12), "16": C(VCC), "3": C(VCC), "14": C(VCC), "8": C(GND)},
    desc="Injector pre-driver, channels B/D/F from PTM O1/O2/O3.")
Part("IC250", "MP611", "secondary_board", [("19", "P19", "L"), ("12", "VCC", "R"), ("3", "GND", "R"), ("15", "GND", "R")],
     {"19": C("HDR_C3"), "12": C(VCC), "3": C(GND), "15": C(GND)}, desc="Denso custom IC, only traced pins shown.")
Part("IC_001", "SE134", "secondary_board", [("4", "P4", "L"), ("7", "VCC", "R"), ("6", "GND", "R"), ("10", "V12", "R"), ("11", "V12", "R")],
     {"4": C("HDR_D7_RESET_N"), "7": C(VCC), "6": C(GND), "10": C(V12), "11": C(V12)},
     desc="Silkscreen IC001 (drawn as IC_001: KiCad reads IC001 as a duplicate of IC1). 12-pin SIL Denso IC on the reset net (supervisor candidate).")
Part("IC500", "D151821-0020", "secondary_board", ls_pins, {
    "3": C("HDR_A5"), "4": C("HDR_B6"), "6": C("HDR_B7"), "7": C("HDR_A4"), "8": C("HDR_B5"), "10": C("HDR_A6"), "11": C("HDR_B9"),
    "1": C(V12, "U"), "24": C(VCC, "U"), "12": C(GND, "U")},
    desc="Same device as IC6; outputs read by the MCU through IC3. Supply pins by analogy with IC6.")
for drv, (ic, pin, res, conn) in {
        "T711": ("IC700", "13", "R713", "3U"), "T731": ("IC700", "12", "R733", "3W"), "T751": ("IC700", "11", "R753", "3Y"),
        "T721": ("IC701", "13", "R723", "3V"), "T741": ("IC701", "12", "R743", "3X"), "T761": ("IC701", "11", "R763", "3Z")}.items():
    two_pin(res, "?", "secondary_board", f"{ic}_OUT{pin}", f"{drv}_IN")
    Part(drv, "driver", "secondary_board", [("1", "IN", "L"), ("2", "OUT", "R")],
         {"1": C(f"{drv}_IN"), "2": C(f"ECU_{conn}")}, desc="Injector low-side driver (emitter/ground side not traced)", kind="ic")
two_pin("R825", "?", "secondary_board", "IC701_P10", "T801_P1")
Part("T801", "?", "secondary_board", [("1", "1", "L"), ("2", "2", "R"), ("3", "3", "R")],
     {"1": C("T801_P1"), "2": C(GND), "3": C("T801_P3_SENSE")}, desc="Sense / ground-monitor network (pin 3: pull-up, divider, tantalum)")
Part("J3", "ECU connector (injector pins)", "secondary_board",
     [(p, p, "L") for p in ["3U", "3V", "3W", "3X", "3Y", "3Z"]],
     {p: C(f"ECU_{p}") for p in ["3U", "3V", "3W", "3X", "3Y", "3Z"]}, desc="Injectors 1-6 candidates (82 ohm class).", kind="conn")


# ---------------------------------------------------------------- board connectors
hdr_nets = {}
for p in PARTS.values():
    for pin, (net, src) in p.conns.items():
        if net.startswith("HDR_"):
            hdr_nets[net] = True


def hdr_pin_id(net):
    # HDR_A20_WDOG -> A20
    tok = net.split("_")[1]
    return tok


def make_header(ref, rows, sheet, desc):
    pins, conns = [], {}
    for row, side in zip(rows, "LR"):
        for i in range(1, 21):
            pid = f"{row}{i}"
            pins.append((pid, pid, side))
    for net in hdr_nets:
        pid = hdr_pin_id(net)
        if pid[0] in rows:
            conns[pid] = C(net)
    Part(ref, f"2x20 {rows[0]}/{rows[1]}", sheet, pins, conns, desc=desc, kind="conn")


make_header("J1", "AB", "board_connectors", "Main board header A1-A20 / B1-B20 to secondary board (PCB silkscreen).")
make_header("J2", "CD", "board_connectors", "Main board header C1-C20 / D1-D20 to secondary board (PCB silkscreen).")
