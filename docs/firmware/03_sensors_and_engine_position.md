# 03 - Sensors, Load Calculation and Engine Position

> Working documentation. Static firmware analysis. RAM names refer to the annotated Ghidra project.

## ADC acquisition (`UPDATE_ADC_MUX_SCAN 0x99AC`, RTI context)

- Results are 10-bit, left-justified in 16-bit registers `$1040-$104E`.
- Two phases alternate on every RTI tick, so each phase repeats every 8.2 ms:
  - **Phase A:** `ADCTL = 0x50` converts AN0..AN7 in one go. The AN7 result is stored for the mux channel selected one tick earlier, so the TC4051 has settled.
  - **Phase B:** advances the TC4051 select (`$1033` bits 7..5). With the engine stopped it also takes an extra battery-voltage sample.
- Every mux channel is refreshed every 65.5 ms.
- The external watchdog is strobed from here (see chapter 2).

## Sensor processing (`PROCESS_TEMP_AND_MUX_SENSORS_9D41`, `UPDATE_TPS_9E4F`, `CHECK_MUX1_INPUT_RANGE_9E32`)

| Sensor | Raw | Processed | Conditioning | Fault (2 consecutive bad samples) / default |
|---|---|---|---|---|
| Coolant | `AB` (X4) | `COOLANT_TEMP_B1` (0 = cold ... FF = hot), `B4` = value latched at start | NTC table `9E22` (header `9E1F` = max F3, min 03, scale 10) | DTC 09, raw default `4C` |
| Intake air | `AF` (X6) | `INTAKE_AIR_TEMP_B5`, `B6` = latched at start | same NTC table `9E22` | DTC 10, default `79` |
| Throttle | `94` (AN1) | `CE`/`D2` (10/8 bit), `D4` = delta + 0x80 | valid `05..F4` | DTC 12, default `FF` |
| Barometric | `A7` (X2) | `BARO_PRESSURE_B7`, factor `CC` via `8E43` (0x80 at B7 = CD) | valid `4D..E6` | DTC 14, default `CD` |
| Battery | `A9` (X3, X7) | `BATTERY_VOLTAGE_B8` | used by dead time `82A2` and dwell `8E53` | - |
| Fan thermo | `AD` (X5) | `B2` (10 bit), flags `4B` | hysteresis bands `80F7-80FE` | DTC 69 (upper limit only when coolant warm) |
| Knock IF bias | `A5` (X1) | - | window `40..C0` (1.25..3.75 V) | DTC 05 (forces knock fallback) |
| Airflow meter | `92` (AN0) | `AIRFLOW_RATE_BB` | see below | DTC 08 when raw < `0x29` |
| O2 sensor 1 / 2 | `9E` / `9C` | `0111` / `0112` (4.9 mV/count) | 0.45 V / 0.55 V switching thresholds | DTC 15/17/23/24 (chapter 7) |
| EGR position | `98` (AN3) | `2CC0` | zero learned after start | DTC 16 |

## Airflow -> load chain

| Step | Function | Formula | Rate |
|---|---|---|---|
| Airflow | `CALC_AIRFLOW_FROM_AFM_9AD7` | 10-bit AFM clamped `0x333`, normalised to mantissa `0x40..0x7F` + exponent, word table `9B75` (~1/x^2) and a computed-branch LSRD chain -> `BB` | 8 ms |
| Limp home | same | on AFM fault: `BB = CAL 8057/8059 x variant factor x ENGINE_SPEED_DE` | 8 ms |
| Air charge | `CALC_AIR_CHARGE_9BF7` | `BF = (BB x E9) >> 16 x {5.6, 7.0, 7.58}` (variant `5C`) | 120 deg |
| Load | `CALC_ENGINE_LOAD_9C2E` | two first-order filters of `BF` (coefficients `8194`, `81A2`/`81B0` vs rpm), `BD = max(...)`, limited by `815C[rpm]`, x density factor `CD` | 120 deg |
| Transients | same | `C5` = slow filter of `BD`, `C7`/`C8` = positive / negative difference x 8 (accel / decel enrichment inputs) | 120 deg |
| Density | `9CFB`, `9D28` | `CD` from IAT factor `CB` (`8E33[B5]`) and baro factor `CC` | 262 ms / 2 s |

The airflow meter characteristic ~1/V^2 is unusual (vane AFMs usually have a falling voltage curve). Verify the AFM
type and wiring on the harness side (connector 3D).

## Engine position, sync and speed

### Signals

- **Crank (Ne):** PA2/TIC1, both edges captured (edge sense toggled after every capture). The source is NE1 or NE2,
  selected by `$1002` bit7 (see step 6). One edge every 60 deg crank,
  i.e. 12 per 720 deg. Edge types alternate: "A" events (`5A.7`) and "B" events (`5A.6`), 120 deg apart.
- **Cam (G):** PA1/TIC2. Its level is sampled on every crank edge.

### Synchronisation (`UPDATE_ENGINE_SYNC_AND_PHASE_A19D`, TIC1 ISR)

1. Processing starts after the first falling crank edge.
2. On a falling crank edge, a cam transition high->low gives candidate phase 0, and low->high gives candidate phase 6.
3. The candidate is confirmed if the opposite cam transition arrives exactly 6 crank edges later. Then:
   - `ENGINE_PHASE_0_11_E0` = candidate;
   - sync-valid flag `5A.3` is set;
   - DTC bit `7C.3` (code 03, G) is cleared;
   - the sync timeout `E2` is reloaded with `CAL 8E12` = 26 edges.
4. When synchronised:
   - `E0` counts 0..11, one step per crank edge.
   - A cam transition that is missing at phase 0/6 sets `5A.1`; one at any other phase sets `5A.2`. Either asserts the sync-fallback output `$1002.7`.
   - `E2` expiring sets DTC 03 and drops the sync.
5. Crank-signal faults:
   - 6 or more cam edges without a crank edge (`CAL 8E14`), or
   - 11 or more main-loop ticks with the starter on but no crank edge,
   - sets `7C.6` (code 02, NE2) if NE2 is selected, or `7C.2` (code 04, NE1) if NE1 is selected.
6. Crank signal select (`$1002.7`, `UPDATE_IGN_MODE_AND_SYNC_A0EF`, strong; interpretation from PR #1):
   - **NE1 selected (bit set):** below 500 rpm, on crank or sync faults, or with TEN.
   - While NE1 is selected, the custom interrupt `FFD2` counts the other crank signal (NE2 candidate). It must deliver more than 15 pulses per 18 crank edges (`CAL 8E16`/`8E17`), otherwise `6E.2` is latched and DTC 02 is set.
   - **NE2 selected (bit cleared):** only when synchronised, above 500 rpm and the NE2 check has passed.
   - This matches the Mazda codes 02 = NE2 and 04 = NE1: the "crank signal missing" check sets the code of whichever signal is selected.

### Period and speed

| Variable | Definition | Conf. |
|---|---|---|
| `ENGINE_PERIOD_CURRENT_E9` | `2 x (TCNT delta between A events)` = us per 120 deg crank; `FFFF` if no event for 98 ms; averaged above 2000 rpm | strong |
| `ENGINE_PERIOD_X3_MINUS_500_132` | `3 x E9 - 500` = one revolution minus 500 us = maximum injector pulse | confirmed |
| `ENGINE_SPEED_DE` | `20 480 000 / E9` = rpm x 1.024 (reciprocal table `A0DD` + variable-shift return trick at `A0D6`) | confirmed |
| rpm 8-bit forms | `DE x 8 >> 8` = 31.25 rpm / count; `GET_DE_NORMALIZED` = 14-point axis 500..7000 rpm | confirmed |
| `SYS_FLAGS_38` | rpm bands 2000..5500 in 500 rpm steps | confirmed |
| Engine stop | `CHECK_ENGINE_STOPPED_98E7`: no event for 12 x 131 ms (1.57 s) -> engine state reset, `ENGINE_FUEL_STATE_67 = 01` | confirmed |

## Vehicle speed

- TIC3 ISR (`af38`): rising edges are counted, and pulses closer than 750 ticks (1.5 ms) are rejected.
- The TOF ISR (`af09`) runs every 5 timer overflows, i.e. every 655 ms. It stores the sum of the last 3 window counts in `VSS_PULSES_3WIN_10A`.
- The speed flags `52` come from table `8134`. `52.0` at `0xCB` is a speed limiter that is only active for variant `5E.1`.
- The conversion to km/h is unknown (open).

## Switch inputs (`acad`, `ad2d`)

- **IC3 bits:** XOR-normalised with a variant-dependent mask (`FC/7C/BC/3C`) and debounced over 2 samples into `MODE_FLAGS_53`.
- **SWITCH_INPUTS_55** is built from:
  - PIA PA0..PA3;
  - PIA PB6 (inverted, bit 6);
  - `$1031.3` (inverted, bit 7 = TEN).
- **Idle detection:**
  - `57.4` (throttle closed): TPS compared with the learned closed value in KAM `$0003`.
  - `57.5`: idle switch, optionally cross-checked with `57.4`.
  - Idle-duration timers give `57.7`, `57.6` and `58.1`.
- **TPS learning** (`LEARN_IDLE_TPS_9EA7`):
  - Conditions: below 3000 rpm, idle switch closed, vehicle stopped, TPS stable.
  - The minimum of 128 averaged samples is stored in KAM `$0003`, clamped to `0x2F..0xBE`.
  - TEN resets the learned value to `CAL 8E10`.
- **Variant straps:** PIA PA5..PA7 give `VARIANT_CODE_STRAPS_5E`. `CAL 8030` gives `5D` (bit 6 = two O2 sensors) and `CAL 8031` gives `5C` (airflow scale variant).

## Open points

- Individual meaning of `MODE_FLAGS_53` bits (P/N, A/C, PS, electrical load ...) and `55.2/.3` (A/T signals?).
- AN2, AN4 and X0 have no identified function.
- AFM characteristic.
- Vehicle-speed scaling.
- Source of the `FFD2` auxiliary pulses.
