# Open Questions and Next Checks

> Working documentation. Not an official Mazda or Denso document. Confidence varies; measured project data has priority over generic internet pinouts.

## Resolved by firmware analysis

| Topic | Result | Where |
|---|---|---|
| ROM start address | `0x8000-0xFFFF` confirmed, reset vector `0x8E5E` | [`firmware/02`](firmware/02_startup_scheduler_interrupts.md) |
| Internal memory map | RAM at `$0000` (keep-alive `0000-001F`), registers at `$1000-$107F` | [`firmware/01`](firmware/01_memory_map_and_io.md) |
| IC4 RS swap | Confirmed by the PIA init sequence | [`firmware/01`](firmware/01_memory_map_and_io.md) |
| `0x2401` bit7 / A20 | External watchdog strobe, only while the main loop is alive | [`firmware/02`](firmware/02_startup_scheduler_interrupts.md) |
| IC7 timer use | Three single-shot injector channels B/D/F, 2 us clock, no IRQ | [`firmware/04`](firmware/04_fuel_injection.md) |
| Why 3 timer outputs for 6 injectors | A/C/E on HC11 OC4/OC3/OC2 -> IC700, B/D/F on PTM -> IC701 | [`firmware/04`](firmware/04_fuel_injection.md) |
| IC3 bit semantics | Debounced switch inputs (`MODE_FLAGS_53`); individual bit meanings still open (see below) | [`firmware/03`](firmware/03_sensors_and_engine_position.md) |
| Output functions | Actuator circuit test + DTC table identify PRC, purge, EGR x2, IAC, VRIS x2, fan relay | [`firmware/08`](firmware/08_diagnostics_and_test_modes.md) |
| F pin / MIL | MIL = PORTD bit1 (connector F still to be traced) | [`firmware/08`](firmware/08_diagnostics_and_test_modes.md) |
| Ghidra HC11 module | `ghidra-hc11-lang`, `HC-11:BE:16:default` | [`ghidra_hc11_setup.md`](ghidra_hc11_setup.md) |

## Still open - needs measurements on the board / car

| Topic | What the firmware says | Suggested check |
|---|---|---|
| TCNT tick | 2 us is strongly implied by the scaling (rpm thresholds, rev limit, idle target), but the prescaler register was not identified | Scope PA3 (IAC PWM): the period should be 4.1 ms (0x800 ticks) |
| Crank angle of events A/B | Spark `0x49` = event B; 10 deg BTDC is assumed | Timing light: in spark mode 1 (cranking or AFM unplugged) the spark is exactly at event B |
| Injector channel -> connector | A/C/E = PA4/PA5/PA6 -> IC700, B/D/F = PTM O1..O3 -> IC701; SE074 in->out order unknown | Continuity IC1 pins 3/4/5 -> IC700:4/5/6 -> T711/T731/T751 -> 3U/3W/3Y |
| Which cylinder is phase 0 | Defined by the cam signal transition | Scope cam (PA1) vs injector outputs |
| IC1 pin <-> port bit mapping | PA3..PA7 = IC1:6..3 inferred from the descending A8-A15 order | Continuity test |
| IGT pin | PA7/OC1, low = dwell | Trace PA7 to connector G or 3G |
| Fan relays | `$1002` bits 4/5/6 (bit4 = DTC 67) | Trace to 2P / 3L / 3N |
| Fuel pump relay | `$1002` bit1 (set below 500 rpm) is the candidate | Trace to 3T |
| PIA PB5 (IC800:7) | Active during fuel cut, cold engine or faults | Trace the IC800 output; A/T unit signal? |
| `$1002` bit7 | Crank signal select NE1/NE2 (strong, from PR #1) | Trace to the NE1/NE2 switch; scope NE1, NE2 and PA2 while starting |
| Monitor output (`$1033.3`, PWM 3+4) | Diagnosis monitor (switch / O2 monitor) | Trace to the diagnosis connector |
| Actuator monitor PIA PA4 | Read back during the actuator test | Trace to the SE123 / driver status lines |
| `MODE_FLAGS_53` bits (IC3) and `55.2/55.3` | Load / range switches, A/T signals | Switch each input on the bench and watch which IC3 bit toggles |
| Unused analog inputs | AN2 (digital level), AN4, mux X0 unused; X3 and X7 both feed battery | Trace AN2/AN4/X0/X7 |
| Knock interface | SPI threshold byte + PD5 latch, window compare `$1054/$1050`, pulse count `$1073/$1075` | Identify the knock IC (secondary board) |
| `FFD2` pulses | Second crank signal (NE2 candidate), counted while NE1 is selected | Find the pin of the custom interrupt |
| AFM characteristic | Airflow ~ 1/V^2 linearisation | Measure the AFM output vs airflow |
| Absolute units | Coolant/IAT index -> deg C, battery index -> V, `ENGINE_LOAD_BD` -> mg/stroke | Bench: resistor substitution on the NTC inputs, variable supply |
| Vehicle speed scaling | Pulses per 3 x 655 ms windows | Count VSS pulses vs speed |
| 3G / G distributor functions | Only one IGT output (PA7) found in firmware | Harness / oscilloscope |
| IC20 Gate 3 / C10 node | Goes to IC1:11 (not referenced as a port bit by the analysis) | Trace C10 node, observe IC1:11 during reset |

## Additional useful checks

| Topic | Why it matters | Suggested check |
|---|---|---|
| Checksum balance word | Needed for modified calibrations: word sum `8000-FFFF` must stay `AA55` | Verify that `FFBE` (unreferenced) is the intended balance word |
| `0xE9BA` `LDX $00` | Probable original firmware bug in the idle integrator cap | Compare with other KL05 ROM revisions if available |
| Coolant / IAT deg C scale | PR #1 proposes deg C = value x 0.625 - 40 (from the KF11 image) | Resistor substitution on the coolant input, compare with `COOLANT_TEMP_B1` |
| Spark TDC offset | Event B = 10 deg BTDC (ours) vs value 43 = TDC (PR #1, supported by `0x847D` = 86 = 10.1 deg) | Timing light at a known spark value |
| Factory terminal names vs working pin list | PR #1 quotes the workshop manual: 3G = G input, 3D = ground, 3I = VRIS No.1 / 3J = No.2, 3O = EGR vent / 3P = EGR vacuum | Re-measure 3G, 3D, 3I/3J, 3O/3P |
| VRIS solenoid polarity | Firmware energises VRIS 1 (PB2, 3J) at part load above 500 rpm and only at 3250-6250 rpm at full load | Energise 3J and watch whether the shutter valve opens or closes |
| SE074 pin 7 / PTM polarity | PTM one-shot output polarity vs active-low OC outputs | Scope IC701:4 and IC700:4 during injection |
