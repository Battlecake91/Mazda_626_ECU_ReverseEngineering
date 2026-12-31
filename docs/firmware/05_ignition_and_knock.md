# 05 - Ignition Timing, Dwell and Knock Control

> Working documentation. Static firmware analysis.

## Output

- IGT is **PA7 / OC1** (`MCU_TOC1_1016`, OC1D bit7). PA7 low = dwell (coil charging); the rising edge = spark.
- The TOC1 ISR (`0x92CE`), and the TIC1 ISR when the OC1 flag is pending, branch on the PA7 level:
  - PA7 low -> `d7f6` schedules the spark edge at `SPARK_TIME_ABS_2C44`.
  - PA7 high (spark just fired) -> knock evaluation (`d9e8`), next advance / dwell start (`d888`), noise window (`d9a1`), knock window arming (`d908`).
- Connector pin (G or 3G) is not proven. A second custom compare (`$1054`, `$1050` bits 2/3) is loaded with spark-related times and gates the knock measurement window.

## Spark mode (`ccc1`, `SPARK_MODE_6F`)

| Mode | Condition | Advance |
|---|---|---|
| 1 | cranking, AFM fault (`7C.7`), or ignition stall timeout | fixed at reference event B (`CAL 8E22` = `0x49`) |
| 2 | only if `CAL 847C` != 0 (it is 0 in this ROM) | fixed `847D` |
| 4 | idle (throttle closed `57.7`) | idle tables |
| 8 | otherwise | main map |

## Advance chain (`cd2c`, `d888`)

```text
mode 4: base = 2C12 (idle base) + 2C0B (coolant) + 2C14 (after-start) + 2C0F (idle-speed feedback) - 0xAB
mode 8: base = 2C13 (main map)  + 2C0B + 2C14 + 2C0C (EGR map) + 2C0D (alt. reference) - 2C15 (IAT retard) - 0xAB
2C04 = (2C04 + base) / 2                                     (smoothing)
mode 4: 2C00 = 2C04 + max(load-switch advance steps) - max(fuel-cut recovery, load-switch retards)
mode 8: 2C00 = 2C04 - max(2C11 accel, 2C29 surge, 2C0E shift, 2C10 fuel-cut recovery)
spark ISR: 2C01 = clamp(2C00 - KNOCK_RETARD_2C05, min CAL 8498 = 0x11, max 2C0A (<= CAL 8497 = 0xF7)); 2C02 = 2C01
```

**Units (strong):**
- `d424` computes the spark delay after event B as `SPARK_DELAY_FROM_B_2C3D = ((0x49 - 2C02) x F9 >> 8) >> 1` (us), minus a latency term.
- `F9` is `E9` plus an acceleration prediction, i.e. the period of 120 deg crank. So one advance count is **120/512 = 0.234 deg crank**.
- Event B is 60 deg after event A. The delay from A is `F9/2 + (0x49 - adv) x F9/512`.
- `0x49` means "spark at event B". Larger values mean more advance.
- If event B is at 10 deg BTDC (usual Mazda base timing; check with a timing light), then:
  - main map 34..239 = about 1..49 deg BTDC;
  - limits `0x11`/`0xF7` = -2..50 deg BTDC.
- **Alternative TDC offset (PR #1, Pavel Hrolovich):** deg BTDC = (v - 43) x 0.234, which puts event B at about 7 deg BTDC.
  - It uses the same equation as above: spark = event A + (329 - v) x T/512, as at `d4de-d501`.
  - It is supported by the fixed-timing constant `0x847D` = 86, which gives exactly 10.1 deg BTDC under this offset. That byte is unused in this image (`0x847C` = 0).
  - The two offsets differ by about 3 deg. A timing-light check at a known spark value decides.

| Term | Function | Table(s) | Meaning | Conf. |
|---|---|---|---|---|
| `2C13` | `ce33` | `MAP 8644` (15 load x 14 rpm), or `8718` when octane flag `71.3` | main spark map / low-octane map | strong |
| `2C12` | `ce5d` | `84CC/84D9/84E6/84F3` (13 points, 500..2000 rpm) | idle base advance | strong |
| `2C0B` | `d09a` | `858E/8599[coolant]` or 2D `85A6/85F5` (coolant x rpm) | cold advance (neutral `0x2B`) | strong |
| `2C14` | `d0ea` | `84A7/84A8`, timer `84A9` | after-start advance | strong |
| `2C0F` | `d033` | gains `8482/8483`, clamps `847E/8480` | idle speed stabilisation via spark (rpm error vs `IDLE_TARGET_RPM_2CAA`) | strong |
| `2C0C` | `d122` | `MAP 87EC/8872` (12 load x 11 rpm) | additive advance while EGR is open | working |
| `2C0D` | `d164` | `8552[rpm]` | timing correction while NE1 is selected (`6E.0`) | working |
| `2C15` | `ce1b` | `8583[IAT]` | hot intake air retard | strong |
| `2C11` | `cecc`, `ceae` | `8500/850A/8514/851E` (by elapsed events) | acceleration retard | strong |
| `2C29` | `cf14`, `d3a9` | limit `8544[rpm]` | tip-in surge retard from the period history `2C34` | strong |
| `2C0E` | `d358`, `d177` | `84A4/84A5/84A6` | torque-reduction retard on `58.4` (A/T shift signal candidate) | working |
| `2C10` | `d197` | `848B..8490` | retard after fuel cut ends | strong |
| `2C16..2C1B` | `d1df` | `84AE..84CA` | timed steps when load switches `53.1/53.4/53.5` change | strong |

## Dwell (`cbfc`, `cc40`, `cc5d`)

- `DWELL_VS_BATTERY_2C42 = TBL 8E53[B8]` (11 points, `C0` down to `4E`): dwell falls as the voltage rises.
- `2C3F` (dwell time):
  - cranking: `min(E9 x 8E1D / 256, 8E20 << 6)`;
  - low rpm: `E9 / 16 + 2C42 - 8E1F x 8`;
  - running: `min(EF x 8E1C / 256, 2C42)`.
- Dwell starts at `2C54 + (F9 - 2C3F) / 2`, i.e. relative to the last spark.

## Scheduling state machine (`IGN_STATE_2C3A`)

- `FF` = fixed reference: dwell starts on event A and the spark fires exactly on event B. Used for the first `CAL 8E1B` = 2 sparks after start or resync, while the period is unstable, and in mode 1.
- `01/04/05/08` = spark scheduled from event A.
- `12..17` = late spark scheduled from event B.
- Stall: `cc87` counts `2C46` down, and every event A reloads it from `8E1E`. When it reaches 0, PA7 is forced high (coil off) and the mode is set to 1.

## Knock control (`d888-dbc6`)

- **Threshold device:**
  - The SPI sends one inverted level byte (`2C52`) and is latched with a PD5 strobe.
  - The noise reference `2C51` tracks up or down by `CAL 8494` per cycle.
  - Threshold `2C50 = TBL 856E[rpm] x 2C51 / 4 + 849E` (gain about 4.3..5.3).
- **Measurement:**
  - The custom compare `$1054` and gate `$1050` open a window after the spark: delay = `F9 x 0x95 >> 9`, limited by `849B`.
  - The custom pulse counter `$1075` (control `$1073`) counts threshold crossings: the knock-window count goes to `2C49`, the noise-window count to `2C4A`.
- **Retard `2C05`:**
  - +4 (`849A`) per knocking cycle (count > `8499` = 2), up to `2C4F = TBL 8528[rpm]` (1 at low rpm, then 0x1A).
  - Hold for 240 events, then recover by 1 (`8493`).
  - Disabled outside the enable conditions (load/rpm flags).
- **Knock interface fault (DTC 05):** `2C05` is forced to its maximum, and the low-octane map is selected.
- **Octane adaptation:**
  - Heavy or repeated knock (retard >= `84A0`, or the accumulated `2C07` >= `84A1` within the window `849F`) sets `71.3`/`71.4`.
  - This switches the base map from `8644` to `8718`, which is identical except for more retard in the high-load rows.
  - It reverts on an edge of `49.7` or after timer `84A3`.

## Open points

- Crank angle of events A/B, needed for absolute degrees.
- IGT connector pin.
- Exact role of `$1031.1` and `$1054`.
- Meaning of `58.4` and of the `2C0C` enable (EGR).
