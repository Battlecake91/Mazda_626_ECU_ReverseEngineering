# KL05 Firmware Reverse Engineering (`ECU_079753-1815.bin`, ROM ID `KL05_C`, build date 1992-03-31)

> Working documentation. Not an official Mazda or Denso document. Everything here comes from static analysis of the
> 32 KiB EPROM image (Ghidra 12.2 with the `ghidra-hc11-lang` SLEIGH module). Nothing was executed on hardware.
> Confidence tags follow the project convention: **confirmed** (code proves it), **strong**, **working**, **open**.

## Notation

`57.7` means RAM byte `0x0057`, bit 7 (mask `0x80`). `$1033.2` means register `$1033`, bit 2. Addresses are CPU
addresses; ROM file offset = address - `0x8000`.

## Coverage

| Item | State |
|---|---|
| Code bytes disassembled | 28 090 of ~28 100 (all reachable code, incl. computed jumps / return-address tricks) |
| Functions | 285, all named and commented (no `FUN_xxxx` left) |
| RAM variables | 473 internal + external RAM locations named (`0x0000-0x01A0`, `0x2C00-0x2CFB`) |
| Calibration area `0x8000-0x8E5D` | all 561 referenced addresses covered (603 named items incl. table headers), values and axes in [`09_calibration_catalogue.md`](09_calibration_catalogue.md) |
| Hardware registers | MCU `$1000-$107F`, IC7 PTM, IC4 PIA, IC3 input buffer decoded |

What static analysis can not settle (needs bench / scope work) is listed in [`../open_questions.md`](../open_questions.md)
and at the end of each chapter.

## Chapters

| File | Content |
|---|---|
| [`01_memory_map_and_io.md`](01_memory_map_and_io.md) | Memory map, MCU register usage, complete I/O pin table (inputs, outputs, actuators). |
| [`02_startup_scheduler_interrupts.md`](02_startup_scheduler_interrupts.md) | Reset, register init, keep-alive RAM, watchdog/COP, main loop, time-slot scheduler, RTI tasks, ISRs. |
| [`03_sensors_and_engine_position.md`](03_sensors_and_engine_position.md) | ADC/mux map, sensor conditioning, airflow -> load chain, TPS, crank/cam sync, rpm, vehicle speed, switch inputs. |
| [`04_fuel_injection.md`](04_fuel_injection.md) | Pulse-width chain, corrections, sequential/simultaneous/cranking injection, timer programming, fuel-cut state machine. |
| [`05_ignition_and_knock.md`](05_ignition_and_knock.md) | Spark advance chain, maps, dwell, IGT output, knock window/threshold/retard, octane map switch. |
| [`06_idle_speed_control.md`](06_idle_speed_control.md) | Idle target, air request, feedback integrator, adaptation, IAC PWM output. |
| [`07_closed_loop_and_aux_outputs.md`](07_closed_loop_and_aux_outputs.md) | O2 feedback per bank, adaptive learning, purge, EGR servo, A/C, fans, PRC, VRIS, other outputs. |
| [`08_diagnostics_and_test_modes.md`](08_diagnostics_and_test_modes.md) | DTC detection and storage, code table, MIL flashing, TEN mode, actuator circuit test, factory test, ROM checksum. |
| [`09_calibration_catalogue.md`](09_calibration_catalogue.md) | All calibration scalars, 1D tables and 2D maps with axes and values. |
| [`10_ram_map.md`](10_ram_map.md) | Generated: every named RAM variable with meaning. |
| [`11_function_index.md`](11_function_index.md) | Generated: every function with address, size, callers and description. |
| [`ghidra_project.md`](ghidra_project.md) | How to load the annotated Ghidra project / apply the symbol files to your own project. |

## The firmware in one page

- **CPU / time base.** Custom 68HC11 derivative (SC402617FN), E = 2 MHz. RTI = 4.096 ms (confirmed). TCNT runs at
  2 us per tick (strong, see chapter 2). Main loop slice = 8.192 ms.
- **Structure.** Reset -> register init -> keep-alive RAM check -> endless main loop. Engine-synchronous work is done
  in the TIC1 (crank) ISR and in main-loop tasks released by crank-event flags; periodic work runs from a
  binary-weighted slot scheduler (16 ms ... 2.1 s) and from RTI-flag tasks (8 ms ... 2 s).
- **Engine position.** Crank signal on IC1/PA2, one edge every 60 deg (12 per 720 deg); cam signal on IC2/PA1
  sets phase 0 or 6. `ENGINE_PERIOD_CURRENT_E9` = us per 120 deg; `ENGINE_SPEED_DE` = 20 480 000 / E9 (rpm x 1.024).
- **Load.** Vane-type airflow meter on AN0 -> inverse-square linearisation -> airflow `BB` -> air charge per 120 deg
  `BF` -> filtered, density-corrected load `BD`.
- **Fuel.** Sequential, 6 channels A..F, alternating between HC11 output compares (A/C/E: OC4/OC3/OC2 -> IC700 SE074)
  and the external IC7 HD63B40 PTM in one-shot mode (B/D/F: T1/T2/T3 -> IC701 SE074). One pulse width per bank
  (`012A` A/C/E, `012C` B/D/F), each with its own O2 feedback and adaptive learning (two O2 sensors).
- **Ignition.** One IGT output (PA7/OC1), advance from a 15x14 load/rpm map plus corrections, knock control with an
  SPI-programmed threshold device and a second "low octane" map.
- **Idle.** IAC valve on PA3/OC5 driven by a software PWM in the OC5 ISR (0x800-tick period), target from coolant
  tables, PI-style integrator plus keep-alive adaptation.
- **Diagnosis.** 24 Mazda codes (01-69), stored in keep-alive RAM with complement copies, flashed on the MIL
  (PORTD.1) when the TEN terminal is grounded. TEN at key-on also runs an actuator circuit test. A factory test mode
  verifies the ROM checksum: 16-bit word sum over `0x8000-0xFFFF` must be `0xAA55` (balance word most likely `0xFFBE`).

## Important corrections to earlier notes

| Earlier assumption | Firmware evidence |
|---|---|
| Internal registers at `0x0000-0x007F`, RAM at `0x0080-0x047F` | `INIT=$01`: RAM at `$0000`, register block at `$1000-$107F`. `DAT_0049`, `0x67`, `0x0192` ... are RAM variables. |
| `ENGINE_LOAD_INDEX_B1` | Coolant temperature (NTC table 9E22, DTC 09). Renamed `COOLANT_TEMP_B1`. |
| `MEAS_ENABLE_FLAGS_67` | One-hot engine/fuel state (01 start, 02/08 fuel cut, 10 decel cut, 20/40 open loop, 80 closed loop). |
| `INJ_FULL_DISPATCH_ON_REF_PHASE_MODE` (`$7C`) | Engine-signal DTC byte (codes 01, 02, 03, 04, 05, 08). |
| `INJ_DELAY_GROUP_EVEN/ODD_12A/12C` | Final injector pulse widths per bank (A/C/E, B/D/F). |
| PWM ch3+4 (`$106E`) = IAC valve | IAC is PA3/OC5. PWM ch3+4 is the diagnosis monitor output (`$1033` bit3). |
| `0x2401` bit7 = external A20 candidate | Confirmed external watchdog strobe, toggled only while the main loop is alive. |
| `$1002` bit7 = sync fallback / ignition bypass | Crank signal select NE1 / NE2, consistent with DTC 02 = NE2 and 04 = NE1 (from PR #1). |

## Contributions

[PR #1](https://github.com/Battlecake91/Mazda_626_ECU_ReverseEngineering/pull/1) by Pavel Hrolovich
([`docs/firmware_findings_from_related_images.md`](../firmware_findings_from_related_images.md), merged) compares this image with related KL / KF images. These points
from it are adopted here after checking them against this image:

- **ROM header:** `KL05_C` at `0x800A`, build date `92 03 31` (BCD) at `0x8007`.
- **Factory test entry:** needs a simulated engine speed of at least 8000 rpm.
- **`$1002` bit7:** NE1/NE2 crank signal select, so DTC 02 = NE2, 04 = NE1 and 01 = IGF.
- **Alternatives, not yet adopted:** a coolant scale and a different spark TDC offset (chapters 5 and 9).

## Notable finding

`0xE9BA` contains `DE 00` (`LDX $00`) where the clamp logic clearly needs `LDX $24` (`DE 24`, as at `0xE8D0`).
If the idle integrator exceeds its cap right after an adaptation step it is loaded with the keep-alive magic `0x5AA5`
for one cycle. Very likely an original firmware bug (harmless in practice: the request is clamped and re-capped on
the next pass).
