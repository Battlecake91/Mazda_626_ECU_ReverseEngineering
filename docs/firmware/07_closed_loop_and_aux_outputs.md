# 07 - O2 Closed Loop, Adaptation and Auxiliary Outputs

> Working documentation. Static firmware analysis. "Bank B/D/F" and "bank A/C/E" refer to the injector groups
> (chapter 4); which physical bank (front/rear) each one is has not been verified.

## O2 sensors (`af7a`, `afcd`, `b0ae`)

- Two sensors; the second one is used only if variant byte `5D.6` is set:
  - sensor 1: AN6 -> `0111` -> bank A/C/E;
  - sensor 2: AN5 -> `0112` -> bank B/D/F.
  - Scale is 4.9 mV/count. Thresholds are 0.45 V and 0.55 V.
- **Rich/lean state:** delayed through `LIB_STEP_LIMIT`. Delay limits come from `TBL 803F`: longer at idle (`0x10`) than off idle (6/8).
- **Activity monitor:** while the PRC solenoid is off, the code checks that each window contains both rich and lean excursions. If not, the "not switching" flags are set.

## Closed-loop feedback (`c52b` bank B/D/F -> `0154`; `c630` bank A/C/E -> `0158`)

- **Integrator:** 16 bit, `0x400` = 1.0. It is added into the per-bank fuel correction (chapter 4).
- **Step rate:** one step per crank revolution.
- **Step sizes:**
  - On a switch event, a proportional jump of `81FF` = `0x90`; otherwise an integral step of `81FD` = `0x10`.
  - Alternative step sets apply at closed throttle (`8201/8203`) and in a special warm state (`8205/8207`).
- **Clamps:** `820D = 0` .. `820B = 0x7F8`.
- **Ramp mode** during the O2 sensor check, up to `820F` = `0x668`.
- **Closed loop requires all of these:**
  - fuel state `0x80`;
  - warm-up enrichment `013C` <= `8209`;
  - no AFM fault;
  - sensor active and not faulty.
- **PRC interaction:**
  - When the PRC solenoid switches off, a rich step `8217` is added.
  - If the loop starts with the PRC solenoid on and the sensor reading rich, the integrator is preset to `8219`.

## Adaptive learning (`c808`/`c8fd` learn, `c9f2`/`ca6e` apply, `caea` gate)

- **Learning gate:** delay `0168` (`821B`) must have expired. Conditions:
  - both loops closed;
  - rpm and coolant conditions met;
  - PRC off;
  - no coolant, IAT or baro faults.
- **Sampling:** at each O2 switch the code accumulates `integrator >> 3` and `airflow >> 4`, for 10 samples (`821C`).
- **Keep-alive update:**
  - `KAM 0007` (bank B/D/F, `000B` bank A/C/E) moves by `(mean - 0x400) / 16`. It is clamped to `0x19..0xCC`, with `0x80` neutral.
  - `KAM 0009`/`000D` store the mean airflow at learn time.
  - Valid flags are in `KAM 0013`.
- **Applied correction:**
  - `015C/015D = 0x80 + (L - 0x80) x min(255, L_airflow x 256 / current airflow) / 256`. This is an additive (air-leak / offset type) correction, scaled by 1/airflow.
  - After each learn step the integrator is re-centred.

## O2 diagnosis (`b219`, `b29a` -> `DTC_FLAGS_O2_82`)

| Bit | Code | Condition |
|---|---|---|
| `82.0` | 15 | sensor on AN5 (`0112`, flags `5F`, bank B/D/F) activation timeout |
| `82.1` | 17 | sensor on AN5 not switching (feedback bank B/D/F) |
| `82.2` | 23 | sensor on AN6 (`0111`, flags `61`, bank A/C/E) activation timeout |
| `82.3` | 24 | sensor on AN6 not switching (feedback bank A/C/E) |

Verified chain: AN6 -> `0111` -> flags `61` -> `c630` -> `0158` -> bank A/C/E pulse width `012A`;
AN5 -> `0112` -> flags `5F` -> `c52b` -> `0154` -> bank B/D/F pulse width `012C`. With single-O2 variants
(`5D.6` clear) both loops use AN6.

The tests are enabled only without AFM or baro faults, in fuel state `0x80`, above the idle rpm threshold, off idle, and after delay `0123`.

## Canister purge (`ec17`, `ed4f`, `ed70`, `ed8a`, `INIT_10`)

- **Output:** `$1033.2`, low = on, driven by a 25-step software PWM in the RTI (about 102 ms period). Connector 2O, DTC 26.
- **Enable (`79.0`):**
  - engine warm;
  - not in long idle;
  - start delays expired;
  - after-start enrichment finished;
  - O2 feedback active.
- **Duty calculation:**
  1. 2D map `8BAE`/`8C08`: 11 load rows x 8 rpm columns, selected by `53.3`.
  2. Multiply by the baro factor `8BA8` (currently all 1.0).
  3. Multiply by the ramp-in `2CD3`.
  4. Reduce by `2CD4` when either O2 correction leaves the window `8B9F..8B9D`.
  5. Clamp with `8E31`.

## EGR position servo (`ee0a`, `efb5`, `ef1d`, `ef8c`, `INIT_11`)

- **Position sensor:** AN3 -> `2CC0`. The closed position `2CC3` is learned from 61 samples just after start. If it falls outside `0x0A..0xF3`, the default `0x24` is used.
- **Target:** `2CC9 = 2CC3 + MAP 8C6E/8CF4` (12 load x 11 rpm), multiplied by:
  - a coolant factor: 0 below `0x98`, ramping to 1.0 at `0xA0`;
  - a transient factor from TPS rate.
- **Target suppressed** at idle, while cranking, in the no-EGR variant (`5E.1`) and without `52.5`.
- **Servo:**
  - Position below target: drive the vacuum solenoid (PWM ch2, `$106D`, connector 3O, DTC 28).
  - Position above target: drive the vent solenoid (PWM ch1, `$106C`, connector 3P, DTC 29).
  - Gain, deadband and minimum come from `8E29`/`8E2D`.
  - Engine stopped: vent at 100 %.
- **Diagnosis:** two out-of-range samples at idle, or a stuck valve (error >= `0x33` for about 1.2 s without moving `0x1A`), set DTC 16.
- **Spark interaction:** while EGR is open, additive spark map `87EC/8872` is used (chapter 5).

## A/C relay (`f1e5`, `f11a`, `f14d`, `f157`)

- **Output:** PIA PB0, low = on (connector L). Request comes from the A/C switch on PIA PB6.
- **On/off delays:** `8D79-8D7E`.
- **Cuts:**
  - 3 s after start;
  - load cut;
  - 5.2 s after a tip-in in gear;
  - launch cut;
  - 67 s cut when the fan thermo sensor reports overheat.
- **Status flag** `7A.7` = A/C allowed/on. It is used by idle, fuel and purge.

## Cooling fans (`f38c`)

All three relays share the on-delay `8D89` and off-delay `8D8A`:

| Output | Polarity | Switched on by |
|---|---|---|
| `$1002.5` | low = on | high fan temperature `4B.0`, coolant or fan-sensor fault |
| `$1002.4` | high = on, DTC 67 | medium temperature `4B.1`, faults, A/C on |
| `$1002.6` | high = on | variant-dependent logic (`5E.4`) |

- In TEN mode the fans run when the engine is not in long idle. They are off while cranking.
- Assignment to connectors 2P / 3L / 3N is open.

## Fuel pressure regulator control solenoid (`f344`, `f382`)

- PIA PB4, low = on. Connector 3M, DTC 25.
- Turned on after a hot start (coolant `4A.6` and IAT `50.0` hot) for `8D78 x 2 s`, about 114 s; the timer is reloaded while cranking.
- It stays off in TEN mode and in variant `5E.1`.
- **Quirk:** the PIA init value `0x2F` leaves PB4 low, so the solenoid is on until the first `f344` call (about 33 ms).

## VRIS - variable resonance induction system (`UPDATE_VRIS_F161`, `ARM_VRIS_TIMER_F1D3`)

The ECU only drives the two VRIS **solenoid valves**. They switch vacuum to the shutter-valve actuators. Whether an
energised solenoid opens or closes its shutter valve depends on the vacuum plumbing and has to be checked on the engine.

| Solenoid | Output | Connector | Polarity | DTC (actuator test) |
|---|---|---|---|---|
| VRIS 1 | PIA PB2 (`$2401.2`) | 3J | low = energised | 41 (step 6) |
| VRIS 2 | PIA PB3 (`$2401.3`) | 3I (driver **not populated** on this ECU) | low = energised | 46 (step 7) |

At power-up both outputs are off: the PIA init value `0x2F` sets PB2/PB3 high.

### Logic (every 8.2 ms, slot 1)

1. **rpm band** = highest set bit of `RPM_BAND_FLAGS_41`. Thresholds are rpm8 values with hysteresis (`80BB-80C6`):

   | Band | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
   |---|---|---|---|---|---|---|---|
   | rpm | < 500 | 500-1875 | 1875-2688 | 2688-3250 | 3250-4250 | 4250-6250 | >= 6250 |

   The switch-off points are 94 rpm lower; for 500 rpm it is 188 rpm lower.
2. **Throttle row** = `+7` if `4F.6`, and another `+7` if `4F.7` is also set.
   - `4F.6` has threshold 0 (`CAL 8120`), so it is always set and row 0 is never used.
   - `4F.7` is set at TPS >= 133 counts above the learned closed position (`CAL 8122`, about 2.6 V, near full throttle), with a hysteresis of 6 counts.
3. `VRIS_MAP_VALUE_2CD9 = TBL_VRIS_STATE_8D8D[row x 7 + band]`.
4. state = (high nibble | low nibble) & 3. During the override window only the high nibble is used (see below).
5. `TBL_VRIS_PB_PATTERN_F1CF` = `0C 08 04 00` gives PB3:PB2:
   - state 0 = both off;
   - state 1 = VRIS 1 on;
   - state 2 = VRIS 2 on;
   - state 3 = both on.

### Resulting switching map (this calibration)

| Throttle | < 500 | 500-1875 | 1875-2688 | 2688-3250 | 3250-4250 | 4250-6250 | >= 6250 rpm |
|---|---|---|---|---|---|---|---|
| part load (< ~2.6 V above closed) | off | VRIS 1 | VRIS 1 | VRIS 1 | VRIS 1 | VRIS 1 | VRIS 1 |
| near full load (>= ~2.6 V above closed) | off | off | off | off | VRIS 1 | VRIS 1 + VRIS 2 | off |

Raw table `8D8D` (row 0 is unreachable):

```text
row 0: 00 10 10 10 10 10 10
row 1: 00 10 10 10 10 10 10
row 2: 00 00 00 00 10 30 00
```

What this means:
- At part load VRIS 1 is energised above 500 rpm. Only at near full load is the intake switched by rpm.
- The calibration requests VRIS 2 at full load between 4250 and 6250 rpm, although its driver is not fitted on this ECU. The data set is probably shared with variants that have VRIS 2.
- Above 6250 rpm at full load both solenoids are released. This is how the table reads; whether it is intended can not be told from the code.

### Override window

- `ARM_VRIS_TIMER_F1D3` (main loop) reloads `VRIS_OVERRIDE_TIMER_2CD8` with `CAL 8D87` (= 1) while switch input `53.0` is set.
- `UPDATE_VRIS_F161` decrements the timer.
- While the timer is non-zero, TPS >= 133 counts (`4F.1`, `CAL 8124`) and vehicle speed is below `52.4` (`CAL 813C`), only the high nibble of the table value is used.
- All low nibbles are 0 in this calibration, so the override has **no effect** here.

### Open points

- Polarity: does an energised solenoid open or close the shutter valve? Apply 12 V to 3J, or ground the PB2 driver, and watch the actuator.
- The physical meaning of switch input `53.0`.

## Other outputs

| Output | Function |
|---|---|
| PIA PB5 (`f511`, IC800:7) | Active low during injection cut (`7A.1`), cold engine or sensor faults, depending on `55.2/55.3`. Likely a signal to the A/T control unit (open). |
| PIA PB1, `$1002.2/.3` | Held off (spare outputs). |
| `$1002.1` | Set while rpm < 500. Fuel pump relay candidate (3T). |
| `$1033.3` / PWM ch3+4 | Diagnosis monitor output (chapter 8). |
