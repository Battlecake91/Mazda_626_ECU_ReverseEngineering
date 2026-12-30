# 06 - Idle Speed Control (ISC)

> Working documentation. Static firmware analysis.

## Actuator

- The IAC valve (connector 3Q, DTC 34) is driven from **PA3 / OC5** by the TOC5 ISR (`0x92BF` -> `eaf1`):
  - The period is `0x800` TCNT ticks (4.1 ms, about 244 Hz at 2 us).
  - The low (on) time is `IAC_DUTY_ONTIME_2C56` plus an 8-step triangular dither (table `EAE1`, ±`0x66`/`0xCC`).
  - The on time is clamped to `CAL 8E27 = 0x19A` .. `8E25 = 0x801` (about 20..100 %).
- In factory test mode the duty is fixed per switch input.

## Modes (`ISC_MODE_74`, `e485`)

| Bit | Mode | Condition |
|---|---|---|
| 7 | engine not running / cranking | `!42.1` |
| 6 | fixed mode (TEN) | `55.7` (TEN grounded): fixed air request `2C77`, integrator `0x400`, adaptation word `0x200` |
| 5 | idle feedback | idle confirmed `57.7` and `!42.0` |
| 4 | off-idle | otherwise |

## Target idle speed (`ea1f`, `eaab`, `e9fd`)

- Three coolant curves give the target; rpm = value x 8 / 1.024 (same scale as `ENGINE_SPEED_DE`):
  - `TBL 8B4E` (default, about 1797 rpm cold down to 656 rpm warm);
  - `8B56` (used with `58.7`);
  - `8B5E` (used with `58.6`, lower: about 1203 down to 625 rpm, probably "in Drive").
- Minimum targets while loads are active (`CAL 8A4D..8A58`, 4 x 3 table):
  - about 828 rpm with A/C;
  - about 656 / 703 / 852 rpm for other load switches, the latter when the PRC solenoid is on.
- `IDLE_TARGET_RPM_2CAA` is the filtered maximum of these, in the same units as `ENGINE_SPEED_DE`.

## Air request (`CALC_ISC_FLOW_REQUEST_AND_DUTY`, `dd00`, every 16 ms)

```text
2C60 = ((after-start 2C7A + hot-restart 2C7B + kicks 2C80) x 4 + base flow 2C71) x 2 + integrator 2C9A - (idle-entry 2C96 x 8 + 0x400)
2C5E = transient-compensated 2C60 + dashpot 2C91 x 8
request = 2C5E x IAT factor + (2 x KAM_ISC_LEARNED_FLOW_1C - 0x400) - overspeed 2C97 x 8 - coolant air offset 2C5A + rpm adder 2C5D x 16
2C58 = clamp(request, CAL 8A72) ; IAC_DUTY_ONTIME_2C56 = TBL 8A7E[2C58]   (valve linearisation, 22 x u16)
```

| Term | Source |
|---|---|
| Base flow `2C71` | `8B2E/8B3E/8B0E/8B1E[coolant]` (by `58.7/58.6`) x altitude factor `8E4B[baro B7]` |
| After-start `2C7A` | `8ABC/8AC4[coolant]`, decays by `8ACC[coolant at start]` |
| Hot restart `2C7B` | `8ADC[IAT]`, decays by `8AE5[IAT at start]` |
| Steady load adders `2C81` | one 288-byte table `88F6-8A15` (3 groups x 6 rows x 16 columns), indexed by the combination of the load switches |
| Kicks `2C86..2C90` | edge-triggered on load-switch changes, decayed in `e485` |
| Dashpot `2C91` | `(TPS - learned closed TPS - 8B6E[rpm]) x gain (8AD4[coolant] x 8B75[rpm])`, peak-held and decayed |
| Coolant air offset `2C5A` | `8AEE/8AFE[coolant]` |
| Overspeed reduction `2C97` | `8B91[rpm - target]` |

## Feedback and adaptation (`UPDATE_ISC_FEEDBACK_AND_LEARNING`, `e6cb`, every 262 ms)

- **Integrator `2C9A`:**
  - It moves by `TBL 8AAA[|error|]` towards the target. It is blocked while the output is saturated.
  - Floor is `8AB4[coolant] >> 5`, cap is `8A6F x 8 = 0x600`.
  - It relaxes to `0x400` while feedback is off.
- **Adaptation:** after `8A59` consecutive stable idle calls, 64 integrator samples are averaged. The learning conditions are:
  - feedback active;
  - both O2 loops closed;
  - PRC off;
  - no loads;
  - no sensor faults.

  The average updates `KAM_ISC_LEARNED_FLOW_1C`, limited to `0x1D2..0x28B` and stored with its complement in `$1A`. Persistent flag `$0F.0` is set, and the integrator is re-centred.
- **Probable firmware bug at `0xE9BA`:** the cap uses `LDX $00` instead of `LDX $24`, so on overflow the integrator gets the keep-alive magic `0x5AA5` for one cycle.

## Open points

- Exact meaning of `58.6`/`58.7` (P/N vs D) and of the individual load switches in `MODE_FLAGS_53`.
- Physical model behind the transient compensation `2C62..2C6F`.
