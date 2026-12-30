# 04 - Fuel Injection

> Working documentation. Static firmware analysis. Pulse widths are in TCNT/PTM ticks (2 us, strong).

## Overview

```text
ENGINE_LOAD_BD --be1f--> INJ_PW_BASE_134 = BD x (1 + k/256) x f(CAL 81DE)           k by variant 5C
                               |
        c143: FUEL_CORR_TOTAL per bank (0x1000 = 1.0)  -> 0136 (B/D/F), 0138 (A/C/E)
                               |
   eff = 134 x corr / 4096 ; >= CAL 81E1 (450) ; + INJ_DEAD_TIME_128 ; <= 0132 (3 x E9 - 500)
                               |
          INJ_PW_FINAL_BDF_12C (B/D/F)          INJ_PW_FINAL_ACE_12A (A/C/E)
                               |
 TIC1 ISR -> UPDATE_INJ_PHASE_AND_DISPATCH b4f2 -> DISPATCH_INJ_FOR_REL_PHASE b629 (one channel)
                                               -> DISPATCH_ALL_INJ_CHANNELS b6dd (all six)
 RTI ISR  -> UPDATE_CRANK_SPLIT_PULSES_RTI b792 (cranking chunks)
 main     -> async all-injector pulses bae1 / bf2b / bfdf / c044 -> SCHEDULE_ALL_INJECTOR_TIMERS c11f
                               |
 SCHEDULE_INJ_CH_A..F b84d..ba22 -> HC11 OC4/OC3/OC2 (A/C/E) | IC7 PTM T1/T2/T3 (B/D/F)
```

## Pulse width (`be1f`) and dead time (`bf0c`)

- `INJ_PW_BASE_134 = LIB_MUL_X_BY_FACTOR(BD + BD x k >> 8, CAL 81DE)`:
  - `k` is `0x7F`, `0x32` or `0x9A`, selected by variant `5C`;
  - the factor is `(A + 384) / 512`, so `0x80` = 1.0.
- Per bank: `eff = base x corr >> 12`. The result is clamped to at least `CAL 81E1` (`0x1C2` = 0.9 ms), dead time `0128` is added, and it is then clamped to at most `0132` (one revolution minus 500 us).
- Dead time: `INJ_DEAD_TIME_128 = TBL 82A2[(clamp(B8, 0x43..0xD3) - 0x43) / 16] x 8`.
  - The table has 10 points: `FF E1 8B 66 4D 3D 2F 28 20 1A`, i.e. about 4 ms down to 0.4 ms, falling as battery voltage rises.
  - During cranking the battery value is re-sampled every RTI tick.

## Fuel correction (`c143`), one value per bank

```text
corr = 32 x (0x20 + ACCEL_145 + RPM_14B + WARMUP_13A) + 32 x BANK_TRIM(0152|0151) + 8 x O2_LEARN(015C|015D)
     + AFTERSTART_13F + O2_FB(0154|0158) + EVENT_14F + LOADSW_14C - 32 x DECEL_148         clamp 0 .. CAL 81EE
```

The neutral value is `0x1000`.

| Term | Writer | Source |
|---|---|---|
| Warm-up `013A` | `c22e`, `c203` | `TBL 82AC/82B5/82BE[BD]` x gain from 2D maps `833C`/`837E` (coolant x coolant-at-start) |
| After-start `013F` | `c270`, `c2bd` | initial value from `82C7/82CF[coolant]` (or `8332/8336` by IAT on hot restart); decays every 720 deg by `82D7/82DF[coolant at start]` |
| Acceleration `0145` | `c2eb` | load rise `C7` scaled by `82EF[coolant]` + cold gain `0146` (`82FF`) |
| Deceleration `0148` | `c362` | load fall `C8` x `82F7[coolant]` |
| Rpm enrichment `014B` | `c39d` | `8307[rpm]` (fuel state 0x20) |
| Load-switch step `014C` | `c3d8`, `c412` | step `824B x 32` when `7A.7` (A/C) or `53.5` turns on; decays by `824C` |
| Event enrichment `014F` | `c42f` | on rising edge of `58.6`: `82E7[coolant] >> 3`; decays by `81F7` |
| Bank trims `0151/0152` | `c47f` | `8314`/`8322[rpm]` or map `83C0[rpm][BD]` (fuel states 0x02/0x40) |
| O2 feedback `0154/0158` | `c52b`/`c630` | chapter 7 |
| O2 adaptive `015C/015D` | `c9f2`/`ca6e` | chapter 7 |

## Fuel state machine (`ENGINE_FUEL_STATE_67`, `bb7e`)

| Value | State |
|---|---|
| `0x01` | start / cranking (also forced after a stall) |
| `0x02` | fuel cut: over-rev (`3F.0`, rev limit `REV_LIMIT_RPM_FF` = 7500 rpm warm / 5500 rpm cold or with a coolant fault) |
| `0x08` | fuel cut: vehicle speed limiter (variant dependent) |
| `0x10` | decel fuel cut. Thresholds `FB..FE` depend on coolant (`81BE..81D6`, about 1600..3500 rpm); needs closed throttle and the post-start delay to have expired |
| `0x20` / `0x40` | open-loop states (enable rpm enrichment / bank trims) |
| `0x80` | normal running; O2 closed loop allowed |

## Sequential injection (`b4f2`, TIC1 ISR)

- Reference phase `016E`:
  - sync lost: `CAL 81E3` = 3;
  - start: `CAL 824A` = 1;
  - running: `81E4..81EB` (3 or 5), chosen by `ba72`.
- `rel = (E0 - 016E) mod 12`. Every even `rel` fires one channel, `k = rel / 2`:

| rel | Channel | Timer | Pulse width |
|---|---|---|---|
| 0 | A | HC11 OC4 / PA4 | `012A` |
| 2 | B | PTM T1 / O1 | `012C` |
| 4 | C | HC11 OC3 / PA5 | `012A` |
| 6 | D | PTM T2 / O2 | `012C` |
| 8 | E | HC11 OC2 / PA6 | `012A` |
| 10 | F | PTM T3 / O3 | `012C` |

- The channels fire in the order A..F, 120 deg crank apart, alternating between the two banks. That fits a V6 with firing order 1-2-3-4-5-6 and the odd cylinders on one bank.
- Missed phases are caught up in a loop.
- **Injection is suppressed** (the phase pointer is still tracked) when any of these holds:
  - fuel state is `02`, `08` or `10`;
  - flood clear: start with throttle wide open (`4F.3`);
  - factory test mode;
  - crank/cam signal faults.
- **Bank-wise cut** (`bd7c`): flags `69.3`/`69.5` with timers `018C`/`018D` (`CAL 8244/8245`) skip one bank. The purpose is unclear (working: diagnostic cut).

## Simultaneous and cranking injection

1. **Sync lost (code 03):** `DISPATCH_ALL_INJ_CHANNELS` fires all six channels once per cycle, when `E0 == 81E3`.
2. **Cranking:**
   - The number of start events comes from `TBL 825E[coolant / 32]` (12, 6, 5, 5, 3, 3, 3, 3). Injection stays sequential but uses the cranking width `0126`.
   - `0126` = `TBL_CRANK_PW_BY_ECT_824E` (u16: 42000, 33750, 16250, 8750, 5000, 3000, 2000, 2000 half-widths) x `f(CC)^2`. After 12 events it is multiplied by `CAL 823F` (x0.59).
   - **Direct mode** (`69.1` = 1): one pulse of `2 x 0126 + 0128`.
   - **Split mode** (`69.1` = 0): `b792` issues chunks of up to `CAL 823B` = 2000 every `CAL 823D` = 3 RTI ticks.
3. **Asynchronous all-injector pulses** (`SCHEDULE_ALL_INJECTOR_TIMERS c11f`, A..F in turn, no dead time added):

| Source | Trigger | Width |
|---|---|---|
| `bae1` | prime pulse request (`6B.6`, rising edge of `58.5`) | `CAL 8239` = `0x08CA` |
| `bfdf` | start prime, delayed `CAL 8238` after starter on | `0199 x 64` (`8266[coolant] x 2`) |
| `bf2b` | throttle opening from idle (`57.7` falling) | in decel cut: fuel-cut recovery `0192 x 32` (`8286`/`828C`); otherwise `CAL 8249 x 32` |
| `c044` | fast throttle opening (`D4`/`D5` vs `8222..822E`) | acceleration formula, hold-off `8294[rpm]` |

## Timer programming (`SCHEDULE_INJ_CH_A..F`)

- A width below `0x000F` means no pulse.
- **Pulse merging:** if the channel is still open in the same mode, the new end time is `now + remaining + D` (saturating). Sequential and async pulses therefore add up.
- **HC11 channels A/C/E:**
  - The pin is idle high (TCTL1 = `FF`).
  - Start: clear OLx and set `TOCx = TCNT + 6`, so the pin goes **low** (injector on).
  - End: set OLx and add the width to `TOCx`, so the pin goes high.
  - The end times are kept in `0183`/`0185`/`0187`.
- **PTM channels B/D/F:**
  - All three timers are in 16-bit single-shot mode with output enabled and external clock (E/4 = 2 us).
  - Writing the latch (`$2002`/`$2004`/`$2006`) starts a pulse of `D + 1` clocks.
  - "Still running" is checked with the status bits and the counter read-back.
- **Record tables:** `INJ_PHASE_CHANNEL_TABLE_B5FF` and `INJ_ALL_CHANNEL_TABLE_B6B3` hold 6 records of 7 bytes: 5 mask bytes for flags `65`/`66`/`63`, then the handler address. `INJ_CRANK_SPLIT_TABLE_B762` holds 6 records of 8 bytes.

## Channel to connector mapping (working hypothesis)

The firmware side is proven:
- A = OC4/PA4, C = OC3/PA5, E = OC2/PA6, all to IC700;
- B, D, F = PTM O1, O2, O3, all to IC701.

The connector side is not. If SE074 maps inputs 4/5/6 to outputs 13/12/11:

| Channel | SE074 in | Driver | Connector |
|---|---|---|---|
| A | IC700:4 | T711 | 3U |
| B | IC701:4 | T721 | 3V |
| C | IC700:5 | T731 | 3W |
| D | IC701:5 | T741 | 3X |
| E | IC700:6 | T751 | 3Y |
| F | IC701:6 | T761 | 3Z |

In that case the firing sequence A..F walks 3U..3Z in order. If SE074 maps 4 to 11 instead, A swaps with E and B swaps with F. A continuity check from PA4 to IC700 to the driver transistors settles it. Which cylinder is phase 0 depends on the cam signal position and also needs a scope.

## Open points

- PTM output polarity in single-shot mode compared with the active-low OC channels (SE074 pin 7 may select it).
- The meaning of the bank-wise cut `bd7c`.
- Physical units of `ENGINE_LOAD_BD`.
