# 08 - Self-Diagnosis, Fault Codes and Test Modes

> Working documentation. Static firmware analysis. The code table is read directly from ROM (`F7A6`/`F7F3`) and is
> therefore **confirmed**; the physical meaning of codes 01-05 follows Mazda conventions and the detecting code.

## Fault code table

| Code | Flag bit | Detected in | Meaning | Lights MIL |
|---|---|---|---|---|
| 01 | `7C.1` | **never set** in this firmware (only `BSET`/`STAA` writers of `7C` are listed in the text below) | IGF ignition confirmation (Mazda code 01; detection not present in this image) | no |
| 02 | `7C.6` | TIC2 ISR `a3e1`, `a429`, NE2 pulse check `a3ab` | NE2 crank signal missing (NE2 selected, or NE2 check failed) | yes |
| 03 | `7C.3` | sync `a19d` | G (cam) signal / sync lost | yes |
| 04 | `7C.2` | `a3e1`, `a429` | NE1 crank signal missing (NE1 selected by `$1002.7`) | yes |
| 05 | `7C.4` | `9e32` | Knock interface (mux X1 outside 1.25..3.75 V) | yes |
| 08 | `7C.7` | `9ad7` | Airflow meter (raw < `0x29`) | yes |
| 09 | `7E.0` | `9d41` | Coolant temperature sensor | yes |
| 10 | `7E.1` | `9d41` | Intake air temperature sensor | yes |
| 12 | `7E.2` | `9e4f` | Throttle position sensor | yes |
| 14 | `7E.3` | `9d41` | Barometric pressure sensor | yes |
| 15 | `82.0` | `b219` | O2 sensor B (AN5, bank B/D/F) inactive | yes |
| 16 | `7E.4` | `ef1d` | EGR position sensor / EGR valve stuck | yes |
| 17 | `82.1` | `b219`/`b29a` | O2 sensor B / feedback bank B/D/F not switching | yes |
| 23 | `82.2` | `b219` | O2 sensor A (AN6, bank A/C/E) inactive | yes |
| 24 | `82.3` | `b219`/`b29a` | O2 sensor A / feedback bank A/C/E not switching | yes |
| 25 | `80.0` | actuator test | Fuel pressure regulator control solenoid (PIA PB4) | no |
| 26 | `80.1` | actuator test | Purge solenoid (`$1033.2`) | no |
| 28 | `80.2` | actuator test | EGR vacuum solenoid (`$1033.1`) | no |
| 29 | `80.3` | actuator test | EGR vent solenoid (`$1033.0`) | no |
| 34 | `80.4` | actuator test | Idle air control valve (PA3) | no |
| 41 | `81.1` | actuator test | VRIS solenoid 1 (PIA PB2) | no |
| 46 | `81.2` | actuator test | VRIS solenoid 2 (PIA PB3) | no |
| 67 | `80.6` | actuator test | Coolant fan relay (`$1002.4`) | no |
| 69 | `7E.5` | `9d41` | Fan thermo sensor | yes |

MIL masks (`TBL_MIL_DTC_MASKS_F7EE`): `7C & DC`, `7E & 3F`, `80 & 00`, `81 & 00`, `82 & 0F`.

Writers of `7C`:
- `BSET` at `9AE9` (.7), `9E48` (.4), `A22E`/`A420`/`A442` (.6), `A395`/`A3DD` (.3), `A425`/`A43D` (.2);
- the actuator test via `LDX #$7C` + offset table `F959` (.0 only);
- the clear at `F98D`.

Bit 1 (code 01) has no writer.

## Detection and debounce

- Sensor range checks need **two consecutive** bad samples (every 262 ms):
  - the first bad sample sets the pending byte `7F` (or `7D` for `7C`);
  - the second sets the confirmed byte `7E`/`7C`.
  - While a fault is confirmed, a default value is substituted.
- The code also falls back on faults:
  - AFM fault: limp-home airflow from rpm, fixed spark (mode 1), no closed loop.
  - Sync lost: simultaneous injection.
  - Knock fault: maximum retard and the low-octane map.
  - Coolant fault: cold rev limit 5500 rpm.

## Storage (`STORE_DTC_MEMORY_F56F`)

- Every main-loop pass ORs `7C`, `7E` and `82` into the keep-alive pairs `0015/0014`, `0017/0016` and `0019/0018` (value / complement).
- During the first `0x7A` loops after reset, and while cranking, only part of the bits are stored.
- Actuator-test codes (`80`/`81`) are **not** stored in keep-alive RAM.
- Codes are erased:
  - when keep-alive RAM fails its check (battery disconnected);
  - by the clear routine in the factory test (`f98c`).

## MIL and code output (`UPDATE_MIL_AND_MONITOR_F5BA`, every 65 ms)

- **MIL** = PORTD bit1, high = on.
  - Normal mode, engine stopped: on (bulb check).
  - Normal mode, engine running: on while any MIL-relevant code is current.
- **TEN mode** (`$1031.3` grounded):
  - Lamp check: about 3 s on, then 2 s off.
  - Then the stored codes are flashed in table order, 01 first.
  - Each code is two digits, tens then ones: tens are 1.2 s pulses, ones are 0.4 s pulses, gaps are 0.4 s.
  - There is 1.6 s between the digits and 4 s between codes.
- **Monitor output** (`$1033.3`, PWM ch3+4, period 40 ms):
  - Normal mode: on while the engine is stopped; when running, it follows the AFM fault or the O2 state.
  - TEN, engine off: switch monitor. It is on when any switch input is active.
  - TEN, engine running: the duty is proportional to the O2 feedback correction (`0154`/`0158`) plus learning.

## Actuator circuit test (`INIT_13_ACTUATOR_CIRCUIT_TEST 0xF823`)

- **Run conditions** (checked continuously, the test aborts otherwise): only at power-up, TEN grounded, starter input PIA PA0 low, no crank edge.
- **Baseline:** PWM ch1/ch2 are disabled so the EGR pins become GPIO. All tested outputs are switched **on**. The monitor input PIA PA4 must read 0.
- **Steps:** the jump table `JT_F947` switches one output **off** per step. PA4 must read 1 in each step. Each step is tried twice before its code is set:

| Step | Handler | Output | Code |
|---|---|---|---|
| 0 | `f881` | baseline | `7C.0` (aborts, MIL steady) |
| 1 | `f885` | PB4 PRC | 25 (skipped for variant `5E.1`) |
| 2 | `f894` | `$1033.2` purge | 26 |
| 3 | `f89b` | `$1033.1` EGR vacuum | 28 (skipped for `5E.1`) |
| 4 | `f8aa` | `$1033.0` EGR vent | 29 (skipped for `5E.1`) |
| 5 | `f8b9` | PA3 IAC | 34 |
| 6 | `f8c5` | PB2 VRIS 1 | 41 |
| 7 | `f8cc` | PB3 VRIS 2 | 46 |
| 8 | `f8d3` | `$1002.4` fan relay | 67 |

PA4 is probably a common driver monitor line from the output driver ICs. This still has to be traced on the board.

## Factory / end-of-line test mode (`FACTORY_TEST_MODE_F9BD`, every 65 ms)

**Entry:** TEN grounded, starter input PA0 high, engine speed **at least 0x2000 (8000 rpm, simulated on the bench)** (`f9e8 CPD #$2000` / `BCS` aborts below it), and the coolant ADC < 7 (sensor shorted to ground). Alternatively the IAT ADC < 7 with the idle switch open. The condition must hold for 8 calls.

**ROM/RAM test** (`2CF7 = A5`):
- ROM: the 16-bit word sum of `8000-FFFF` must be `AA55`.
- RAM: destructive pattern test of `0000-01FF` and `2C00-2FFF`.
- The watchdog keeps running.
- Result: a ROM or internal RAM failure lights the MIL; a ROM or external RAM failure turns the monitor on. The ECU then resets.

**Output / value test** (`2CF6 = A5`):
1. Fuel injection and PWM are disabled.
2. A switch pattern (table `FC58`) selects one of 15 outputs to activate (`FC7C`).
3. It also selects one of 18 values (`FCC4`) to report. The values are raw ADCs, TPS, coolant, IAT, battery, fan sensor, knock count, vehicle speed, EGR position, baro, both O2 sensors, option byte `8030` and the strap inputs.
4. The value is sent as a low pulse on the injector A pin (OC4).

**Sub-mode `2CF6 = 5A`:** forces baro to its default.

Leaving TEN after an `A5` test triggers a jump to RESET.

## ROM checksum

- The 16-bit big-endian word sum over `0x8000-0xFFFF` must be **`0xAA55`**. This is confirmed on this dump.
- The balancing word is most likely **`0xFFBE`** (`FA63`, unreferenced, between the code and the vectors). The ROM header (`0x8005-0x800F`) is not read either: `97 00`, then the build date `92 03 31` and `KL05_C`. The fill word at `0x8000` (`3F3F`) could also serve as balance word.
- Any calibration change has to re-balance this word, or the factory ROM test fails.
- The normal running code does **not** check the checksum.

## Serial communication

None. No SCI data register is read or written anywhere in the firmware. The diagnosis is purely lamp-based plus the monitor output.
