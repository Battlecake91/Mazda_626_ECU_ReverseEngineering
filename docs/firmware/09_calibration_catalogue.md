# 09 - Calibration Catalogue (`0x8000-0x8E5D`)

> Working documentation. Generated from static analysis: every code reference into the calibration area was traced to
> its lookup routine. All values were read from `firmware/ECU_079753-1815.bin`. Symbol names match
> `ghidra/symbols/30_calibration.tsv`.

Common scalings used below:

| Quantity | Scaling | Conf. |
|---|---|---|
| Engine speed `DE` | rpm x 1.024; 8-bit forms 31.25 rpm/count; standard rpm axis = 14 points 500..7000 rpm | confirmed |
| Spark advance | 0.234 deg crank/count, `0x49` = spark at event B; deg BTDC = 10 + (v - 73) x 0.234 (**10 deg BTDC for event B is an assumption**). Alternative from PR #1: (v - 43) x 0.234 | strong (step) / working (offset) |
| Injector times | 2 us/tick | strong |
| Coolant / IAT | NTC index 0 = cold .. FF = hot. Proposed in PR #1 (from the KF11 image): deg C = value x 0.625 - 40, so the 8-point axis 0..224 = -40..100 deg C in 20 deg C steps | strong (index) / working (deg C) |
| Load `BD` | raw air charge per 120 deg; map rows step 0x100 | strong |
| Timers | RTI 4.096 ms; main slice 8.192 ms; slots 16 ms .. 2.1 s | confirmed |

The checksum: the 16-bit word sum over `0x8000-0xFFFF` must stay `0xAA55`. It is checked only by the factory ROM test. If you change any value, re-balance one of the unused words (`0xFFBE` = `FA63` sits unreferenced between the code and the vectors; `0x8005-0x8008` are unreferenced too).

## Part 1: KL05 (KL05_C) calibration catalogue, part 1: ROM 0x8000-0x86FF (+ base spark map to 0x8715)

Static analysis of firmware/ECU_079753-1815.bin (CPU address = file offset + 0x8000). Every code reference from
the code cross-reference list into 0x8000-0x86FF is covered (379 referenced addresses; 406 TSV lines incl. table headers
and elements reached only by indexed addressing). Names: ghidra/symbols/30_calibration.tsv.
Confidence tags: confirmed / strong / working / unknown (as in the project convention). All values are decimal unless written 0x...

### 1. Table formats and lookup routines

**No header-type 1D tables in this range.** None of the tables in 0x8000-0x86FF is read through LIB_AXIS_NORMALIZE (fe23) or
LIB_TABLE1D_U8_HDR (fe47). Those routines expect a 3-byte header [max, min, scale] at X-3; the input is clamped to min..max,
then index:fraction = (in - min) * scale, so breakpoint k = min + k*256/scale. The NTC table 9E22 (header 9E1F) is an example
outside this range. Here the axis is always built in code before the call, using the routines below.

| Routine | Table layout | Axis / index |
|---|---|---|
| LIB_INTERP1D_U8 fe4a | plain u8[n], no header | A = index, B = fraction/256; result = X[i] + (X[i+1]-X[i])*B/256. With B = 0 only X[i] is read, so a clamped index never reads past the last point. |
| GET_DE_NORMALIZED fe6f + LIB_INTERP1D_U8 | u8[14] | D = (clamp(ENGINE_SPEED_DE, 0x200..0x1C00) - 0x200)/2, so index i = 500*(i+1) rpm: **500, 1000 ... 7000 rpm** (14 points) |
| LIB_INTERP1D_U8_STEP32 fe63 | u8[8] | A clamped to 0xE0, D = A*8, so 8 points at input 0, 32, ..., 224. Used on COOLANT_TEMP_B1 (coolant code 0 = cold .. FF = hot, no degC scale known) |
| LIB_INTERP1D_U16_BY_COOLANT_B1 fe83 / LIB_INTERP1D_U16 fe8f | u16[8] big-endian | same coolant axis 0..224 step 32 (824E crank PW) |
| direct index (LDX #tbl; ABX; LDAA 0,X) | u8[n] | integer band index, no interpolation (e.g. 8194.. filter coefficients, 825E, 8500.., 8536, 856E) |
| "stretched" coolant / IAT axis (d09a-d0a8, ce29) | u8[11] | x = T*8 if T <= 0xC0, else (2T - 0xC0)*8, giving breakpoints 0, 32, 64, 96, 128, 160, 192, 208, 224, 240, (256) in code units (finer at the hot end) |

**2D maps, LIB_INTERP2D_U8 fee3 (decoded from fee3-ff3d):**
- Header 2 bytes directly before the data: `[X-2] = number of rows - 1`, `[X-1] = number of columns - 1`.
- Data is row-major: (hdr0+1) rows of (hdr1+1) bytes. Element (r, c) is at X + r*(hdr1+1) + c.
- Inputs: the **row** index:fraction is passed in D (A = row index, B = fraction). The **column** index:fraction is passed in
  RAM $30:$31. Each index is clamped to its header maximum, with the fraction forced to 0 when clamped.
- The routine interpolates along the column inside row r and inside row r+1 (both via LIB_INTERP1D_U8), then interpolates
  between the two results with the row fraction (8.8 fixed point, LIB_MUL_X16_A8_SHR8). Result in A.
- At the last row, row r+1 is still read (past the map end) but is weighted by 0, so it has no effect.
- Callers in this range: 833C / 837E (8x8, rows = COOLANT_TEMP_AT_START_B4*8, cols = COOLANT_TEMP_B1*8), 83C0 (13x14, rows = high byte
  of ENGINE_LOAD_BD-0x400, cols = GET_DE rpm), 85A6 / 85F5 (11x7, rows = stretched coolant, cols = (clamp(DE,0x400..0x1C00)-0x400)>>2 =
  1000..7000 rpm), 8644 (15x14, rows = high byte of BD-0x200, cols = GET_DE rpm). All headers match their callers.
- Example: 8642/8643 = [14, 13], so 15 load rows x 14 rpm columns = 210 bytes, 0x8644-0x8715. The knock-fallback map header
  follows at 8716/8717 and its data at 8718 (catalogued in part 2).

**Threshold / flag records (no interpolation):**
- *Inline (thr, hyst) pairs* (8070-80C6, 80FF-8125): code reads thr with CMPB/LDAB. A flag is set when x >= thr and cleared when
  x < thr - hyst.
- *LIB_HYST_THRESHOLD_BITS fd21 records* (80C7, 80D7, 80E7, 8126, 812E, 8134): n consecutive (thr, hyst) pairs. Pair k drives bit
  (1<<k) of the destination flag byte with the same set/clear rule.
- *LIB_STEP_LIMIT ff3e debounce pairs [X0, X1]* (8034, 803F table): an asymmetric integrator. X0+1 samples of input=1 are needed
  to switch on, X1+1 samples of input=0 to switch off.

### 2. Units used throughout

- 8-bit rpm = ENGINE_SPEED_DE>>5 = **31.25 rpm/count**. DE = rpm x 1.024. E9 = us per 120 deg crank (rpm = 20e6/E9).
  TCNT/PTM injector ticks = 2 us. RTI = 4.096 ms. Main-loop tick = 8.192 ms.
- Fuel correction sum (CALC_TOTAL_FUEL_CORRECTIONS c143) uses 0x1000 = 1.0. Warm-up, accel, decel, rpm and trim terms enter x32, so
  1 count = 0.78 %. Bank trims are neutral at 0x20. After-start, event and load-switch terms enter x1 (1/4096).
  O2 feedback: 1/4096 units, neutral 0x400.
- **Spark advance:** delay after crank event B = ((0x49 - adv) * F9 >> 8) >> 1 us, with F9 = predicted 120 deg period. So
  **1 count = 120/512 = 0.234 deg crank**, and adv = 73 (0x49) fires on event B.
  **Assumption (working):** event B = 10 deg BTDC base timing, which gives **deg BTDC = 10 + (v - 73) x 0.234**.
  Correction tables are deltas: delta deg = (v - neutral) x 0.234. Neutral is 43 for 2C0B (coolant) and 128 for 2C0D/2C0F.
  Retard tables are plain counts.
- Load ENGINE_LOAD_BD: air charge per intake (16-bit). No physical unit is known, so axes are given as raw BD values.
  Battery voltage B8, coolant B1 and IAT B5 are given as raw codes.

### 3. Unreferenced bytes / gaps (summary)

| Range | Bytes | Assessment |
|---|---|---|
| 0x8000-0x8004 | 3F x5 | SWI fill. 0x8000 is the start of the ROM word checksum (FACTORY_TEST_MODE fa61 sums 0x8000-0xFFFF; it must be 0xAA55, and the image gives exactly 0xAA55) |
| 0x8005-0x8006 | 97 00 | never read, meaning unknown |
| 0x8007-0x8009 | 92 03 31 | build date, BCD yy mm dd = 1992-03-31 (not read by code) |
| 0x800A-0x800F | "KL05_C" | ROM ID string, not read by code |
| 0x8010-0x802F | 3F x32 | padding |
| 0x8330-0x8331 | 01 03 | unused. The 14-point table 8322 clamps at index 13 with fraction 0, and 8332 has no header. Looks like a calibration remnant, not padding |

Every other byte of 0x8030-0x8715 belongs to a catalogued item: read directly, through indexed addressing or record
strides, or as the low byte of a 16-bit constant. The tables are packed back-to-back with no fill.

### 4. Things switched off / notable in this calibration

- 847C = 0: fixed-spark mode 2 is disabled.
- 84CB = 0xFF: the advance upper limit is always the constant 8497 = 247.
- 84A0 = 0xFE: the low-octane map switch on retard level can never trigger (max retard 26). Only the severity sum 84A1 = 85 can trigger it.
- 8211 = 0 and 8213/8215 = 0x400/0x400: the O2 integrator snapshot/restore is effectively disabled.
- 8105 = 0xFF: flag 4D.02 is never set. 8120 = 0: flag 4F.40 is always set.
- 8307 (rpm enrichment) is flat at 5. 8286 (fuel-cut recovery pulse vs rpm) is flat at 31.
- 850A / 851E (cold accel-retard tables) are all zero.
- 858E and 8599 are identical.

---

## Part P1: 0x8000-0x80FE (header, configuration, idle/O2/airflow scalars, rpm and coolant threshold records)

#### ROM_CHECKSUM_START_8000 / ROM header — 0x8000-0x802F (48 bytes)
- Type: header block (not a calibration table).
- 0x8000: start of the ROM checksum. FACTORY_TEST_MODE_F9BD@fa61 adds up all 16-bit words from 0x8000 to 0xFFFF. The sum must be 0xAA55, otherwise it sets MIL (PORTD.1) and writes IAC duty 0x4E20. I summed the image: it gives exactly 0xAA55 (confirmed).
- 0x8000-0x8004 = 3F (SWI fill). 0x8005-0x8006 = `97 00` (unknown), 0x8007-0x8009 = build date `92 03 31` (BCD). None of it is read by code.
- 0x800A-0x800F = ASCII "KL05_C" (ROM ID string, not read by code).
- 0x8010-0x802F = 0x3F fill (32 bytes of padding).

| addr | bytes | meaning |
|---|---|---|
| 8000-8004 | 3F 3F 3F 3F 3F | fill |
| 8005-8006 | 97 00 | unreferenced, unknown |
| 8007-8009 | 92 03 31 | build date 1992-03-31 (BCD) |
| 800A-800F | 4B 4C 30 35 5F 43 | "KL05_C" |
| 8010-802F | 3F x32 | padding |

#### Configuration switches — 0x8030-0x8033 (4 bytes)
- Type: u8 scalars / option flags.
- Used by: INIT_05@978d, INIT_VARIANT_CONFIG_FROM_STRAPS@aeb7/aebe (every 65 ms), UPDATE_IGN_MODE_AND_SYNC_A0EF@a101, UPDATE_ENGINE_SYNC_AND_PHASE_A19D@a1d0/a225, UPDATE_IDLE_AND_SWITCH_STATE_FLAGS@ad4d.

| addr | name | hex | dec | meaning |
|---|---|---|---|---|
| 8030 | CAL_VARIANT_CONFIG_8030 | 41 | 65 | -> VARIANT_CONFIG_5D: .01 ADC2 used as switch input (fan / idle logic), .40 second O2 sensor present (ADC buffer 5) [confirmed] |
| 8031 | CAL_VARIANT_SCALE_SEL_8031 | 01 | 1 | -> VARIANT_SCALE_SEL_5C = .01 (1/2/other -> bit0/1/2): selects the airflow / air-charge / PW scale constants [confirmed] |
| 8032 | CAL_SYNC_FALLBACK_SEL_8032 | 00 | 0 | 0 = cam/crank sync fallback logic and DTCs 7C.04/7C.40 active; non-zero disables them [confirmed] |
| 8033 | CAL_TPS_IDLE_CHECK_ENABLE_8033 | 01 | 1 | non-zero = idle state 57.20 needs idle switch AND TPS closed 57.10 [confirmed] |

#### CAL_IDLE_SW_DEBOUNCE_8034 — 0x8034-0x8035 (2 bytes)
- Type: LIB_STEP_LIMIT parameter pair [X0, X1] (u8).
- LIB_STEP_LIMIT (ff3e) is an asymmetric debounce integrator. A = counter, $30 = raw input, $31 = current debounced state. In state 0 the counter counts up from ~X0. After X0+1 consecutive "input=1" samples it reaches 0, the state goes to 1 and A = X1. In state 1 it counts down. After X1+1 "input=0" samples it goes negative, the state goes to 0 and A = ~X0.
- Input: idle switch SWITCH_INPUTS_55.02. Output: ENGINE_STALL_IDLE_FLAGS_3D.01 (debounced idle switch for TPS learning). Counter IDLE_SWITCH_DEBOUNCE_DC. Rate 8.2 ms (main tick).
- Meaning: idle switch on-delay 128 samples (1.05 s), off-delay 1 sample [confirmed].
- Used by: LEARN_IDLE_TPS_9EA7@9eb9; INIT_05@9834 (DC = 8035).

| addr | name | hex | dec | physical |
|---|---|---|---|---|
| 8034 | X0 (on-delay - 1) | 7F | 127 | 128 x 8.2 ms = 1.05 s |
| 8035 | X1 (off-delay - 1) | 00 | 0 | 1 sample = 8.2 ms |

#### Throttle closed detection and idle-TPS learning — 0x8036-0x803E (9 bytes)
- Type: u8 scalars. Units are TPS 10-bit counts (TPS_RAW10_CE, 5 V / 1023 = 4.9 mV per count). Sample rate 8.2 ms.
- Used by: UPDATE_IDLE_AND_SWITCH_STATE_FLAGS@ad30/ad40 (57.10), LEARN_IDLE_TPS_9EA7@9ee6..9fd6, INIT_05@9841.
- Meaning [confirmed by code]. Learning runs when the debounced idle switch is on, rpm < 3000 (38.2 clear), not cranking, speed <= 803E and TPS steady. It averages 2^803C samples, keeps the minimum average in D7, and when that differs from KAM 0003 by more than 8039 it writes a new value clamped to 803A..803B.

| addr | name | hex | dec | physical |
|---|---|---|---|---|
| 8036 | CAL_TPS_CLOSED_MARGIN_8036 | 09 | 9 | 57.10 off when TPS > learned + 9 cnt (44 mV) |
| 8037 | CAL_TPS_CLOSED_HYST_8037 | 03 | 3 | 57.10 on when TPS <= learned + 6 cnt |
| 8038 | CAL_IDLE_TPS_STABLE_DELTA_8038 | 04 | 4 | max TPS change 4 cnt / 8.2 ms |
| 8039 | CAL_IDLE_TPS_LEARN_DEV_8039 | 03 | 3 | re-learn when deviation > 3 cnt |
| 803A | CAL_IDLE_TPS_LEARN_MIN_803A | 2F | 47 | 0.23 V |
| 803B | CAL_IDLE_TPS_LEARN_MAX_803B | BE | 190 | 0.93 V |
| 803C | CAL_IDLE_TPS_AVG_SHIFT_803C | 07 | 7 | 128 samples = 1.05 s |
| 803D | CAL_IDLE_TPS_STEP_MAX_803D | 40 | 64 | KAM 0005 step offset max 0x80+0x40 [strong] |
| 803E | CAL_IDLE_LEARN_MAX_VSS_803E | 00 | 0 | vehicle stopped |

#### TBL_O2_DELAY_BY_VARIANT_803F — 0x803F-0x804E (16 bytes)
- Type: 8 records of 2 bytes, u8 [X0, X1] = LIB_STEP_LIMIT parameters (see 8034).
- Index (byte offset) = 8 x (57.80 clear, i.e. not idle) + 4 x (VARIANT_CODE_STRAPS_5E.01) + 2 x (MODE_FLAGS_53.08 clear).
- Input: raw O2 comparator bit (61.40 / 5F.40 ">= 0.45 V" once activated, else .80 ">= 0.55 V"). Output: delayed rich state 61.01 / 5F.01 via integrators O2_A_DELAY_INTEGRATOR_0114 / O2_B_DELAY_INTEGRATOR_0113. Rate 8.2 ms (3C.0).
- Meaning: O2 rich/lean switching delays (lean->rich = X0+1 samples, rich->lean = X1+1 samples) [confirmed].
- Used by: UPDATE_O2_RICH_LEAN_STATE@affa (A), @b06a (B); INIT_05@988e (integrators preset to ~X0).

| offset | addr | idle 57.80 | 5E.01 | 53.08 | X0 | X1 | lean->rich | rich->lean |
|---|---|---|---|---|---|---|---|---|
| 0 | 803F | yes | 0 | set | 16 | 16 | 139 ms | 139 ms |
| 2 | 8041 | yes | 0 | clear | 16 | 16 | 139 ms | 139 ms |
| 4 | 8043 | yes | 1 | set | 16 | 16 | 139 ms | 139 ms |
| 6 | 8045 | yes | 1 | clear | 16 | 16 | 139 ms | 139 ms |
| 8 | 8047 | no | 0 | set | 6 | 6 | 57 ms | 57 ms |
| 10 | 8049 | no | 0 | clear | 6 | 8 | 57 ms | 74 ms |
| 12 | 804B | no | 1 | set | 6 | 6 | 57 ms | 57 ms |
| 14 | 804D | no | 1 | clear | 6 | 8 | 57 ms | 74 ms |

#### O2 sensor diagnosis timers — 0x804F-0x8054 (6 bytes)
- Type: u8 timer reload values.
- Used by: DIAG_O2_SENSOR_RESPONSE_B29A (every 2 s, 3C.1), DIAG_O2_SENSOR_TIMERS_B219 (every 131 ms, 3B.4), MONITOR_O2_SWITCHING_ACTIVITY (8.2 ms), INIT_05@984e..9866.

| addr | name | hex | dec | timer (decrement rate) | physical | meaning |
|---|---|---|---|---|---|---|
| 804F | CAL_O2_ACTIVATION_TIME_804F | 2A | 42 | 0121/0122 (2 s, only when warm 48.01) | 84 s | time allowed until the sensor is activated (first rich) [strong] |
| 8050 | CAL_O2_ACTIVATION_RETRY_8050 | 05 | 5 | 0121/0122 (2 s) | 10 s | 2nd stage; then DTC 82.04 (A) / 82.01 (B) [strong] |
| 8051 | CAL_O2_WINDOW_8051 | 08 | 8 | 0116/0115 (131 ms) | 1.05 s | switching-activity window [strong] |
| 8052 | CAL_O2_ACTIVITY_WINDOWS_8052 | 14 | 20 | 0118/0117 (per window) | 20 windows = ~21 s | windows without switching -> 61.20/5F.20 not switching [strong] |
| 8053 | CAL_O2_TEST_DELAY_8053 | 0A | 10 | 0123 (2 s) | 20 s | delay before the response test once conditions hold [strong] |
| 8054 | CAL_O2_RESPONSE_WINDOW_8054 | 0E | 14 | 0124/0125 (2 s) | 28 s | response test window; not switching -> DTC 82.02/82.08 [strong] |

#### AFM clamp and limp-home airflow — 0x8055-0x805A (6 bytes)
- Type: 3 x u16 (big-endian).
- Used by: CALC_AIRFLOW_FROM_AFM_9AD7@9af7/9afd/9b06/9b0d.

| addr | name | hex | dec | physical / meaning |
|---|---|---|---|---|
| 8055 | CAL_AFM_RAW_MAX_8055 | 0333 | 819 | clamp of AFM 10-bit ADC = 4.00 V [confirmed] |
| 8057 | CAL_AFM_LIMP_FLOW_A_8057 | 03C0 | 960 | AFM failed (7C.80) and idle 57.80: substitute airflow (then x 0x95/256 or 0x77/256 by variant 5C) [strong] |
| 8059 | CAL_AFM_LIMP_FLOW_B_8059 | 0BB2 | 2994 | AFM failed, off idle: substitute airflow [strong] |

#### Idle timers, PB6 delay, load-task phase — 0x805B-0x805F (5 bytes)
- Type: u8 scalars.
- Used by: UPDATE_IDLE_AND_SWITCH_STATE_FLAGS@ad77/ad7d/ad83/adbc (8.2 ms), ISR_TIC1_ENGINE_POS_9397@9412.

| addr | name | hex | dec | physical | meaning |
|---|---|---|---|---|---|
| 805B | CAL_IDLE_TIMER_LONG_805B | 2A | 42 | 344 ms | idle (57.20) held this long -> 57.80 idle confirmed [confirmed] |
| 805C | CAL_IDLE_TIMER_MED_805C | 0A | 10 | 82 ms | -> 57.40 [confirmed] |
| 805D | CAL_IDLE_TIMER_SHORT_805D | 01 | 1 | 8 ms | -> 58.02 [confirmed] |
| 805E | CAL_PB6_OFF_DELAY_805E | 25 | 37 | 303 ms | off-delay of the PIA PB6 input flag 57.08 [confirmed] |
| 805F | CAL_LOAD_TASK_PHASE_PARITY_805F | 00 | 0 | - | bit0 selects even/odd crank phase (60 deg edges) for task flag 39.08 = 120 deg air-charge/load calculation; 0 = even phases [confirmed] |

#### Engine load filter constants — 0x8060-0x8063 (4 bytes)
- Type: u8 scalars.
- Used by: CALC_ENGINE_LOAD_9C2E@9c33/9c56/9c80/9c8a/9cbc (every 120 deg crank, task 39.08), INIT_05@98c3, UPDATE_IDLE_RPM_FLAGS_42@a8dc (65.5 ms).

| addr | name | hex | dec | physical | meaning |
|---|---|---|---|---|---|
| 8060 | CAL_LOAD_SEL_MIN_8060 | 00 | 0 | - | 0: BD = max(C1,C3); else min [confirmed] |
| 8061 | CAL_LOAD_SLOW_FILTER_8061 | FC | 252 | 4/256 per event | lag filter of the slow load C5 (rise-rate reference for C7) [confirmed] |
| 8062 | CAL_LOAD_DEFAULT_STOPPED_8062 | 70 | 112 | BD = 0x0E00 | load preset in start mode / at init (stored <<5) [confirmed] |
| 8063 | CAL_STOP_DELAY_8063 | 0A | 10 | 655 ms | engine stop delay 0105 [confirmed] |

#### Decel fuel-cut rpm limits — 0x8064-0x8069 (6 bytes)
- Type: u8, 8-bit rpm (31.25 rpm/count).
- Used by: CALC_FUEL_CUT_RPM_BY_COOLANT@ac4b, CALC_FUELCUT_RPM_THRESHOLD@bb00..bb55. Output FUEL_CUT_RPM_HI_19C / FUEL_CUT_RPM_LO_19D -> flag 68.02 (rpm above fuel-cut threshold).
- Logic: with A/C allowed (7A.80), 19C = FB + 8068/8069. Otherwise 19C = FE, FC, FD or FB depending on 53.08/58.40/6B.80/53.01/58.80/58.08. 19D = 19C - hysteresis (8065/8066/8067). 68.02 sets at rpm >= 19C and stays set while rpm >= 19D during fuel cut 67.10.

| addr | name | hex | dec | physical | meaning |
|---|---|---|---|---|---|
| 8064 | CAL_FUEL_CUT_RPM_MIN_8064 | 43 | 67 | 2094 rpm | floor of FUEL_CUT_RPM_MIN_FE [confirmed] |
| 8065 | CAL_FUELCUT_HYST_53_8065 | 0D | 13 | 406 rpm | hysteresis, 53.08 set [confirmed] |
| 8066 | CAL_FUELCUT_HYST_53_ALT_8066 | 0D | 13 | 406 rpm | hysteresis, 53.08 & !7A.80 & 53.01 & 58.80 [confirmed] |
| 8067 | CAL_FUELCUT_HYST_8067 | 13 | 19 | 594 rpm | hysteresis, 53.08 clear [confirmed] |
| 8068 | CAL_FUELCUT_RPM_AC_ADD_53_8068 | 0D | 13 | +406 rpm | A/C on offset, 53.08 set [confirmed] |
| 8069 | CAL_FUELCUT_RPM_AC_ADD_8069 | 0D | 13 | +406 rpm | A/C on offset, 53.08 clear [confirmed] |

#### Idle-rpm hysteresis, stop detection, rev limits — 0x806A-0x806F (6 bytes)
- Type: u8, 8-bit rpm (31.25 rpm/count).
- Used by: UPDATE_IDLE_RPM_FLAGS_42@a8cf/a8e1/a8f1 (65.5 ms), UPDATE_RPM_THRESHOLD_FLAGS_43_47@a470, SELECT_REV_LIMIT_RPM@ac57/ac67.

| addr | name | hex | dec | physical | meaning |
|---|---|---|---|---|---|
| 806A | CAL_IDLE_RPM_HYST_4201_806A | 03 | 3 | 94 rpm | hysteresis of 42.01 (rpm >= idle threshold 2CB2) [confirmed] |
| 806B | CAL_IDLE_RPM_HYST_4301_806B | 0A | 10 | 312 rpm | hysteresis of 43.01 (rpm >= 2CB2) [confirmed] |
| 806C | CAL_IDLE_REACHED_OFFSET_806C | 01 | 1 | 31 rpm | 42.02 idle-target-reached offset [confirmed] |
| 806D | CAL_ENGINE_TURNING_RPM_806D | 0A | 10 | 312 rpm | engine-turning threshold for stop delay [confirmed] |
| 806E | CAL_REV_LIMIT_COLD_806E | B0 | 176 | 5500 rpm | over-rev fuel cut, cold engine (48.04 clear) [confirmed] |
| 806F | CAL_REV_LIMIT_WARM_806F | F0 | 240 | 7500 rpm | over-rev fuel cut, warm (coolant code >= 0x28) [confirmed] |

#### RPM hysteresis comparator block — 0x8070-0x80C6 (87 bytes)
- Type: u8 (threshold, hysteresis) pairs, plus 8070 = hysteresis only. Units: 8-bit rpm = ENGINE_SPEED_DE*8>>8 = 31.25 rpm/count.
- Logic (inline code, one block per flag bit): flag set when rpm8 >= thr; cleared when rpm8 < thr - hyst [confirmed].
- Writers: UPDATE_REV_LIMIT_FLAGS_3F (a71e, 8.2 ms main tick), UPDATE_RPM_THRESHOLD_FLAGS_40 (a755, 16 ms slot 0), UPDATE_RPM_THRESHOLD_FLAGS_41 (a81d, 33 ms slot 1), UPDATE_RPM_THRESHOLD_FLAGS_43_47 (a45e, per 360 deg or per 120 deg depending on SYS_FLAGS_38.1). All are also called once from INIT_05.
- Element order is not the flag order. Bit 44.04 has no comparator here. 47 has only bits .10 and .40. Usage notes come from the BRSET/BRCLR consumers of each bit; the exact role is [working] when not stated otherwise.

| thr addr | hyst addr | thr | flag | on at | hyst | off below | used for | writer |
|---|---|---|---|---|---|---|---|---|
| (RAM FF) | 8070 | REV_LIMIT_RPM_FF | 3F.01 | 7500/5500 rpm | 0 | = on | rpm >= REV_LIMIT_RPM_FF (thr = RAM FF): over-rev fuel cut, FUEL_MODE 0x02 (UPDATE_FUEL_MODE_67) | UPDATE_REV_LIMIT_FLAGS_3F |
| 8071 | 8072 | 64 | 43.08 | 2000 rpm | 3 | 1906.25 rpm | period averaging selection in UPDATE_ENGINE_PERIOD_FROM_CAPTURE_A014 | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 8073 | 8074 | 16 | 43.10 | 500 rpm | 6 | 312.5 rpm | engine running (fuel mode, spark mode 6F, ign sync A0EF, MIL, EGR learn, start prime) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 8075 | 8076 | 168 | 43.20 | 5250 rpm | 3 | 5156.25 rpm | high-rpm condition in UPDATE_FUEL_MODE_67 (delay 018F / mode 0x20 path) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 8077 | 8078 | 144 | 3F.02 | 4500 rpm | 3 | 4406.25 rpm | speed-limiter fuel cut qualifier (FUEL_MODE 0x08 with 52.01 and variant 5E.02) | UPDATE_REV_LIMIT_FLAGS_3F |
| 8079 | 807A | 128 | 47.10 | 4000 rpm | 3 | 3906.25 rpm | UPDATE_FUEL_MODE_67: bypass of OUTPUT_INHIBIT_COUNTER_19B check | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 807B | 807C | 128 | 44.01 | 4000 rpm | 3 | 3906.25 rpm | UPDATE_FUEL_MODE_67: lower rpm bound of the 4C.01/6B.02 load window (018F delay) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 807D | 807E | 184 | 44.02 | 5750 rpm | 3 | 5656.25 rpm | UPDATE_FUEL_MODE_67: upper rpm bound of that window | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 807F | 8080 | 88 | 40.08 | 2750 rpm | 3 | 2656.25 rpm | injection timing phase selection (SELECT_INJ_TIMING_PHASE_RUN) | UPDATE_RPM_THRESHOLD_FLAGS_40 |
| 8081 | 8082 | 120 | 40.10 | 3750 rpm | 3 | 3656.25 rpm | injection timing phase selection | UPDATE_RPM_THRESHOLD_FLAGS_40 |
| 8083 | 8084 | 152 | 40.20 | 4750 rpm | 3 | 4656.25 rpm | injection timing phase selection | UPDATE_RPM_THRESHOLD_FLAGS_40 |
| 8085 | 8086 | 184 | 40.40 | 5750 rpm | 3 | 5656.25 rpm | injection timing phase selection | UPDATE_RPM_THRESHOLD_FLAGS_40 |
| 8087 | 8088 | 28 | 44.08 | 875 rpm | 3 | 781.25 rpm | ISC mode / decay kicks (UPDATE_ISC_MODE_AND_DECAY_KICKS) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 8089 | 808A | 80 | 44.10 | 2500 rpm | 3 | 2406.25 rpm | decel fuel-cut condition 68.04 (rpm below => cut allowed path) and ISC rpm adder 2C5D | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 808B | 808C | 42 | 44.20 | 1312.5 rpm | 3 | 1218.75 rpm | IGN_EVENT_A_HANDLER (fixed-spark fallback / prediction band) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 808D | 808E | 32 | 44.40 | 1000 rpm | 3 | 906.25 rpm | IGN_EVENT_A_HANDLER period prediction band (with 44.80) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 808F | 8090 | 112 | 44.80 | 3500 rpm | 3 | 3406.25 rpm | IGN_EVENT_A_HANDLER period prediction band upper limit | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 8091 | 8092 | 54 | 45.01 | 1687.5 rpm | 3 | 1593.75 rpm | dwell: running dwell calc above it (CALC_DWELL_TIME_RUN/START_2C3F) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 8093 | 8094 | 54 | 45.02 | 1687.5 rpm | 3 | 1593.75 rpm | IGN_EVENT_A_HANDLER | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 8095 | 8096 | 128 | 45.04 | 4000 rpm | 3 | 3906.25 rpm | spark mode: idle spark mode only below it (SELECT_SPARK_MODE_6F) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 8097 | 8098 | 32 | 45.08 | 1000 rpm | 3 | 906.25 rpm | lower rpm bound for bank fuel-cut test and shift-retard window | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 8099 | 809A | 224 | 45.10 | 7000 rpm | 3 | 6906.25 rpm | upper rpm bound for bank fuel-cut test and shift-retard window | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 809B | 809C | 59 | 45.20 | 1843.75 rpm | 3 | 1750 rpm | surge-retard rpm band 1 (CALC_SPARK_SURGE_RETARD_2C29 delay line select) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 809D | 809E | 75 | 45.40 | 2343.75 rpm | 3 | 2250 rpm | surge-retard rpm band 2 | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 809F | 80A0 | 91 | 45.80 | 2843.75 rpm | 3 | 2750 rpm | surge-retard rpm band 3 | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80A1 | 80A2 | 107 | 46.01 | 3343.75 rpm | 3 | 3250 rpm | surge-retard rpm band 4 | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80A3 | 80A4 | 123 | 46.02 | 3843.75 rpm | 3 | 3750 rpm | surge-retard rpm band 5 | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80A5 | 80A6 | 139 | 46.04 | 4343.75 rpm | 3 | 4250 rpm | surge-retard rpm band 6 | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80A7 | 80A8 | 32 | 46.08 | 1000 rpm | 3 | 906.25 rpm | surge retard: 6-sample instead of 3-sample period averaging above it | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80A9 | 80AA | 32 | 46.10 | 1000 rpm | 3 | 906.25 rpm | surge-retard gain 2C1D enable (UPDATE_SURGE_RETARD_GAIN_2C1D) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80AB | 80AC | 155 | 46.20 | 4843.75 rpm | 3 | 4750 rpm | surge-retard gain: requires 2C1C hold timer above it | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80AD | 80AE | 24 | 46.40 | 750 rpm | 3 | 656.25 rpm | knock control active above it (KNOCK_UPDATE_RETARD_AND_OCTANE_SWITCH) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80AF | 80B0 | 176 | 46.80 | 5500 rpm | 3 | 5406.25 rpm | knock control disabled above it | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80B1 | 80B2 | 32 | 42.04 | 1000 rpm | 3 | 906.25 rpm | canister purge enable (CALC_PURGE_DUTY_EC17) | UPDATE_RPM_THRESHOLD_FLAGS_40 |
| 80B3 | 80B4 | 48 | 40.01 | 1500 rpm | 3 | 1406.25 rpm | EGR enable rpm (CALC_EGR_TARGET_EE0A / EGR servo; 53.08 variant) | UPDATE_RPM_THRESHOLD_FLAGS_40 |
| 80B5 | 80B6 | 32 | 40.02 | 1000 rpm | 3 | 906.25 rpm | EGR enable rpm (53.08 clear variant) | UPDATE_RPM_THRESHOLD_FLAGS_40 |
| 80B7 | 80B8 | 168 | 40.04 | 5250 rpm | 3 | 5156.25 rpm | EGR off above it | UPDATE_RPM_THRESHOLD_FLAGS_40 |
| 80B9 | 80BA | 48 | 47.40 | 1500 rpm | 22 | 812.5 rpm | PRC solenoid off condition (UPDATE_PRC_SOLENOID_F344) | UPDATE_RPM_THRESHOLD_FLAGS_43_47 |
| 80BB | 80BC | 16 | 41.01 | 500 rpm | 6 | 312.5 rpm | VRIS rpm band 1 (UPDATE_VRIS_F161, highest set bit = band index) | UPDATE_RPM_THRESHOLD_FLAGS_41 |
| 80BD | 80BE | 60 | 41.02 | 1875 rpm | 3 | 1781.25 rpm | VRIS rpm band 2 | UPDATE_RPM_THRESHOLD_FLAGS_41 |
| 80BF | 80C0 | 86 | 41.04 | 2687.5 rpm | 3 | 2593.75 rpm | VRIS rpm band 3 | UPDATE_RPM_THRESHOLD_FLAGS_41 |
| 80C1 | 80C2 | 104 | 41.08 | 3250 rpm | 3 | 3156.25 rpm | VRIS rpm band 4 | UPDATE_RPM_THRESHOLD_FLAGS_41 |
| 80C3 | 80C4 | 136 | 41.10 | 4250 rpm | 3 | 4156.25 rpm | VRIS rpm band 5 | UPDATE_RPM_THRESHOLD_FLAGS_41 |
| 80C5 | 80C6 | 200 | 41.20 | 6250 rpm | 3 | 6156.25 rpm | VRIS rpm band 6 | UPDATE_RPM_THRESHOLD_FLAGS_41 |

#### TBL_COOLANT_BAND_THR_48_80C7 — 0x80C7-0x80D6 (16 bytes)
- Type: 8 x u8 (thr, hyst) pairs, LIB_HYST_THRESHOLD_BITS (fd21): bit i set when value >= thr_i, cleared when value < thr_i - hyst_i.
- Input: COOLANT_TEMP_B1 (NTC-linearised coolant code, 0 = cold .. 0xFF = hot; no degC calibration known). Output: COOLANT_FLAGS_48 bits 0..7.
- Meaning: coolant temperature band flags [confirmed mechanism; usage per consumer].
- Used by: UPDATE_COOLANT_TEMP_FLAGS_48_4A@a919 (also from INIT_05).

| bit | addr | thr (code) | hyst | off below | consumers |
|---|---|---|---|---|---|
| .01 | 80C7 | 160 (0xA0) | 8 | 152 | O2 activation timers run (DIAG_O2_SENSOR_RESPONSE) |
| .02 | 80C9 | 192 (0xC0) | 8 | 184 | O2 learn delay (UPDATE_O2_LEARN_DELAY_168) |
| .04 | 80CB | 40 (0x28) | 8 | 32 | warm rev limit 7500 rpm (SELECT_REV_LIMIT_RPM) |
| .08 | 80CD | 160 (0xA0) | 8 | 152 | fuel mode (UPDATE_FUEL_MODE_67) |
| .10 | 80CF | 160 (0xA0) | 8 | 152 | crank PW full counter |
| .20 | 80D1 | 64 (0x40) | 16 | 48 | crank pulse method 69B1 |
| .40 | 80D3 | 160 (0xA0) | 8 | 152 | prime pulse / bank cut test / shift retard / PB5 output |
| .80 | 80D5 | 96 (0x60) | 8 | 88 | injection timing phase select |

#### TBL_COOLANT_BAND_THR_49_80D7 — 0x80D7-0x80E6 (16 bytes)
- Type: 8 x u8 (thr, hyst) pairs, LIB_HYST_THRESHOLD_BITS (fd21): bit i set when value >= thr_i, cleared when value < thr_i - hyst_i.
- Input: COOLANT_TEMP_B1 (NTC-linearised coolant code, 0 = cold .. 0xFF = hot; no degC calibration known). Output: STATE_FLAGS_49 bits 0..7.
- Meaning: coolant temperature band flags [confirmed mechanism; usage per consumer].
- Used by: UPDATE_COOLANT_TEMP_FLAGS_48_4A@a928 (also from INIT_05).

| bit | addr | thr (code) | hyst | off below | consumers |
|---|---|---|---|---|---|
| .01 | 80D7 | 254 (0xFE) | 8 | 246 | tip-in async pulse |
| .02 | 80D9 | 254 (0xFE) | 8 | 246 | accel async pulse |
| .04 | 80DB | 224 (0xE0) | 8 | 216 | accel enrichment |
| .08 | 80DD | 192 (0xC0) | 8 | 184 | O2 FB hold |
| .10 | 80DF | 160 (0xA0) | 8 | 152 | surge retard |
| .20 | 80E1 | 160 (0xA0) | 8 | 152 | accel spark retard 2C11 |
| .40 | 80E3 | 176 (0xB0) | 8 | 168 | knock control |
| .80 | 80E5 | 192 (0xC0) | 8 | 184 | octane map revert / INIT_08 |

#### TBL_COOLANT_BAND_THR_4A_80E7 — 0x80E7-0x80F6 (16 bytes)
- Type: 8 x u8 (thr, hyst) pairs, LIB_HYST_THRESHOLD_BITS (fd21): bit i set when value >= thr_i, cleared when value < thr_i - hyst_i.
- Input: COOLANT_TEMP_B1 (NTC-linearised coolant code, 0 = cold .. 0xFF = hot; no degC calibration known). Output: COOLANT_THRESH_FLAGS_4A bits 0..7.
- Meaning: coolant temperature band flags [confirmed mechanism; usage per consumer].
- Used by: UPDATE_COOLANT_TEMP_FLAGS_48_4A@a937 (also from INIT_05).

| bit | addr | thr (code) | hyst | off below | consumers |
|---|---|---|---|---|---|
| .01 | 80E7 | 64 (0x40) | 8 | 56 | after-start spark corr / load-switch enrich |
| .02 | 80E9 | 128 (0x80) | 8 | 120 | after-start spark corr / load-switch enrich |
| .04 | 80EB | 192 (0xC0) | 8 | 184 | ISC feedback+learning / overspeed reduction |
| .08 | 80ED | 64 (0x40) | 8 | 56 | ISC flow request |
| .10 | 80EF | 176 (0xB0) | 8 | 168 | ISC rpm adder 2C5D |
| .20 | 80F1 | 160 (0xA0) | 8 | 152 | canister purge enable |
| .40 | 80F3 | 176 (0xB0) | 8 | 168 | PRC solenoid (hot) |
| .80 | 80F5 | 176 (0xB0) | 8 | 168 | O2 FB, idle spark base, idle entry timer, load-switch spark steps |

#### TBL_TEMP_A0_THR_80F7 — 0x80F7-0x80FE (8 bytes)
- Type: 4 x u8 (set, release) pairs. The code picks pair[0] while the flag is clear and pair[1] (INX) while it is set. The flag is set/held while value <= selected threshold.
- Input: FAN_TEMP_SENSOR_RAW10_B2 >> 2 (8-bit ADC, about 19.6 mV/count if full scale is 5 V; NTC, so lower voltage = hotter). Output: TEMP_A0_FLAGS_4B.0..3.
- Meaning: hot-temperature thresholds of the second (fan/radiator) thermistor [strong]. They drive fan relays, A/C cut and fuel-cut request.
- Used by: UPDATE_TEMP_A0_FLAGS_4B@abac/abc0/abd4/abe8 (also from INIT_05).

| flag | set addr | set when <= | release addr | release when > | volts set/rel | consumer |
|---|---|---|---|---|---|---|
| 4B.01 | 80F7 | 107 (0x6B) | 80F8 | 113 (0x71) | 2.10 / 2.22 V | fan relay stage (UPDATE_FAN_RELAYS_F38C) |
| 4B.02 | 80F9 | 121 (0x79) | 80FA | 127 (0x7F) | 2.37 / 2.49 V | fan relay stage (UPDATE_FAN_RELAYS_F38C) |
| 4B.04 | 80FB | 99 (0x63) | 80FC | 109 (0x6D) | 1.94 / 2.14 V | A/C relay cut (UPDATE_AC_RELAY_F1E5) |
| 4B.08 | 80FD | 103 (0x67) | 80FE | 108 (0x6C) | 2.02 / 2.12 V | fuel-cut request 6B.4 (UPDATE_FUELCUT_REQ_6B4) |

#### Unreferenced bytes in 0x8000-0x80FE
- 0x8001-0x802F: header/ID/padding (see ROM_CHECKSUM_START_8000). 8010-802F is pure 0x3F padding.
- Every other byte from 0x8030 to 0x80FE is used. They are either referenced directly or reached by indexed access (803F table through ABX, 80C7/80D7/80E7 through the LIB_HYST_THRESHOLD_BITS loop with 8 pairs = 16 bytes each, 80F8/80FA/80FC/80FE through INX). There are no gaps.


## Part P2: 0x80FF-0x81DD (load/airflow/TPS thresholds, IAT/baro/VSS records, rpm tables, filter coefficients, decel-cut rpm)

#### CAL_LOAD_THR_HYST_80FF block (load-flag thresholds/hysteresis) — 0x80FF-0x810E (16 bytes)
- Type: 16 x u8 scalars (hysteresis bytes for the rpm-dependent thresholds, then (thr,hyst) pairs)
- Input: load8 = ENGINE_LOAD_BD>>5 (LIB_LSRD5_SAT8, saturated 0xFF); unit = load8 counts (same unit as TBL_LOAD_LIMIT_VS_RPM_815C), no physical unit known
- Output: LOAD_FLAGS_4C / LOAD_FLAGS_4D bits; hysteresis logic: set when x >= thr, cleared when x < thr - hyst (x = input, both u8)
- Used by: UPDATE_LOAD_FLAGS_4C01_4C10@a9d0 (slot/start), UPDATE_LOAD_FLAG_4C04@a9b0 (per 120 deg event, after CALC_ENGINE_LOAD), UPDATE_LOAD_FLAG_4D01@a990 (66 ms), UPDATE_LOAD_FLAGS_A940@a940 (each speed recalc), UPDATE_LOAD_FLAGS_4C20_4C80@aa08 (16 ms)
- Confidence: confirmed (mechanics), strong (meanings)

| addr | name | role | hex | dec | flag | meaning |
|---|---|---|---|---|---|---|
| 80FF | CAL_LOAD_THR_HYST_80FF | hyst | 06 | 6 | 4C.01 | thr = LOAD_THR_RPM_0100 (TBL 8140); power-enrichment high-load flag (FUEL_MODE 0x40 after delay 018F), purge |
| 8100 | CAL_LOAD_HYST_4C04_8100 | hyst | 06 | 6 | 4C.04 | thr = LOAD_THR_RPM_0102 (TBL 814E); knock control active |
| 8101 | CAL_LOAD_HYST_4C10_8101 | hyst | 02 | 2 | 4C.10 | thr = LOAD_THR_RPM_0101 (TBL 816A); decel fuel-cut low-load condition |
| 8102 | CAL_LOAD_HYST_4D01_8102 | hyst | 0C | 12 | 4D.01 | thr = LOAD_THR_RPM_0103 (TBL 8178); blocks ISC rpm adder 2C5D |
| 8103 | CAL_LOAD_THR_4C08_8103 | thr | 32 | 50 | 4C.08 | power-enrich delay 018F reload stops above this load |
| 8104 | CAL_LOAD_HYST_4C08_8104 | hyst | 06 | 6 | 4C.08 |  |
| 8105 | CAL_LOAD_THR_4D02_8105 | thr | FF | 255 | 4D.02 | blocks decel-cut condition 68.04; 0xFF = effectively disabled |
| 8106 | CAL_LOAD_HYST_4D02_8106 | hyst | 06 | 6 | 4D.02 |  |
| 8107 | CAL_LOAD_THR_SHIFT_RETARD_4C02_8107 | thr | 1A | 26 | 4C.02 | min load for shift-retard window (TRIGGER_SHIFT_RETARD_WINDOW_2C48) |
| 8108 | CAL_LOAD_HYST_SHIFT_RETARD_4C02_8108 | hyst | 06 | 6 | 4C.02 |  |
| 8109 | CAL_LOAD_THR_EGR_DIAG_4C20_8109 | thr | 36 | 54 | 4C.20 | EGR stuck diagnosis load condition (DIAG_EGR_STUCK_EF1D) |
| 810A | CAL_LOAD_HYST_EGR_DIAG_4C20_810A | hyst | 06 | 6 | 4C.20 |  |
| 810B | CAL_LOAD_THR_EGR_MIN_4C40_810B | thr | 19 | 25 | 4C.40 | EGR enable lower load limit (CALC_EGR_TARGET_EE0A) |
| 810C | CAL_LOAD_HYST_EGR_MIN_4C40_810C | hyst | 06 | 6 | 4C.40 |  |
| 810D | CAL_LOAD_THR_EGR_MAX_4C80_810D | thr | 6F | 111 | 4C.80 | EGR enable upper load limit (EGR off when set) |
| 810E | CAL_LOAD_HYST_EGR_MAX_4C80_810E | hyst | 06 | 6 | 4C.80 |  |

#### CAL_AIRFLOW_THR_810F block (airflow-flag thresholds) — 0x810F-0x8116 (8 bytes)
- Type: 4 x (thr,hyst) u8 pairs
- Input: airflow8 = AIRFLOW_RATE_BB>>4, saturated to 0xFF when BB >= 0x1000 (unit: linearised AFM flow counts, no physical unit known)
- Output: AIRFLOW_FLAGS_4E .02/.08/.10/.40; set when x >= thr, cleared when x < thr - hyst (x = input, both u8)
- Meaning: high-airflow fuel-cut request OUTPUT_REQUEST_FLAGS_6B.10 (UPDATE_FUELCUT_REQ_6B4@bd19): arm level 4E.02 (A/C state 7A.7 clear) / 4E.10 (7A.7 set) for delay 01A0 (CAL 8246), request held until airflow falls below 4E.08 / 4E.40, also needs TEMP_A0_FLAGS_4B.08; UPDATE_FUEL_MODE_67 enters FUEL_MODE 0x02 when 6B.10 and 4E.02/4E.10. [strong]
- Used by: UPDATE_AIRFLOW_FLAGS_4E@aa58 (66 ms)

| addr | name | role | hex | dec | flag | meaning |
|---|---|---|---|---|---|---|
| 810F | CAL_AIRFLOW_THR_810F | thr | A0 | 160 | 4E.02 | arm level, A/C off |
| 8110 | CAL_AIRFLOW_HYST_4E02_8110 | hyst | 00 | 0 | 4E.02 | 0 = no hysteresis |
| 8111 | CAL_AIRFLOW_THR_4E08_8111 | thr | 3C | 60 | 4E.08 | release level, A/C off |
| 8112 | CAL_AIRFLOW_HYST_4E08_8112 | hyst | 01 | 1 | 4E.08 |  |
| 8113 | CAL_AIRFLOW_THR_4E10_8113 | thr | B4 | 180 | 4E.10 | arm level, A/C on |
| 8114 | CAL_AIRFLOW_HYST_4E10_8114 | hyst | 00 | 0 | 4E.10 |  |
| 8115 | CAL_AIRFLOW_THR_4E40_8115 | thr | 50 | 80 | 4E.40 | release level, A/C on |
| 8116 | CAL_AIRFLOW_HYST_4E40_8116 | hyst | 01 | 1 | 4E.40 |  |

#### CAL_TPS_HYST_4F01_8117 block (throttle-flag thresholds) — 0x8117-0x8125 (15 bytes)
- Type: 1 hysteresis byte + 7 x (thr,hyst) u8 pairs
- Input: throttle opening x = TPS_8BIT_D2 - TPS_CLOSED_LEARNED_8BIT_D6 (>=0), 8-bit TPS counts (~19.5 mV/count if 5 V full scale)
- Output: THROTTLE_FLAGS_4F; set when x >= thr, cleared when x < thr - hyst (x = input, both u8)
- Used by: UPDATE_THROTTLE_FLAGS_4F@aac8 (16 ms). 8117 was named CAL_TPS_THR_8117 (group label) but is the 4F.01 hysteresis.

| addr | name | role | hex | dec | ~V above closed | flag | meaning |
|---|---|---|---|---|---|---|---|
| 8117 | CAL_TPS_HYST_4F01_8117 | hyst | 06 | 6 | - | 4F.01 | WOT flag; thr = TPS_WOT_THR_RPM_0104 (TBL 8186 = 133) -> power enrichment, bank trims, inj phase |
| 8118 | CAL_TPS_THR_4F04_8118 | thr | 28 | 40 | 0.78 | 4F.04 | per-bank fuel-cut test condition |
| 8119 | CAL_TPS_HYST_4F04_8119 | hyst | 06 | 6 | - | 4F.04 |  |
| 811A | CAL_TPS_THR_4F08_811A | thr | 99 | 153 | 2.99 | 4F.08 | large opening: A/C cut, start prime pulse, inj dispatch |
| 811B | CAL_TPS_HYST_4F08_811B | hyst | 06 | 6 | - | 4F.08 |  |
| 811C | CAL_TPS_THR_4F10_811C | thr | 43 | 67 | 1.31 | 4F.10 | A/C relay logic |
| 811D | CAL_TPS_HYST_4F10_811D | hyst | 06 | 6 | - | 4F.10 |  |
| 811E | CAL_TPS_THR_OFFIDLE_4F20_811E | thr | 06 | 6 | 0.12 | 4F.20 | off-idle: cancels load-switch enrich, PRC solenoid |
| 811F | CAL_TPS_HYST_4F20_811F | hyst | 04 | 4 | - | 4F.20 |  |
| 8120 | CAL_TPS_THR_4F40_8120 | thr | 00 | 0 | 0.00 | 4F.40 | thr 0 => always set; VRIS row select |
| 8121 | CAL_TPS_HYST_4F40_8121 | hyst | 06 | 6 | - | 4F.40 |  |
| 8122 | CAL_TPS_THR_4F80_8122 | thr | 85 | 133 | 2.60 | 4F.80 | VRIS row select |
| 8123 | CAL_TPS_HYST_4F80_8123 | hyst | 06 | 6 | - | 4F.80 |  |
| 8124 | CAL_TPS_THR_4F02_8124 | thr | 85 | 133 | 2.60 | 4F.02 | VRIS condition |
| 8125 | CAL_TPS_HYST_4F02_8125 | hyst | 06 | 6 | - | 4F.02 |  |

#### TBL_IAT_BAND_THR_8126 — 0x8126-0x812D (8 bytes)
- Type: record of 4 x (thr,hyst) u8 pairs, evaluated by LIB_HYST_THRESHOLD_BITS@fd21 (pair k -> bit 1<<k)
- Input: INTAKE_AIR_TEMP_B5 (NTC-linearised code via TBL 9E22, 0 cold .. FF hot)
- Output: IAT_FLAGS_50; set when x >= thr, cleared when x < thr - hyst (x = input, both u8)
- Meaning: intake-air temperature bands [confirmed]
- Used by: UPDATE_IAT_FLAGS_50@ab92 (LDX #8126 at ab9d), 262 ms slot + INIT_05

| pair | addr | bit | thr hex | thr dec | hyst | consumer |
|---|---|---|---|---|---|---|
| 0 | 8126 | .01 | A0 | 160 | 8 | hot intake air: PRC solenoid hot-start (UPDATE_PRC_SOLENOID_F344) |
| 1 | 8128 | .02 | C8 | 200 | 8 | ISC (UPDATE_ISC_OVERSPEED_REDUCTION_2C97, UPDATE_ISC_FEEDBACK_AND_LEARNING) |
| 2 | 812A | .04 | C0 | 192 | 8 | O2 feedback enable (UPDATE_O2_FEEDBACK_ENABLE_FLAGS) |
| 3 | 812C | .08 | 40 | 64 | 8 | no consumer found |

#### TBL_BARO_BAND_THR_812E — 0x812E-0x8133 (6 bytes)
- Type: record of 3 x (thr,hyst) u8 pairs, evaluated by LIB_HYST_THRESHOLD_BITS@fd21 (pair k -> bit 1<<k)
- Input: BARO_PRESSURE_B7 (8-bit baro code, 0xCD = sea-level default; lower = higher altitude)
- Output: BARO_FLAGS_51; set when x >= thr, cleared when x < thr - hyst (x = input, both u8)
- Meaning: barometric-pressure / altitude bands [strong]
- Used by: UPDATE_BARO_FLAGS_51@abfd (LDX #812E at ac08), 262 ms

| pair | addr | bit | thr hex | thr dec | hyst | consumer |
|---|---|---|---|---|---|---|
| 0 | 812E | .01 | AC | 172 | 3 | ISC rpm adder (UPDATE_ISC_RPM_ADDER_2C5D) |
| 1 | 8130 | .02 | BA | 186 | 3 | EGR stuck diagnosis (DIAG_EGR_STUCK_EF1D) |
| 2 | 8132 | .04 | 8D | 141 | 3 | A/C relay (UPDATE_AC_RELAY_F1E5) |

#### TBL_VSS_BAND_THR_8134 — 0x8134-0x813F (12 bytes)
- Type: record of 6 x (thr,hyst) u8 pairs, evaluated by LIB_HYST_THRESHOLD_BITS@fd21 (pair k -> bit 1<<k)
- Input: VSS_PULSES_3WIN_10A (vehicle-speed pulse count over 3 windows; km/h factor unknown)
- Output: VEHICLE_SPEED_FLAGS_52; set when x >= thr, cleared when x < thr - hyst (x = input, both u8)
- Meaning: vehicle-speed bands (52.01 = speed limiter) [strong]
- Used by: UPDATE_VEHICLE_SPEED_FLAGS_52@ac11 (LDX #8134 at ac1d), 262 ms

| pair | addr | bit | thr hex | thr dec | hyst | consumer |
|---|---|---|---|---|---|---|
| 0 | 8134 | .01 | CB | 203 | 6 | speed limiter: FUEL_MODE 0x08 with REV_LIMIT_FLAGS_3F.02 and variant 5E.02 |
| 1 | 8136 | .02 | 06 | 6 | 3 | ISC feedback/learning (vehicle moving) |
| 2 | 8138 | .04 | 06 | 6 | 3 | async accel pulse, fuel-cut request 6B.10 (moving) |
| 3 | 813A | .08 | FF | 255 | 6 | no consumer found (thr FF) |
| 4 | 813C | .10 | 06 | 6 | 3 | VRIS (UPDATE_VRIS_F161) |
| 5 | 813E | .20 | 0B | 11 | 3 | EGR target/servo |

#### TBL_LOAD_THR_RPM_8140 — 0x8140-0x814D (14 bytes)
- Type: u8 1D, 14 pts, LIB_INTERP1D_U8
- Axis: engine speed via GET_DE_NORMALIZED (A = (clamp(DE,0x200..0x1C00)-0x200)/0x200), 14 breakpoints 500..7000 rpm step 500
- Output: LOAD_THR_RPM_0100 (load8 units) -> threshold of LOAD_FLAGS_4C.01 (hyst 80FF)
- Meaning: high-load (power enrichment) threshold vs rpm: FUEL_MODE 0x40 when 4C.01 and delay 018F expired [strong]
- Used by: CALC_LOAD_THR_RPM_0100_0101@ac6d (33 ms)

| axis | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 128 | 128 | 128 | 128 | 128 | 128 | 128 | 124 | 109 | 99 | 81 | 32 | 32 | 32 |

#### TBL_LOAD_THR_RPM_814E — 0x814E-0x815B (14 bytes)
- Type: u8 1D, 14 pts, LIB_INTERP1D_U8
- Axis: engine speed via GET_DE_NORMALIZED (A = (clamp(DE,0x200..0x1C00)-0x200)/0x200), 14 breakpoints 500..7000 rpm step 500
- Output: LOAD_THR_RPM_0102 (load8) -> LOAD_FLAGS_4C.04 (hyst 8100)
- Meaning: knock-control enable load threshold vs rpm (KNOCK_UPDATE_RETARD_AND_OCTANE_SWITCH requires 4C.04) [strong]
- Used by: CALC_LOAD_THR_RPM_0102@ac86 (33 ms)

| axis | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 57 | 57 | 57 | 57 | 57 | 70 | 77 | 83 | 96 | 96 | 96 | 96 | 96 | 96 |

#### TBL_LOAD_LIMIT_VS_RPM_815C — 0x815C-0x8169 (14 bytes)
- Type: u8 1D, 14 pts, LIB_INTERP1D_U8 then LIB_LSRD3 (D=A:B>>3 = value x32)
- Axis: engine speed via GET_DE_NORMALIZED (A = (clamp(DE,0x200..0x1C00)-0x200)/0x200), 14 breakpoints 500..7000 rpm step 500
- Output: LOAD_LIMIT_C9 = value x 32 in ENGINE_LOAD_BD units (= value in load8 units)
- Meaning: maximum air charge vs rpm; clamps max(C1,C3) before density factor AIR_DENSITY_CORR_CD in CALC_ENGINE_LOAD_9C2E [strong]
- Used by: CALC_LOAD_LIMIT_VS_RPM_9CEC@9cec (33 ms, INIT_05)

| axis | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 96 | 99 | 105 | 109 | 113 | 115 | 114 | 118 | 124 | 125 | 124 | 117 | 112 | 103 |
| x32 (BD) | 3072 | 3168 | 3360 | 3488 | 3616 | 3680 | 3648 | 3776 | 3968 | 4000 | 3968 | 3744 | 3584 | 3296 |

#### TBL_LOAD_THR_RPM_816A — 0x816A-0x8177 (14 bytes)
- Type: u8 1D, 14 pts, LIB_INTERP1D_U8
- Axis: engine speed via GET_DE_NORMALIZED (A = (clamp(DE,0x200..0x1C00)-0x200)/0x200), 14 breakpoints 500..7000 rpm step 500
- Output: LOAD_THR_RPM_0101 (load8) -> LOAD_FLAGS_4C.10 (hyst 8101)
- Meaning: decel fuel-cut low-load limit vs rpm: in UPDATE_FUEL_MODE_67 4C.10 clear (load below) with delay 019F expired allows decel-cut condition 68.04 without the closed-throttle check; threshold 0 below 2500 rpm keeps 4C.10 always set there [strong]
- Used by: CALC_LOAD_THR_RPM_0100_0101@ac6d (33 ms)

| axis | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 0 | 0 | 0 | 0 | 0 | 15 | 15 | 15 | 15 | 15 | 15 | 15 | 15 | 15 |

#### TBL_LOAD_THR_RPM_8178 — 0x8178-0x8185 (14 bytes)
- Type: u8 1D, 14 pts, LIB_INTERP1D_U8
- Axis: engine speed via GET_DE_NORMALIZED (A = (clamp(DE,0x200..0x1C00)-0x200)/0x200), 14 breakpoints 500..7000 rpm step 500
- Output: LOAD_THR_RPM_0103 (load8) -> LOAD_FLAGS_4D.01 (hyst 8102 = 12)
- Meaning: load threshold vs rpm above which the ISC rpm adder 2C5D ramps down (UPDATE_ISC_RPM_ADDER_2C5D needs !4D.01); 0 below 2000 rpm [working]
- Used by: CALC_LOAD_THR_RPM_0103@ac93 (66 ms)

| axis | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 0 | 0 | 0 | 0 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 |

#### TBL_TPS_WOT_THR_RPM_8186 — 0x8186-0x8193 (14 bytes)
- Type: u8 1D, 14 pts, LIB_INTERP1D_U8
- Axis: engine speed via GET_DE_NORMALIZED (A = (clamp(DE,0x200..0x1C00)-0x200)/0x200), 14 breakpoints 500..7000 rpm step 500
- Output: TPS_WOT_THR_RPM_0104 (TPS counts above learned closed) -> THROTTLE_FLAGS_4F.01 (hyst 8117)
- Meaning: WOT throttle threshold vs rpm (flat 133 counts ~2.6 V above closed) [confirmed]
- Used by: CALC_TPS_THR_RPM_0104@aca0 (33 ms, INIT_05)

| axis | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 133 | 133 | 133 | 133 | 133 | 133 | 133 | 133 | 133 | 133 | 133 | 133 | 133 | 133 |

#### TBL_CHARGE_FILTER_A_VS_RPM_8194 — 0x8194-0x81A1 (14 bytes)
- Type: u8 14 entries, direct index (LDX #8194; TAB; ABX; LDAA 0,X)
- Axis: engine speed via GET_DE_NORMALIZED (A = (clamp(DE,0x200..0x1C00)-0x200)/0x200), 14 breakpoints 500..7000 rpm step 500; integer index only (TAB/ABX, no interpolation): entry i used from 500*(i+1) rpm up to the next breakpoint, entry 0 also below 500 rpm
- Output: LIB_SCRATCH_30 coefficient c for LIB_FILTER16 on AIR_CHARGE_RAW_BF -> AIR_CHARGE_FILT_A_C1: new = old*c/256 + raw*(256-c)/256 (c/256 = weight of old value, per 120 deg crank event)
- Meaning: first-order filter strength of air charge A vs rpm (192 = 75 % old) [strong]
- Used by: CALC_ENGINE_LOAD_9C2E@9c3e

| axis | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 192 | 192 | 192 | 192 | 192 | 192 | 184 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| old weight % | 75 | 75 | 75 | 75 | 75 | 75 | 72 | 50 | 50 | 50 | 50 | 50 | 50 | 50 |

#### TBL_CHARGE_FILTER_B1_VS_RPM_81A2 — 0x81A2-0x81AF (14 bytes)
- Type: u8 14 entries, direct index (as 8194)
- Axis: engine speed via GET_DE_NORMALIZED (A = (clamp(DE,0x200..0x1C00)-0x200)/0x200), 14 breakpoints 500..7000 rpm step 500; integer index only (TAB/ABX, no interpolation): entry i used from 500*(i+1) rpm up to the next breakpoint, entry 0 also below 500 rpm
- Output: filter coefficient for AIR_CHARGE_FILT_B_C3 when MODE_FLAGS_53.08 set (ENGINE_LOAD_BD = max(C1,C3) since CAL 8060 = 0)
- Meaning: slower air-charge filter B vs rpm, switch state 53.08 set [strong]
- Used by: CALC_ENGINE_LOAD_9C2E@9c61

| axis | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 232 | 240 | 235 | 224 | 224 | 192 | 184 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| old weight % | 91 | 94 | 92 | 88 | 88 | 75 | 72 | 50 | 50 | 50 | 50 | 50 | 50 | 50 |

#### TBL_CHARGE_FILTER_B2_VS_RPM_81B0 — 0x81B0-0x81BD (14 bytes)
- Type: u8 14 entries, direct index (as 8194)
- Axis: engine speed via GET_DE_NORMALIZED (A = (clamp(DE,0x200..0x1C00)-0x200)/0x200), 14 breakpoints 500..7000 rpm step 500; integer index only (TAB/ABX, no interpolation): entry i used from 500*(i+1) rpm up to the next breakpoint, entry 0 also below 500 rpm
- Output: filter coefficient for AIR_CHARGE_FILT_B_C3 when MODE_FLAGS_53.08 clear
- Meaning: slower air-charge filter B vs rpm, switch state 53.08 clear [strong]
- Used by: CALC_ENGINE_LOAD_9C2E@9c68

| axis | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 224 | 232 | 232 | 240 | 224 | 192 | 184 | 128 | 128 | 128 | 128 | 128 | 128 | 128 |
| old weight % | 88 | 91 | 91 | 94 | 88 | 75 | 72 | 50 | 50 | 50 | 50 | 50 | 50 | 50 |

#### TBL_FUEL_CUT_RPM_COOLANT_A_81BE — 0x81BE-0x81C5 (8 bytes)
- Type: u8 1D, 8 pts, LIB_INTERP1D_U8_STEP32
- Axis: COOLANT_TEMP_B1 code 0..224 step 32 (0 cold .. FF hot; clamped at 0xE0)
- Output: FUEL_CUT_RPM_FB (and FE = max(FB, CAL 8064 = 2094 rpm)), 31.25 rpm/count; compared with DE>>5 in CALC_FUELCUT_RPM_THRESHOLD@bafc -> FUEL_CUT_RPM_HI_19C, resume level 19D = 19C - hyst (CAL 8065..8067)
- Meaning: decel fuel-cut entry rpm vs coolant, MODE_FLAGS_53.08 set; higher when cold [strong]
- Used by: CALC_FUEL_CUT_RPM_BY_COOLANT@ac26 (524 ms slot, INIT_05)

| axis | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 105 | 105 | 99 | 86 | 77 | 75 | 51 | 51 |
| rpm | 3281 | 3281 | 3094 | 2688 | 2406 | 2344 | 1594 | 1594 |

#### TBL_FUEL_CUT_RPM_COOLANT_B_81C6 — 0x81C6-0x81CD (8 bytes)
- Type: u8 1D, 8 pts, LIB_INTERP1D_U8_STEP32
- Axis: COOLANT_TEMP_B1 code 0..224 step 32 (0 cold .. FF hot; clamped at 0xE0)
- Output: FUEL_CUT_RPM_FB (and FE), 31.25 rpm/count; compared with DE>>5 in CALC_FUELCUT_RPM_THRESHOLD@bafc -> FUEL_CUT_RPM_HI_19C, resume level 19D = 19C - hyst (CAL 8065..8067)
- Meaning: decel fuel-cut entry rpm vs coolant, MODE_FLAGS_53.08 clear; higher when cold [strong]
- Used by: CALC_FUEL_CUT_RPM_BY_COOLANT@ac26 (524 ms slot, INIT_05)

| axis | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 111 | 111 | 105 | 92 | 83 | 81 | 57 | 57 |
| rpm | 3469 | 3469 | 3281 | 2875 | 2594 | 2531 | 1781 | 1781 |

#### TBL_FUEL_CUT_RPM_COOLANT_C_81CE — 0x81CE-0x81D5 (8 bytes)
- Type: u8 1D, 8 pts, LIB_INTERP1D_U8_STEP32
- Axis: COOLANT_TEMP_B1 code 0..224 step 32 (0 cold .. FF hot; clamped at 0xE0)
- Output: FUEL_CUT_RPM_ALT1_FC, 31.25 rpm/count; compared with DE>>5 in CALC_FUELCUT_RPM_THRESHOLD@bafc -> FUEL_CUT_RPM_HI_19C, resume level 19D = 19C - hyst (CAL 8065..8067)
- Meaning: decel fuel-cut entry rpm vs coolant, selected in CALC_FUELCUT_RPM_THRESHOLD when 53.01 and 58.80; higher when cold [strong]
- Used by: CALC_FUEL_CUT_RPM_BY_COOLANT@ac26 (524 ms slot, INIT_05)

| axis | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 105 | 105 | 99 | 86 | 77 | 61 | 45 | 45 |
| rpm | 3281 | 3281 | 3094 | 2688 | 2406 | 1906 | 1406 | 1406 |

#### TBL_FUEL_CUT_RPM_COOLANT_D_81D6 — 0x81D6-0x81DD (8 bytes)
- Type: u8 1D, 8 pts, LIB_INTERP1D_U8_STEP32
- Axis: COOLANT_TEMP_B1 code 0..224 step 32 (0 cold .. FF hot; clamped at 0xE0)
- Output: FUEL_CUT_RPM_ALT2_FD, 31.25 rpm/count; compared with DE>>5 in CALC_FUELCUT_RPM_THRESHOLD@bafc -> FUEL_CUT_RPM_HI_19C, resume level 19D = 19C - hyst (CAL 8065..8067)
- Meaning: decel fuel-cut entry rpm vs coolant, selected when 58.08 and 58.40; higher when cold [strong]
- Used by: CALC_FUEL_CUT_RPM_BY_COOLANT@ac26 (524 ms slot, INIT_05)

| axis | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 111 | 111 | 105 | 92 | 83 | 61 | 45 | 45 |
| rpm | 3469 | 3469 | 3281 | 2875 | 2594 | 1906 | 1406 | 1406 |

#### GAPS 0x80FF-0x81DD
- None: every byte of 0x80FF-0x81DD belongs to one of the items above (block sizes 16+8+15, hyst records 8+6+12, six 14-byte rpm tables, three 14-byte filter tables, four 8-byte coolant tables). GET_DE_NORMALIZED clamps to index 13 with fraction 0, so no rpm table reads beyond its 14th byte; STEP32 clamps at 0xE0 (index 7, fraction 0).


## Part P3: 0x81DE-0x824D (fuel / injection scalars, O2 feedback, async pulses)

Units used in this part: injector pulse widths are in **ticks of 2 us**. HC11 TCNT runs at 2 us, and the IC7 PTM is clocked at E/4 = 500 kHz, also 2 us. SCHEDULE_ALL_INJECTOR_TIMERS passes the same D value to both timer types. Fuel correction terms are in **1/4096 of FUEL_CORR_TOTAL** (0x1000 = 1.0). The O2 integrator 0154/0158 is neutral at 0x400 and is added directly. Timer periods:
- main-loop list 9002..9066: 8.19 ms
- RTI flag 3B.0: 8.19 ms
- slot 4 / 3B.5: 262 ms
- 3B.6: 524 ms
- 3C.1: about 2.0 s
- TASK_FLAGS_39.7: once per engine cycle (720 deg).

Injection "phase" = ENGINE_PHASE_0_11 step = 60 deg crank.

Every byte in 0x81DE-0x824D is covered by a referenced item: a scalar, a 16-bit low byte, or an indexed record element. There are **no unreferenced gaps** in this part.

#### CAL_BASE_PW_FACTOR_81DE — 0x81DE (1 byte)
- Type: u8 scalar, factor coded as (A+384)/512 (LIB_MUL_X_BY_FACTOR_SAT_A, range 0.75..1.248).
- Output: INJ_PW_BASE_134 = ENGINE_LOAD_BD*(1+k/256)*factor, where k = 0x7F/0x32/0x9A by variant 5C.
- Meaning: global fuel-scale / injector-size trim. [confirmed]
- Used by: CALC_FINAL_INJ_PULSE_WIDTHS@be3a.

| addr | hex | dec | physical |
|---|---|---|---|
| 81DE | 68 | 104 | x0.953 |

#### Pulse-width limits — 0x81DF-0x81E2 (4 bytes)
- Type: two u16 scalars (ticks).
- Meaning:
  - 81DF: margin subtracted from 3 x ENGINE_PERIOD_CURRENT_E9. E9 is in us per 120 deg, so 3 x E9 read as 2 us ticks is one 720 deg cycle. The result ENGINE_PERIOD_X3_MINUS_500_132 is the maximum injector pulse.
  - 81E1: minimum effective pulse (before dead time) for both banks. It is also the lower bound of the TEN-mode tip-in test pulse max(0x320, 81E1). [confirmed]
- Used by: INIT_05@975b, CHECK_ENGINE_STOPPED_98E7@991c, UPDATE_ENGINE_PERIOD_FROM_CAPTURE@a060 (81DF); CALC_FINAL_INJ_PULSE_WIDTHS@be64/bea1, ASYNC_INJ_TIPIN_PULSE@bf5c (81E1).

| addr | name | hex | dec | physical |
|---|---|---|---|---|
| 81DF | CAL_MAX_PW_PERIOD_MARGIN_81DF | 01F4 | 500 | 1.00 ms |
| 81E1 | CAL_MIN_EFF_PW_81E1 | 01C2 | 450 | 0.90 ms |

#### Injection reference phases — 0x81E3-0x81EB (9 bytes) and 0x824A
- Type: u8 scalars, phase 0..11 (60 deg crank steps), clamped to 11.
- Meaning:
  - SELECT_INJ_TIMING_PHASE_RUN (ba72, every 16 ms slot) picks INJ_TIMING_PHASE_RUN_16C.
  - Phase 81E3 replaces it when the cam/G fault 7C.08 (code 03) is present.
  - Phase 824A is used for start/unsynchronised operation (INJ_TIMING_PHASE_START_16D). [confirmed]
- Used by: UPDATE_INJ_PHASE_AND_DISPATCH@b51e, SELECT_INJ_TIMING_PHASE_RUN@ba72..baa7, SET_INJ_TIMING_PHASE_START@baae.

| addr | name | condition | value |
|---|---|---|---|
| 81E3 | CAL_INJ_PHASE_SYNC_LOST_81E3 | cam signal fault 7C.08 | 3 |
| 81E4 | CAL_INJ_PHASE_RUN_81E4 | not WOT, B1>=0x60, ISC not in idle feedback | 3 |
| 81E5 | CAL_INJ_PHASE_RUN_COLD_81E5 | not WOT, B1<0x60 (48.80 clear) | 5 |
| 81E6 | CAL_INJ_PHASE_RUN_IDLE_81E6 | not WOT, warm, ISC idle feedback (74.20) | 3 |
| 81E7 | CAL_INJ_PHASE_WOT_LOW_81E7 | WOT (4F.01), < 2750 rpm | 5 |
| 81E8 | CAL_INJ_PHASE_WOT_2750_81E8 | WOT, 2750..3750 rpm | 3 |
| 81E9 | CAL_INJ_PHASE_WOT_3750_81E9 | WOT, 3750..4750 rpm | 3 |
| 81EA | CAL_INJ_PHASE_WOT_4750_81EA | WOT, 4750..5750 rpm | 3 |
| 81EB | CAL_INJ_PHASE_WOT_5750_81EB | WOT, >= 5750 rpm | 3 |
| 824A | CAL_INJ_PHASE_START_824A | start / not synchronised | 1 |

#### Fuel-state delay reloads — 0x81EC, 0x81ED, 0x821F, 0x8240, 0x8241, 0x8246, 0x8247
- Type: u8 timer reloads. The decrement rate was found from each counter's decrement routine.
- Meaning: timing constants of the fuel state machine UPDATE_FUEL_MODE_67 (0x01 start, 0x02/0x08 fuel cut, 0x10 decel cut, 0x20/0x40 open loop, 0x80 closed loop). [strong unless noted]
- Used by: INIT_07@b3d0, UPDATE_FUEL_MODE_67@bb7e, UPDATE_FUEL_DELAY_18A_19F@bcdf, UPDATE_FUELCUT_REQ_6B4@bd19, INIT_05@98b0.

| addr | name | hex | dec | counter / rate | physical | meaning |
|---|---|---|---|---|---|---|
| 81EC | CAL_DECELCUT_DASHPOT_DELAY_81EC | 01 | 1 | 018A / 8.19 ms | 8 ms | Held while in state 0x10/0x20 or while ISC dashpot 2C91 > CAL 8A65. Must be 0 for decel-cut condition 68.04 |
| 81ED | CAL_DECELCUT_BLOCK_TIME_81ED | 09 | 9 | 0190 / 262 ms | 2.4 s | Loaded on rising edge of 58.40 at rpm >= FUEL_CUT_RPM_FB. Blocks decel cut |
| 821F | CAL_POWER_ENRICH_DELAY_821F | 13 | 19 | 018F / 262 ms (while 4C.01) | 5.0 s | Delay before open-loop power mode 0x40 at load >= table 8140. No delay at WOT or >= 5250 rpm |
| 8240 | CAL_POSTSTART_DELAY_8240 | 26 | 38 | 0189 / 262 ms | 10.0 s | After start: blocks decel cut. At closed throttle, states 0x20/0x40 are not entered |
| 8241 | CAL_COLD_REVLIMIT_FAULT_TIME_8241 | 39 | 57 | 018E / 2.0 s | 114 s | After start: a coolant sensor fault 7E.01 forces the cold rev limit 806E |
| 8246 | CAL_FUELCUT_REQ_DELAY_8246 | E5 | 229 | 01A0 / 524 ms | 120 s | High airflow (4E.02, or 4E.10 with A/C) while not 58.40/58.80/52.04. Then, with 4E.08/4E.40 and 4B.08, fuel-cut request 6B.10 (state 0x02) [working] |
| 8247 | CAL_HIGHLOAD_HOLD_TIME_8247 | 5B | 91 | 019F / 8.19 ms | 0.75 s | Hold after load >= table 816A (4C.10). Extra decel-cut checks apply while it runs |

#### CAL_FUEL_CORR_MAX_81EE — 0x81EE-0x81EF (2 bytes)
- Type: u16 scalar.
- Meaning: upper clamp of FUEL_CORR_TOTAL_BDF_136 / ACE_138 (0x1000 = 1.0). 0xFFFF means no practical limit. [confirmed]
- Used by: CALC_TOTAL_FUEL_CORRECTIONS@c1a5, c1f7.

| addr | hex | dec | physical |
|---|---|---|---|
| 81EE | FFFF | 65535 | x16.0 |

#### Hot-restart selection thresholds — 0x81F0-0x81F6 (7 bytes)
- Type: two u16 thresholds on FAN_TEMP_SENSOR_RAW10_B2 (10-bit ADC, low = hot) and three u8 breakpoints on INTAKE_AIR_TEMP_B5 (code, 0 cold .. FF hot).
- Meaning: in start or stall, INIT_AFTERSTART_ENRICH chooses the source of AFTERSTART_ENRICH_13F:
  - If B2 <= 484 (hot restart), it uses a 4-byte table indexed by IAT band: 8332 normally, 8336 if B2 <= 380. The byte value x32 is stored in 1/4096 units.
  - Otherwise it uses the coolant STEP32 table 82C7/82CF.

  The IAT index is 0 below 0x90, 1 for 0x90..0x9F, 2 for 0xA0..0xB7, and 3 from 0xB8. [strong]
- Used by: INIT_AFTERSTART_ENRICH@c27a..c29a.

| addr | name | hex | dec | meaning |
|---|---|---|---|---|
| 81F0 | CAL_HOTRESTART_B2_THR_81F0 | 01E4 | 484 | B2 <= 484 -> hot-restart enrichment |
| 81F2 | CAL_HOTRESTART_B2_THR2_81F2 | 017C | 380 | B2 <= 380 -> table 8336 instead of 8332 |
| 81F4 | CAL_HOTRESTART_IAT_THR_81F4 | 90 | 144 | IAT breakpoint 1 |
| 81F5 | CAL_HOTRESTART_IAT_THR_E1_81F5 | A0 | 160 | IAT breakpoint 2 |
| 81F6 | CAL_HOTRESTART_IAT_THR_E2_81F6 | B8 | 184 | IAT breakpoint 3 |

#### Transient enrichment scalars — 0x81F7-0x81FC, 0x824B-0x824D
- Type: u8 or u16 scalars.
- Meaning:
  - ACCEL_ENRICH_145 = (min(C7, 81F8) - 81F9) * (TBL 82EF[ECT] + ACCEL_ENRICH_COLD_GAIN_146) / (81F8 - 81F9). Units are 1/128 of total, so at full rate the enrichment equals the gain.
  - DECEL_ENLEAN_148 is the same with C8, 81FB/81FC and TBL 82F7.
  - The decay values are applied once per engine cycle (TASK_FLAGS_39.7).
  - The load-switch step 824B fires on a rising edge of 7A.80 (A/C allowed) or 53.20, only when coolant is 0x40 <= B1 < 0x80. [confirmed]
- Used by: CALC_ACCEL_ENRICH@c2eb, DECAY_ACCEL_COLD_GAIN@c34a, CALC_DECEL_ENLEAN@c362, DECAY_EVENT_ENRICH@c412, UPDATE_LOAD_SWITCH_ENRICH@c3d8.

| addr | name | hex | dec | physical |
|---|---|---|---|---|
| 81F7 | CAL_EVENT_ENRICH_DECAY_81F7 | 21 | 33 | -33/4096 (0.81 %) of EVENT_ENRICH_14F per cycle |
| 81F8 | CAL_ACCEL_ENRICH_RATE_MAX_81F8 | 2C | 44 | C7 clamp |
| 81F9 | CAL_ACCEL_ENRICH_RATE_MIN_81F9 | 04 | 4 | C7 dead band |
| 81FA | CAL_ACCEL_COLD_GAIN_DECAY_81FA | 20 | 32 | -1/8 count of 0146 per cycle |
| 81FB | CAL_DECEL_ENLEAN_RATE_MAX_81FB | 2C | 44 | C8 clamp |
| 81FC | CAL_DECEL_ENLEAN_RATE_MIN_81FC | 04 | 4 | C8 dead band |
| 824B | CAL_LOAD_SWITCH_ENRICH_STEP_824B | 12 | 18 | 14C = 18*32 = 576/4096 = +14.1 % |
| 824C | CAL_LOAD_SWITCH_ENRICH_DECAY_824C | 000A | 10 | -10/4096 per cycle (about 58 cycles) |

#### CAL_O2_FB_STEP_81FD — 0x81FD-0x8208 (12 bytes, 3 x [u16 I-step, u16 P-skip])
- Type: record of three u16 pairs, selected by index. X = 81FD (I-step, on each O2 step tick 6C.04) or 81FF (P-skip, on O2 switch 5F.08), then +4 at closed throttle (57.20), and +4 more when IC3 switch 53.20 and coolant 4A.80 (B1 >= 0xB0) are both set.
- Output: O2_FB_CORR_BANK_BDF_154 / ACE_158 (0x400 neutral, in 1/4096 of total). The step is subtracted when the sensor is rich (5F.01) and added when lean. 81FD is also the ramp rate of the O2 response-test ramp (6C.02). [confirmed]
- Used by: CALC_O2_FB_CORR_BDF@c556/c5ce/c5d7, UPDATE_O2_FEEDBACK_BANK2_158@c65b/c6d5/c6de.

| condition | I-step addr | I-step | P-skip addr | P-skip |
|---|---|---|---|---|
| base | 81FD | 16 (0.39 %) | 81FF | 144 (3.5 %) |
| closed throttle 57.20 | 8201 | 8 (0.20 %) | 8203 | 96 (2.3 %) |
| 57.20 && 53.20 && 4A.80 | 8205 | 8 (0.20 %) | 8207 | 96 (2.3 %) |

#### O2 closed-loop limits and options — 0x8209-0x821A (18 bytes)
- Type: u8 and u16 scalars.
- Meaning:
  - Closed loop is enabled only when the warm-up enrichment gain 013C (map 833C) is <= 8209, with hysteresis 820A.
  - The integrator is clamped to 820D..820B, or to ..820F during the response test.
  - The snapshot/restore feature is effectively disabled: the snapshot clamp is fixed to 0x400..0x400 and the restore timer 8211 = 0.
  - The PRC-related step and preset act when the pressure-regulator-control solenoid (PIA PB4) changes. [confirmed; 8217/8219 meaning working]
- Used by: UPDATE_O2_FEEDBACK_ENABLE_FLAGS@c737, CALC_O2_FB_CORR_BDF@c52b, UPDATE_O2_FEEDBACK_BANK2_158@c630, UPDATE_O2_FB_HOLD@c4e2, SET_O2_FB_RESTORE_TIMER_191@c7f4, APPLY_O2_ADAPTIVE_BANK1/2@ca55/cad1.

| addr | name | hex | dec | physical |
|---|---|---|---|---|
| 8209 | CAL_O2_CL_ENRICH_THRESH_8209 | 12 | 18 | CL allowed if 013C <= 18 |
| 820A | CAL_O2_CL_ENRICH_HYST_820A | 04 | 4 | released at 013C > 22 |
| 820B | CAL_O2_FB_MAX_820B | 07F8 | 2040 | +24.8 % |
| 820D | CAL_O2_FB_MIN_820D | 0000 | 0 | -25.0 % |
| 820F | CAL_O2_FB_RAMP_MAX_820F | 0668 | 1640 | +14.8 % (response-test ramp) |
| 8211 | CAL_O2_FB_RESTORE_TIME_8211 | 00 | 0 | restore timer (2 s units), disabled |
| 8212 | CAL_O2_FB_RESTORE_OFFSET_8212 | 00 | 0 | offset on restored value |
| 8213 | CAL_O2_FB_SAVE_MAX_8213 | 0400 | 1024 | snapshot max = neutral |
| 8215 | CAL_O2_FB_SAVE_MIN_8215 | 0400 | 1024 | snapshot min = neutral |
| 8217 | CAL_O2_FB_PRC_OFF_STEP_8217 | 0198 | 408 | +10.0 % step when PRC switches off |
| 8219 | CAL_O2_FB_PRESET_PRC_8219 | 0338 | 824 | preset -4.9 % (CL start, PRC on, sensor rich) |

#### O2 adaptive learning — 0x821B-0x821E (4 bytes)
- Type: u8 scalars.
- Meaning:
  - Learning starts after the delay 821B (counter 0168, 262 ms slot). The delay is held while either bank is open loop, rpm >= 2000, the engine is cold, PRC is on, or a sensor fault is present.
  - Each update averages 0154>>3 (0x80 neutral, 1 count = 8/4096 = 0.195 %) and airflow BB>>4 over 821C O2 switch events.
  - The result is clamped to 821E..821D and stored in KAM 07/0B. [confirmed]
- Used by: INIT_07@b472/b478, UPDATE_O2_LEARN_DELAY_168@caea, LEARN_O2_ADAPTIVE_BANK1@c808, LEARN_O2_ADAPTIVE_BANK2@c8fd.

| addr | name | hex | dec | physical |
|---|---|---|---|---|
| 821B | CAL_O2_LEARN_DELAY_821B | 26 | 38 | 10.0 s |
| 821C | CAL_O2_LEARN_SAMPLES_821C | 0A | 10 | samples per average |
| 821D | CAL_O2_LEARN_MAX_821D | CC | 204 | +14.8 % |
| 821E | CAL_O2_LEARN_MIN_821E | 19 | 25 | -20.1 % |

#### CAL_ASYNC_FCUT_RECOVER_PW_MAX_8220 — 0x8220-0x8221 (2 bytes)
- Type: u16 scalar (ticks). It is used >>5 against the 8-bit ASYNC_INJ_PW_FCUT_RECOVER_192, which is in 32-tick units.
- Meaning: upper limit of the all-injector async pulse fired on throttle opening during decel fuel cut. The pulse itself is TBL 8286[rpm] x TBL 828C[ECT]. [confirmed]
- Used by: CALC_ASYNC_PW_FCUT_RECOVER@bf97.

| addr | hex | dec | physical |
|---|---|---|---|
| 8220 | 01A8 | 424 | 13 x 32 = 416 ticks = 0.83 ms effective |

#### CAL_ASYNC_ACCEL_PARAMS_8222 — 0x8222-0x8231 (16 bytes, 4 records x 4 bytes)
- Type: record table [rate threshold, gain, offset, max].
- Axes / selection:
  - 58.80 set: 8222.
  - Otherwise, 58.40 clear: 822E.
  - Otherwise, vehicle moving (52.04): 8226.
  - Otherwise: 822A.
- Inputs: TPS_DELTA_D4 / TPS_DELTA_PREV_D5 (TPS change per 8 ms, 0x80 offset) and TPS_8BIT_PREV_D3.
- Output:
  - Both D5-0x80 and D4-0x80 must exceed thr.
  - r = min(max, ((D4-0x80)*gain/D3 >> 1) + offset).
  - Pulse = TBL 826E/8276/827E[B1>>5] * r >> 3 ticks, fired on all 6 injectors if >= 8233, inside window 8232 and subject to the rpm holdoff TBL 8294.
- Meaning: asynchronous acceleration (tip-in) injection. [confirmed]
- Used by: ASYNC_INJ_ACCEL_PULSE@c064..c0c5.

| record | condition | thr | gain | offset | max |
|---|---|---|---|---|---|
| 8222 | 58.80 | 8 | 204 | 38 | 66 |
| 8226 | 58.40 && moving (52.04) | 8 | 204 | 38 | 66 |
| 822A | 58.40 && stationary | 6 | 204 | 38 | 66 |
| 822E | neither 58.80 nor 58.40 | 8 | 204 | 38 | 66 |

#### Async injection timing scalars — 0x8232-0x8238, 0x8249
- Type: u8 and u16 scalars.
- Meaning: window, minimum, delay and width constants for the all-injector asynchronous pulses (accel, start prime, tip-in). [confirmed]
- Used by: ASYNC_INJ_ACCEL_PULSE@c09d/c0f0, ASYNC_INJ_TIPIN_PULSE@bf33/bf7f, ASYNC_INJ_START_PRIME@bff1/c018.

| addr | name | hex | dec | physical / meaning |
|---|---|---|---|---|
| 8232 | CAL_ASYNC_ACCEL_WINDOW_8232 | 06 | 6 | 49 ms window for async accel pulses |
| 8233 | CAL_ASYNC_ACCEL_MIN_PW_8233 | 0260 | 608 | 1.22 ms minimum accel pulse |
| 8235 | CAL_ASYNC_INHIBIT_TIME_8235 | 3D | 61 | 0.50 s inhibit (019B) after falling edge of 58.80 |
| 8236 | CAL_START_PRIME_MIN_PW_8236 | 0384 | 900 | 1.8 ms minimum start-prime pulse |
| 8238 | CAL_START_PRIME_DELAY_8238 | 12 | 18 | 147 ms from starter signal 55.01 rising to start prime |
| 8249 | CAL_TIPIN_ASYNC_PW_8249 | 1F | 31 | 31 x 32 = 992 ticks = 1.98 ms tip-in pulse (throttle leaves idle, not in decel cut) |

#### CAL_PRIME_PULSE_PW_8239 — 0x8239-0x823A (2 bytes)
- Type: u16 scalar (ticks).
- Meaning: fixed all-injector pulse fired on the rising edge of 58.20 (decoded PIA PA2/PA3 input) at idle (57.80) with a warm engine (48.40), not in decel cut. [strong]
- Used by: ASYNC_INJ_PRIME_PULSE@baf1.

| addr | hex | dec | physical |
|---|---|---|---|
| 8239 | 08CA | 2250 | 4.5 ms |

#### Cranking pulse constants — 0x823B-0x823F (5 bytes)
- Type: u16 and u8 scalars.
- Meaning:
  - In RTI split mode the cranking half-width 0126 is issued in chunks of at most 823B, each fired as 2*chunk + dead time, every 823D RTI ticks.
  - The full cranking PW lasts 823E x 262 ms. This counter only runs when B1 >= 0xA0. After that the PW is multiplied by 823F/128. [confirmed]
- Used by: UPDATE_CRANK_SPLIT_PULSES_RTI@b7ce..b7f1, INIT_07@b4af, UPDATE_CRANK_PW_FULL_COUNTER@beee, CALC_CRANK_PULSE_WIDTH@bedb.

| addr | name | hex | dec | physical |
|---|---|---|---|---|
| 823B | CAL_CRANK_SPLIT_CHUNK_823B | 07D0 | 2000 | chunk pulse up to 4000 ticks = 8 ms |
| 823D | CAL_CRANK_SPLIT_INTERVAL_823D | 03 | 3 | 12.3 ms between chunks |
| 823E | CAL_CRANK_PW_FULL_TIME_823E | 0C | 12 | 3.1 s (was INJ_TRANSIENT_COUNTER_RELOAD_823E) |
| 823F | CAL_CRANK_PW_REDUCED_FACTOR_823F | 4C | 76 | x0.594 (was INJ_BASE_SCALE_FACTOR_823F) |

#### Per-bank injection cut — 0x8242-0x8245 (4 bytes)
- Type: u8 mode bytes and u8 timer reloads.
- Meaning: UPDATE_BANK_FUEL_CUT_TEST (main loop, 8.19 ms) cuts one bank when all of these hold:
  - 1000..7000 rpm (45.08 && !45.10)
  - warm engine (48.40)
  - 58.40 set
  - TPS >= 0x28 (4F.04)
  - no coolant, IAT, TPS, airflow-meter or knock fault

  The request comes from the decoded PIA PA2/PA3 two-bit input:
  - mode 2: cut on 58.08 or 58.20
  - other nonzero modes: cut on 58.20 only
  - 0: off

  The timer is loaded on the rising edge of the request, so a cut lasts at most 295 ms. This is probably A/T shift torque reduction requested by the TCM. [strong; purpose working]
- Used by: UPDATE_BANK_FUEL_CUT_TEST@bda4/bdbd/bdde/bdfe.

| addr | name | hex | dec | physical |
|---|---|---|---|---|
| 8242 | CAL_BANK_CUT_MODE_BDF_8242 | 01 | 1 | bank B/D/F cut on 58.20 |
| 8243 | CAL_BANK_CUT_MODE_ACE_8243 | 02 | 2 | bank A/C/E cut on 58.08 or 58.20 |
| 8244 | CAL_BANK_CUT_MAX_TIME_BDF_8244 | 24 | 36 | 295 ms (018C) |
| 8245 | CAL_BANK_CUT_MAX_TIME_ACE_8245 | 24 | 36 | 295 ms (018D) |

#### CAL_RPM_ENRICH_ENABLE_53_8248 — 0x8248 (1 byte)
- Type: u8 enable flag.
- Meaning: when IC3 switch 53.01 is set, rpm enrichment (RPM_ENRICH_14B, TBL 8307) is computed only if this byte is nonzero. The value 0 disables it in that case. [confirmed]
- Used by: CALC_RPM_ENRICH@c3ae.

| addr | hex | dec |
|---|---|---|
| 8248 | 00 | 0 |

Notes:
- cal_refs lists `bf2b ASYNC_INJ_TIPIN_PULSE BRCLR` for 8249. That entry comes from the listing comment, not a real operand. The real read is at bf7f.
- 8201/8203/8205/8207, 8223-8225, 8227-8229, 822B-822D and 822F-8231 are reached only through X+offset indexing. They are listed as elements above.
- The tables these scalars depend on lie outside this part: 82C7/82CF, 82E7, 82EF, 82F7, 82FF, 8266, 826E/8276/827E, 8286/828C, 8294, 8307, 8332/8336, 833C, 8140, 816A, 8A65.


## Part P4: 0x824E-0x8475 (fuel enrichment tables, warm-up maps, bank/power trim map)

Common units in this part: the fuel correction sum in CALC_TOTAL_FUEL_CORRECTIONS (c143) uses 0x1000 = 1.0. The terms WARMUP_13A, ACCEL_145, DECEL_148, RPM_14B and the bank trims 151/152 enter it x32, so 1 count = 1/128 = 0.78 %. The bank trims are neutral at 0x20. AFTERSTART_13F, EVENT_14F and LOADSW_14C enter it x1 (1/4096). "ECT" is COOLANT_TEMP_B1: the code runs 0 (cold) to FF (hot) and has no known degC scale. Injector timer ticks are taken as 2 us (strong, but see the g3 time-base note). Main-loop decays run once per 8.192 ms tick.

#### TBL_CRANK_PW_BY_ECT_824E — 0x824E-0x825D (16 bytes)
- Type: u16 1D table, 8 points (8 words). Read through LIB_INTERP1D_U16_BY_COOLANT_B1 (fe83), which clamps to 0xE0 and uses steps of 32.
- X axis: COOLANT_TEMP_B1 at codes 0,32,..,224.
- Output: INJ_PW_CRANK_HALF_126 = v/2 x f(CC) x f(CC) x 2, where f is BARO_CORR_FACTOR_CC with 0x80 = 1.0. Once CRANK_PW_FULL_COUNTER_18B reaches 0 it is also multiplied by CAL 823F (x0.59). The cranking pulse is 2 x 0126 + dead time, so nominally 2 x v ticks.
- Meaning: cranking injection pulse width against coolant temperature [confirmed].
- Used by: CALC_CRANK_PULSE_WIDTH@bec2 (only below RPM band 38.0).

| ECT code | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| raw (ticks) | 42000 | 33750 | 16250 | 8750 | 5000 | 3000 | 2000 | 2000 |
| total crank PW ms (2*v*2us) | 168.0 | 135.0 | 65.0 | 35.0 | 20.0 | 12.0 | 8.0 | 8.0 |

#### TBL_START_INJ_COUNT_825E — 0x825E-0x8265 (8 bytes)
- Type: u8 step table, 8 entries, no interpolation. The index is min(B1,0xE0)*8>>8 = B1/32 (TAB after MUL).
- X axis: COOLANT_TEMP_B1 bands of 32 codes.
- Output: INJ_START_EVENT_COUNT_16B (start-mode injection events left, counted down per dispatch).
- Meaning: number of start-mode (simultaneous) injection events against coolant [confirmed]. 0x8265 is the last element (Ghidra DAT_8265 is an indexed read).
- Used by: UPDATE_INJ_PHASE_AND_DISPATCH@b502 (from the TIC1 ISR, START mode 67.0).

| ECT band | 0-31 | 32-63 | 64-95 | 96-127 | 128-159 | 160-191 | 192-223 | 224-255 |
|---|---|---|---|---|---|---|---|---|
| events | 12 | 6 | 5 | 5 | 3 | 3 | 3 | 3 |

#### TBL_START_PRIME_PW_8266 — 0x8266-0x826D (8 bytes)
- Type: u8 1D table, 8 points, LIB_INTERP1D_U8_STEP32.
- X axis: COOLANT_TEMP_B1 at 0..224.
- Output: START_PRIME_PW_199 = 2*v (saturating). ASYNC_INJ_START_PRIME@c012 fires all 6 injectors with D = 199*64 ticks, so PW = v*128 ticks = v*256 us. The pulse is suppressed if it is below CAL 8236 (900 ticks) and with 43.4 or flood-clear 4F.3.
- Meaning: all-injector prime pulse at start against coolant. It is zero at the cold end (code < 32..64) [confirmed].
- Used by: CALC_START_PRIME_PW@c035.

| ECT code | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 0 | 0 | 127 | 136 | 78 | 47 | 31 | 31 |
| PW ms | 0.0 | 0.0 | 32.5 | 34.8 | 20.0 | 12.0 | 7.9 | 7.9 |

#### TBL_ASYNC_ACCEL_ECT_826E — 0x826E-0x8275 (8 bytes)
- Type: u8 step table, 8 entries, no interpolation. The index is min(B1,0xE0)>>5.
- X axis: COOLANT_TEMP_B1 bands of 32.
- Output: async accel pulse PW = v * TMP_Y_24 >> 3 ticks. TMP_Y_24 = min((p[1]*(D4-0x80)/D3)>>1 + p[2], p[3]), where p is a parameter set 8222/8226/822A/822E. The pulse fires on all 6 injectors only if PW >= CAL 8233 (0x260).
- Meaning: coolant multiplier for the asynchronous acceleration injection; this table is used when 58.7 set (53.08 && !53.04) [strong]. The last element 0x8275 carries an indexed-read DAT label.
- Used by: ASYNC_INJ_ACCEL_PULSE@c0d6.

| ECT band | 0-31 | 32-63 | 64-95 | 96-127 | 128-159 | 160-191 | 192-223 | 224-255 |
|---|---|---|---|---|---|---|---|---|
| value | 255 | 255 | 230 | 224 | 162 | 128 | 128 | 128 |

#### TBL_ASYNC_ACCEL_ECT_B_8276 — 0x8276-0x827D (8 bytes)
- Type: u8 step table, 8 entries, no interpolation. The index is min(B1,0xE0)>>5.
- X axis: COOLANT_TEMP_B1 bands of 32.
- Output: async accel pulse PW = v * TMP_Y_24 >> 3 ticks. TMP_Y_24 = min((p[1]*(D4-0x80)/D3)>>1 + p[2], p[3]), where p is a parameter set 8222/8226/822A/822E. The pulse fires on all 6 injectors only if PW >= CAL 8233 (0x260).
- Meaning: coolant multiplier for the asynchronous acceleration injection; this table is used when 58.7 clear, 58.6 set (running after start) [strong]. The last element 0x827D carries an indexed-read DAT label.
- Used by: ASYNC_INJ_ACCEL_PULSE@c0dd.

| ECT band | 0-31 | 32-63 | 64-95 | 96-127 | 128-159 | 160-191 | 192-223 | 224-255 |
|---|---|---|---|---|---|---|---|---|
| value | 255 | 255 | 230 | 224 | 162 | 128 | 102 | 102 |

#### TBL_ASYNC_ACCEL_ECT_C_827E — 0x827E-0x8285 (8 bytes)
- Type: u8 step table, 8 entries, no interpolation. The index is min(B1,0xE0)>>5.
- X axis: COOLANT_TEMP_B1 bands of 32.
- Output: async accel pulse PW = v * TMP_Y_24 >> 3 ticks. TMP_Y_24 = min((p[1]*(D4-0x80)/D3)>>1 + p[2], p[3]), where p is a parameter set 8222/8226/822A/822E. The pulse fires on all 6 injectors only if PW >= CAL 8233 (0x260).
- Meaning: coolant multiplier for the asynchronous acceleration injection; this table is used when 58.7 and 58.6 clear [strong]. The last element 0x8285 carries an indexed-read DAT label.
- Used by: ASYNC_INJ_ACCEL_PULSE@c0e4.

| ECT band | 0-31 | 32-63 | 64-95 | 96-127 | 128-159 | 160-191 | 192-223 | 224-255 |
|---|---|---|---|---|---|---|---|---|
| value | 255 | 255 | 230 | 224 | 162 | 128 | 128 | 128 |

#### TBL_FCUT_RECOVER_PW_RPM_8286 — 0x8286-0x828B (6 bytes)
- Type: u8 1D table, 6 points, LIB_INTERP1D_U8. The input is (clamp(DE,..0xC00)-0x200)>>1, so the index is (DE-0x200)/0x200.
- X axis: ENGINE_SPEED_DE at 500,1000,..,3000 rpm.
- Output: rpm factor F1 in ASYNC_INJ_PW_FCUT_RECOVER_192 = max(CAL 8220>>5 (=13), F1*F2/64), where F2 = TBL 828C. Note: the code at bfd5 (CMPA; BCC) takes the larger value, so the limit is a floor, not a cap. The pulse is 192*32 ticks.
- Meaning: rpm factor of the all-injector pulse fired when the 57.7 (idle switch candidate) falling edge occurs in decel fuel cut, i.e. fuel-cut recovery/tip-in [strong]. It is flat (31) in this calibration.
- Used by: CALC_ASYNC_PW_FCUT_RECOVER@bfb9.

| rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 |
|---|---|---|---|---|---|---|
| value | 31 | 31 | 31 | 31 | 31 | 31 |

#### TBL_FCUT_RECOVER_PW_ECT_828C — 0x828C-0x8293 (8 bytes)
- Type: u8 1D table, 8 points, LIB_INTERP1D_U8_STEP32.
- X axis: COOLANT_TEMP_B1 at 0..224.
- Output: factor F2. ASYNC_INJ_PW_FCUT_RECOVER_192 = max(13, F1*F2/64). With F1 = 31 the pulse is 31*F2/64*32 ticks (ms column below, at 2 us/tick).
- Meaning: coolant factor of the fuel-cut-recovery async pulse [strong].
- Used by: CALC_ASYNC_PW_FCUT_RECOVER@bfc3.

| ECT code | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 144 | 128 | 112 | 96 | 88 | 64 | 64 | 64 |
| PW ms (F1=31) | 4.42 | 3.97 | 3.46 | 2.94 | 2.69 | 1.98 | 1.98 | 1.98 |

#### TBL_ASYNC_ACCEL_INTERVAL_8294 — 0x8294-0x82A1 (14 bytes)
- Type: u8 1D table, 14 points, LIB_INTERP1D_U8 over GET_DE_NORMALIZED.
- X axis: rpm 500..7000 in 500 rpm steps.
- Output: ASYNC_ACCEL_INJ_INTERVAL_196, which reloads the holdoff counter 0198. That counter is decremented once per main-loop tick (8.192 ms).
- Meaning: minimum interval between asynchronous acceleration injections against rpm [strong].
- Used by: CALC_ASYNC_ACCEL_INTERVAL@c115.

| rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| ticks | 29 | 15 | 10 | 7 | 6 | 5 | 4 | 4 | 3 | 3 | 3 | 2 | 2 | 2 |
| ms | 238 | 123 | 82 | 57 | 49 | 41 | 33 | 33 | 25 | 25 | 25 | 16 | 16 | 16 |

#### TBL_INJ_DEADTIME_VS_VBATT_82A2 — 0x82A2-0x82AB (10 bytes)
- Type: u8 1D table, 10 points, LIB_INTERP1D_U8. The input is (clamp(B8,0x43..0xD3)-0x43)*16.
- X axis: BATTERY_VOLTAGE_B8 raw ADC code 0x43 + 16k (67..211). No volt scale is known.
- Output: INJ_DEAD_TIME_128 = v*8 ticks (D>>5). It is added to every synchronous and cranking pulse.
- Meaning: injector dead time (latency) against battery voltage [confirmed].
- Used by: CALC_INJ_DEAD_TIME@bf1c.

| B8 code | 67 | 83 | 99 | 115 | 131 | 147 | 163 | 179 | 195 | 211 |
|---|---|---|---|---|---|---|---|---|---|---|
| value | 255 | 225 | 139 | 102 | 77 | 61 | 47 | 40 | 32 | 26 |
| dead time us (v*8*2us) | 4080 | 3600 | 2224 | 1632 | 1232 | 976 | 752 | 640 | 512 | 416 |

#### TBL_WARMUP_BY_LOAD_82AC — 0x82AC-0x82B4 (9 bytes)
- Type: u8 1D table, 9 points, LIB_INTERP1D_U8. The input is clamp(BD,..0xC00)-0x400, so the index is BD high byte - 4.
- X axis: ENGINE_LOAD_BD = 0x0400..0x0C00 in steps of 0x100 (raw load units; BD>>5 = load8).
- Output: multiplier for the warm-up gain, 0x20 = x1.0. WARMUP_ENRICH_13A = min(v*WARMUP_ENRICH_013C>>5, 2*WARMUP_ENRICH_LIMIT_13D).
- Meaning: load dependence of the warm-up enrichment; this variant is used when 58.6 set (running after start) [strong].
- Used by: CALC_WARMUP_ENRICH@c241.

| BD | 0x400 | 0x500 | 0x600 | 0x700 | 0x800 | 0x900 | 0xA00 | 0xB00 | 0xC00 |
|---|---|---|---|---|---|---|---|---|---|
| value | 32 | 32 | 32 | 32 | 64 | 96 | 128 | 192 | 192 |
| factor | 1.00 | 1.00 | 1.00 | 1.00 | 2.00 | 3.00 | 4.00 | 6.00 | 6.00 |

#### TBL_WARMUP_BY_LOAD_B_82B5 — 0x82B5-0x82BD (9 bytes)
- Type: u8 1D table, 9 points, LIB_INTERP1D_U8. The input is clamp(BD,..0xC00)-0x400, so the index is BD high byte - 4.
- X axis: ENGINE_LOAD_BD = 0x0400..0x0C00 in steps of 0x100 (raw load units; BD>>5 = load8).
- Output: multiplier for the warm-up gain, 0x20 = x1.0. WARMUP_ENRICH_13A = min(v*WARMUP_ENRICH_013C>>5, 2*WARMUP_ENRICH_LIMIT_13D).
- Meaning: load dependence of the warm-up enrichment; this variant is used when 58.6 clear, 58.7 set [strong].
- Used by: CALC_WARMUP_ENRICH@c248.

| BD | 0x400 | 0x500 | 0x600 | 0x700 | 0x800 | 0x900 | 0xA00 | 0xB00 | 0xC00 |
|---|---|---|---|---|---|---|---|---|---|
| value | 32 | 48 | 48 | 48 | 64 | 96 | 128 | 192 | 192 |
| factor | 1.00 | 1.50 | 1.50 | 1.50 | 2.00 | 3.00 | 4.00 | 6.00 | 6.00 |

#### TBL_WARMUP_BY_LOAD_C_82BE — 0x82BE-0x82C6 (9 bytes)
- Type: u8 1D table, 9 points, LIB_INTERP1D_U8. The input is clamp(BD,..0xC00)-0x400, so the index is BD high byte - 4.
- X axis: ENGINE_LOAD_BD = 0x0400..0x0C00 in steps of 0x100 (raw load units; BD>>5 = load8).
- Output: multiplier for the warm-up gain, 0x20 = x1.0. WARMUP_ENRICH_13A = min(v*WARMUP_ENRICH_013C>>5, 2*WARMUP_ENRICH_LIMIT_13D).
- Meaning: load dependence of the warm-up enrichment; this variant is used when 58.6 and 58.7 clear [strong].
- Used by: CALC_WARMUP_ENRICH@c24f.

| BD | 0x400 | 0x500 | 0x600 | 0x700 | 0x800 | 0x900 | 0xA00 | 0xB00 | 0xC00 |
|---|---|---|---|---|---|---|---|---|---|
| value | 32 | 32 | 32 | 32 | 64 | 96 | 128 | 128 | 128 |
| factor | 1.00 | 1.00 | 1.00 | 1.00 | 2.00 | 3.00 | 4.00 | 4.00 | 4.00 |

#### TBL_AFTERSTART_BY_ECT_82C7 — 0x82C7-0x82CE (8 bytes)
- Type: u8 1D table, 8 points, LIB_INTERP1D_U8_STEP32.
- X axis: COOLANT_TEMP_B1 at 0..224.
- Output: AFTERSTART_ENRICH_13F = (v:frac)>>2 = v*64/4096, i.e. 1 count = 1.5625 %. It is set while in start mode or stalled, and is used when FAN_TEMP_SENSOR_RAW10_B2 > CAL 81F0 (no hot restart).
- Meaning: initial after-start enrichment against coolant; this variant is used when MODE_FLAGS_53.3 is set (53.3 = IC3 alternate-table switch, P/N or A/T range candidate) [strong].
- Used by: INIT_AFTERSTART_ENRICH@c2a7.

| ECT code | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 82 | 67 | 38 | 19 | 14 | 1 | 1 | 6 |
| enrich % | 128 | 105 | 59 | 30 | 22 | 2 | 2 | 9 |

#### TBL_AFTERSTART_BY_ECT_B_82CF — 0x82CF-0x82D6 (8 bytes)
- Type: u8 1D table, 8 points, LIB_INTERP1D_U8_STEP32.
- X axis: COOLANT_TEMP_B1 at 0..224.
- Output: AFTERSTART_ENRICH_13F = (v:frac)>>2 = v*64/4096, i.e. 1 count = 1.5625 %. It is set while in start mode or stalled, and is used when FAN_TEMP_SENSOR_RAW10_B2 > CAL 81F0 (no hot restart).
- Meaning: initial after-start enrichment against coolant; this variant is used when MODE_FLAGS_53.3 is clear (53.3 = IC3 alternate-table switch, P/N or A/T range candidate) [strong].
- Used by: INIT_AFTERSTART_ENRICH@c2ae.

| ECT code | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 82 | 67 | 51 | 32 | 30 | 1 | 1 | 6 |
| enrich % | 128 | 105 | 80 | 50 | 47 | 2 | 2 | 9 |

#### TBL_AFTERSTART_DECAY_82D7 — 0x82D7-0x82DE (8 bytes)
- Type: u8 step table, 8 entries, no interpolation. The index is min(B4,0xE0)*8>>8.
- X axis: COOLANT_TEMP_AT_START_B4 bands of 32.
- Output: decrement of AFTERSTART_ENRICH_13F (1/4096 units) per main-loop call (8.192 ms) outside start mode.
- Meaning: after-start enrichment decay rate against coolant at start; this variant is used when 53.3 is set [confirmed]. The last element 0x82DE has an indexed-read DAT label.
- Used by: DECAY_AFTERSTART_ENRICH@c2cd.

| start ECT band | 0-31 | 32-63 | 64-95 | 96-127 | 128-159 | 160-191 | 192-223 | 224-255 |
|---|---|---|---|---|---|---|---|---|
| step | 16 | 16 | 6 | 6 | 6 | 6 | 8 | 8 |

#### TBL_AFTERSTART_DECAY_B_82DF — 0x82DF-0x82E6 (8 bytes)
- Type: u8 step table, 8 entries, no interpolation. The index is min(B4,0xE0)*8>>8.
- X axis: COOLANT_TEMP_AT_START_B4 bands of 32.
- Output: decrement of AFTERSTART_ENRICH_13F (1/4096 units) per main-loop call (8.192 ms) outside start mode.
- Meaning: after-start enrichment decay rate against coolant at start; this variant is used when 53.3 is clear [confirmed]. The last element 0x82E6 has an indexed-read DAT label.
- Used by: DECAY_AFTERSTART_ENRICH@c2d4.

| start ECT band | 0-31 | 32-63 | 64-95 | 96-127 | 128-159 | 160-191 | 192-223 | 224-255 |
|---|---|---|---|---|---|---|---|---|
| step | 16 | 16 | 8 | 8 | 8 | 8 | 8 | 8 |

#### TBL_EVENT_ENRICH_82E7 — 0x82E7-0x82EE (8 bytes)
- Type: u8 1D table, 8 points, LIB_INTERP1D_U8_STEP32.
- X axis: COOLANT_TEMP_B1 at 0..224.
- Output: EVENT_ENRICH_14F = v*32/4096, i.e. 0.78 %/count. It decays by CAL 81F7 (33/4096) per main-loop tick.
- Meaning: enrichment loaded on the rising edge of 58.6 (end of the start phase) when 57.7 is set and 014F = 0, below RPM band 38.2 [working].
- Used by: UPDATE_EVENT_ENRICH@c46f.

| ECT code | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 82 | 69 | 51 | 32 | 21 | 0 | 0 | 0 |
| enrich % | 64.1 | 53.9 | 39.8 | 25.0 | 16.4 | 0.0 | 0.0 | 0.0 |

#### TBL_ACCEL_GAIN_82EF — 0x82EF-0x82F6 (8 bytes)
- Type: u8 1D table, 8 points, LIB_INTERP1D_U8_STEP32.
- X axis: COOLANT_TEMP_B1 at 0..224.
- Output: ACCEL_ENRICH_145 = (min(C7,81F8)-81F9) * (v + ACCEL_ENRICH_COLD_GAIN_146) / (81F8-81F9). This is the value at full load-rise rate, in 1/128 (0.78 %) units.
- Meaning: acceleration enrichment gain against coolant [strong].
- Used by: CALC_ACCEL_ENRICH@c310.

| ECT code | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 156 | 141 | 77 | 67 | 61 | 44 | 20 | 17 |
| % (x0.78) | 122 | 110 | 60 | 52 | 48 | 34 | 16 | 13 |

#### TBL_DECEL_GAIN_82F7 — 0x82F7-0x82FE (8 bytes)
- Type: u8 1D table, 8 points, LIB_INTERP1D_U8_STEP32.
- X axis: COOLANT_TEMP_B1 at 0..224.
- Output: DECEL_ENLEAN_148 = (min(C8,81FB)-81FC) * v / (81FB-81FC). It is subtracted x32, so the value at full rate is in 0.78 % units.
- Meaning: deceleration enleanment gain against coolant [strong].
- Used by: CALC_DECEL_ENLEAN@c37e.

| ECT code | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 156 | 141 | 77 | 67 | 61 | 44 | 20 | 17 |
| % (x0.78) | 122 | 110 | 60 | 52 | 48 | 34 | 16 | 13 |

#### TBL_ACCEL_COLD_GAIN_82FF — 0x82FF-0x8306 (8 bytes)
- Type: u8 1D table, 8 points, LIB_INTERP1D_U8_STEP32.
- X axis: COOLANT_TEMP_B1 at 0..224.
- Output: ACCEL_ENRICH_COLD_GAIN_146 (16-bit v:frac), loaded in start/stall. It decays by CAL 81FA/256 per main-loop tick and is added to TBL 82EF.
- Meaning: extra (cold) acceleration enrichment gain, set at start and decaying [confirmed].
- Used by: INIT_ACCEL_COLD_GAIN@c340.

| ECT code | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 224 |
|---|---|---|---|---|---|---|---|---|
| value | 129 | 122 | 117 | 98 | 63 | 24 | 5 | 1 |
| % (x0.78) | 101 | 95 | 91 | 77 | 49 | 19 | 4 | 1 |

#### TBL_RPM_ENRICH_8307 — 0x8307-0x8313 (13 bytes)
- Type: u8 1D table, 13 points, LIB_INTERP1D_U8. The input is (clamp(DE,..0x800)-0x200)<<1, so the index is (DE-0x200)/0x80.
- X axis: rpm = 500 + 125k (500..2000 rpm).
- Output: RPM_ENRICH_14B = max(0, v - WARMUP_ENRICH_13A), in 0.78 % units. It is active only in FUEL_MODE 0x20, needs (53.0 clear or CAL 8248 != 0), and is 0 in RPM band 38.4.
- Meaning: low-rpm open-loop enrichment floor. It is flat at 5 (3.9 %) in this calibration [working].
- Used by: CALC_RPM_ENRICH@c3c6.

| rpm | 500 | 625 | 750 | 875 | 1000 | 1125 | 1250 | 1375 | 1500 | 1625 | 1750 | 1875 | 2000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 | 5 |

#### TBL_BANK_TRIM_ACE_8314 — 0x8314-0x8321 (14 bytes)
- Type: u8 1D table, 14 points, LIB_INTERP1D_U8 over GET_DE_NORMALIZED.
- X axis: rpm 500..7000.
- Output: bank trim for A/C/E (BANK_TRIM_ACE_151), 0x20 = neutral. The correction is 1 + (v-32)/128.
- Meaning: per-bank full-throttle (power) enrichment against rpm. It is used in FUEL_MODE 0x02/0x40 when THROTTLE_FLAGS_4F.0 (TPS >= WOT threshold) is set and there is no TPS fault 7E.2; otherwise MAP 83C0 is used [strong].
- Used by: CALC_BANK_TRIMS@c494.

| rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 53 | 53 | 51 | 53 | 50 | 45 | 51 | 51 | 48 | 49 | 48 | 52 | 51 | 60 |
| enrich % | +16 | +16 | +15 | +16 | +14 | +10 | +15 | +15 | +12 | +13 | +12 | +16 | +15 | +22 |

#### TBL_BANK_TRIM_BDF_8322 — 0x8322-0x832F (14 bytes)
- Type: u8 1D table, 14 points, LIB_INTERP1D_U8 over GET_DE_NORMALIZED.
- X axis: rpm 500..7000.
- Output: bank trim for B/D/F (BANK_TRIM_BDF_152), 0x20 = neutral. The correction is 1 + (v-32)/128.
- Meaning: per-bank full-throttle (power) enrichment against rpm. It is used in FUEL_MODE 0x02/0x40 when THROTTLE_FLAGS_4F.0 (TPS >= WOT threshold) is set and there is no TPS fault 7E.2; otherwise MAP 83C0 is used [strong].
- Used by: CALC_BANK_TRIMS@c4c5.

| rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 54 | 54 | 55 | 54 | 49 | 52 | 50 | 50 | 49 | 52 | 59 | 62 | 68 | 76 |
| enrich % | +17 | +17 | +18 | +17 | +13 | +16 | +14 | +14 | +13 | +16 | +21 | +23 | +28 | +34 |

#### GAP 0x8330-0x8331 (2 bytes)
- Bytes: 01 03 (decimal 1, 3). Nothing references them. GET_DE_NORMALIZED clamps to index 13 with fraction 0, so the 14-point table 8322 never reads past 0x832F. The bytes are not a 2D header (8332 is a plain 4-byte table). Assessment: an unused calibration remnant, not padding (the area has no 0x3F/FF fill).

#### TBL_HOT_RESTART_ENRICH_BY_IAT_8332 — 0x8332-0x8335 (4 bytes)
- Type: u8 step table, 4 entries. The index is chosen by INTAKE_AIR_TEMP_B5 against the thresholds CAL 81F4/81F5/81F6 (0x90/0xA0/0xB8).
- X axis: IAT code bands <144, 144-159, 160-183, >=184.
- Output: AFTERSTART_ENRICH_13F = v*32/4096 (0.78 %/count, A:0 >>3).
- Meaning: hot-restart after-start enrichment (replaces the ECT table when FAN_TEMP_SENSOR_RAW10_B2 shows a hot second NTC; low raw value = hot), used when 81F2 < B2 <= 81F0 (380 < B2 <= 484) [strong]. The elements carry indexed-read DAT labels.
- Used by: INIT_AFTERSTART_ENRICH@c280.

| IAT code | <144 | 144-159 | 160-183 | >=184 |
|---|---|---|---|---|
| value | 13 | 26 | 45 | 51 |
| enrich % | 10.2 | 20.3 | 35.2 | 39.8 |

#### TBL_HOT_RESTART_ENRICH_BY_IAT_B_8336 — 0x8336-0x8339 (4 bytes)
- Type: u8 step table, 4 entries. The index is chosen by INTAKE_AIR_TEMP_B5 against the thresholds CAL 81F4/81F5/81F6 (0x90/0xA0/0xB8).
- X axis: IAT code bands <144, 144-159, 160-183, >=184.
- Output: AFTERSTART_ENRICH_13F = v*32/4096 (0.78 %/count, A:0 >>3).
- Meaning: hot-restart after-start enrichment (replaces the ECT table when FAN_TEMP_SENSOR_RAW10_B2 shows a hot second NTC; low raw value = hot), used when B2 <= 81F2 (<= 380, hotter) [strong]. The elements carry indexed-read DAT labels.
- Used by: INIT_AFTERSTART_ENRICH@c289.

| IAT code | <144 | 144-159 | 160-183 | >=184 |
|---|---|---|---|---|
| value | 26 | 39 | 64 | 78 |
| enrich % | 20.3 | 30.5 | 50.0 | 60.9 |

#### MAP_WARMUP_GAIN_833C — 0x833A-0x837B (66 bytes)
- Type: u8 2D map 8x8 with a 2-byte header at 0x833A = [7,7] (max row index, max col index), LIB_INTERP2D_U8.
- Rows (D input): COOLANT_TEMP_AT_START_B4*8, i.e. start ECT code 0..224 step 32. Columns ($30): COOLANT_TEMP_B1*8, i.e. current ECT 0..224 step 32.
- Output: WARMUP_ENRICH_013C (gain; WARMUP_13A = TBL82AC[BD]*013C/32, 0.78 %/count).
- Meaning: warm-up enrichment base against current coolant and coolant at start [strong].
- Used by: CALC_WARMUP_ENRICH_GAINS@c20f.

| start ECT \ ECT | B1=0 | B1=32 | B1=64 | B1=96 | B1=128 | B1=160 | B1=192 | B1=224 |
|---|---|---|---|---|---|---|---|---|
| B4=0 | 75 | 62 | 51 | 41 | 29 | 11 | 0 | 0 |
| B4=32 | 75 | 62 | 51 | 29 | 20 | 11 | 0 | 0 |
| B4=64 | 75 | 56 | 35 | 19 | 11 | 6 | 0 | 0 |
| B4=96 | 75 | 56 | 35 | 18 | 10 | 6 | 0 | 0 |
| B4=128 | 75 | 56 | 35 | 18 | 10 | 6 | 0 | 0 |
| B4=160 | 75 | 56 | 35 | 19 | 11 | 6 | 0 | 0 |
| B4=192 | 75 | 56 | 35 | 19 | 11 | 6 | 0 | 0 |
| B4=224 | 75 | 56 | 35 | 19 | 11 | 6 | 0 | 0 |

Row B4=0 as % (at the x1.0 load factor): 59 48 40 32 23 9 0 0

#### MAP_WARMUP_LIMIT_837E — 0x837C-0x83BD (66 bytes)
- Type: u8 2D map 8x8 with a 2-byte header at 0x837C = [7,7] (max row index, max col index), LIB_INTERP2D_U8.
- Rows (D input): COOLANT_TEMP_AT_START_B4*8, i.e. start ECT code 0..224 step 32. Columns ($30): COOLANT_TEMP_B1*8, i.e. current ECT 0..224 step 32.
- Output: WARMUP_ENRICH_LIMIT_13D (WARMUP_13A is limited to 2*013D, so 1.56 %/count).
- Meaning: upper limit of the warm-up enrichment against current coolant and coolant at start [strong].
- Used by: CALC_WARMUP_ENRICH_GAINS@c224.

| start ECT \ ECT | B1=0 | B1=32 | B1=64 | B1=96 | B1=128 | B1=160 | B1=192 | B1=224 |
|---|---|---|---|---|---|---|---|---|
| B4=0 | 38 | 31 | 26 | 21 | 15 | 6 | 0 | 0 |
| B4=32 | 38 | 31 | 26 | 15 | 10 | 6 | 0 | 0 |
| B4=64 | 47 | 47 | 43 | 38 | 29 | 19 | 0 | 0 |
| B4=96 | 66 | 66 | 66 | 57 | 33 | 19 | 0 | 0 |
| B4=128 | 66 | 66 | 66 | 57 | 33 | 19 | 0 | 0 |
| B4=160 | 66 | 66 | 66 | 57 | 33 | 19 | 0 | 0 |
| B4=192 | 66 | 66 | 66 | 57 | 33 | 19 | 0 | 0 |
| B4=224 | 66 | 66 | 66 | 57 | 33 | 19 | 0 | 0 |

Row B4=0 as % (at the x1.0 load factor): 59 48 41 33 23 9 0 0

#### MAP_BANK_TRIM_83C0 — 0x83BE-0x8475 (184 bytes)
- Type: u8 2D map, 13 rows x 14 cols, with a 2-byte header at 0x83BE = [12,13], LIB_INTERP2D_U8. It ends exactly at 0x8475.
- Rows (D input): ENGINE_LOAD_BD-0x400, i.e. BD 0x0400..0x1000 in steps of 0x100. Columns ($30): GET_DE_NORMALIZED, rpm 500..7000.
- Output: BANK_TRIM_ACE_151 and BANK_TRIM_BDF_152 (the same map for both banks), 0x20 = neutral, correction 1 + (v-32)/128.
- Meaning: open-loop load/rpm enrichment (power enrichment) map, used in FUEL_MODE 0x02/0x40 when not at WOT (4F.0 clear) or with a TPS fault. It is neutral at low load/rpm and rises to 91 (+46 %) at high load and high rpm. The existing name MAP_BANK_TRIM is kept [strong].
- Used by: CALC_BANK_TRIMS@c4a7 (bank A/C/E) and @c4d8 (bank B/D/F).

| load \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0x400 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 36 | 36 |
| BD 0x500 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 43 | 43 |
| BD 0x600 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 50 | 50 |
| BD 0x700 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 36 | 53 | 53 |
| BD 0x800 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 36 | 42 | 55 | 57 |
| BD 0x900 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 42 | 44 | 56 | 60 |
| BD 0xA00 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 44 | 48 | 59 | 67 |
| BD 0xB00 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 38 | 46 | 51 | 65 | 79 |
| BD 0xC00 | 54 | 54 | 55 | 32 | 32 | 32 | 32 | 32 | 32 | 42 | 49 | 55 | 72 | 91 |
| BD 0xD00 | 54 | 54 | 55 | 54 | 50 | 52 | 51 | 32 | 32 | 46 | 54 | 62 | 78 | 91 |
| BD 0xE00 | 54 | 54 | 55 | 54 | 50 | 52 | 51 | 51 | 49 | 52 | 59 | 62 | 78 | 91 |
| BD 0xF00 | 54 | 54 | 55 | 54 | 50 | 52 | 51 | 51 | 49 | 52 | 59 | 62 | 78 | 91 |
| BD 0x1000 | 54 | 54 | 55 | 54 | 50 | 52 | 51 | 51 | 49 | 52 | 59 | 62 | 78 | 91 |


## Part P5: 0x8476-0x8715, ignition timing, knock and spark tables

**Spark advance unit (derived in IGN_EVENT_A_HANDLER d4c3-d507):**
- Spark delay from event A = F9 x (0x149 - adv) / 512 us, and from event B = F9 x (0x49 - adv) / 512 us. F9 = predicted period of 120 deg crank (1 us units).
- So **1 count = 120/512 = 0.234375 deg crank**. adv = 0x49 (73, CAL 8E22) puts the spark exactly on crank event B (60 deg after A). Larger values mean earlier spark.
- Angle relative to event B = (adv - 73) x 0.234 deg (positive = before B).
- If event B is 10 deg BTDC (the usual Mazda base timing, and 8E22 is used as the fixed cranking/fail timing), then **deg BTDC = 10 + (adv - 73) x 0.234 = adv x 0.234 - 7.1**. The 1 count = 0.234 deg scale is confirmed (coordinator re-verified d4c3-d4db); the 10 deg BTDC angle of event B is an assumption (working). Correction tables (2C0B neutral 43, 2C0D/2C0F neutral 128) and retard tables are deltas: delta deg = (v - neutral) x 0.234.
- Correction terms use neutral offsets: 2C0B neutral 0x2B (43), 2C0F and 2C0D neutral 0x80 (128). Retard terms are plain counts that get subtracted.

**Rates:**
- TASK_GROUP_04 (8f15) runs once per crank event A, i.e. per firing (120 deg). It covers 2C0F, 2C0E, 2C11, 2C10, 2C29, 2C09 and 2C00.
- Main-loop list: 8.192 ms. RTI_TASK_FLAGS_3B bit k: bit0 8.2 ms, bit k>=1 every 2^(k+1) x 4.096 ms.

#### CAL_PERIOD_PREDICTION_GROUP (8476-847B): engine period prediction / stability — 0x8476-0x847B (6 bytes)
- Type: 6 u8 scalars used in IGN_EVENT_A_HANDLER@d424 (per event A).
- 8477: dead band. If |E9-ED| <= E9 x 8477/64, then F9 = E9 (no prediction). With 8477 = 1 the dead band is E9/64 = 1.6 %.
- 8478..847B: when outside the dead band, F9 = E9 -/+ (|dE| - band) x gain/64.
  - Accelerating (E9 < ED): 8478 if 5B.2 is clear, 8479 if 5B.2 is set (period averaged).
  - Decelerating: 847A / 847B, with the same 5B.2 selection.
  - Gain 43 = x0.67, gain 144 = x2.25.
- 8476: in running mode, if |E9-ED| > E9 x 8476/64 (8 -> 12.5 %), the code falls back to the fixed-spark-at-event-B sequence (2C47 = 8E1B). This is the "unstable period" fallback (d535-d557).
- Confidence: strong (code read), physical tuning intent working.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 8476 | CAL_ACCEL_INSTAB_GAIN_8476 | 08 | 8 | limit = E9 x v/64 = 12.5 % period change -> fixed spark |
| 8477 | CAL_PERIOD_PREDICT_THRESH_8477 | 01 | 1 | dead band E9 x v/64 = 1.6 % |
| 8478 | CAL_PERIOD_PREDICT_GAINS_8478 | 2B | 43 | accel gain, 5B.2 clear: x0.67 |
| 8479 | CAL_PERIOD_PREDICT_GAIN_ACCEL_AVG_8479 | 90 | 144 | accel gain, 5B.2 set: x2.25 |
| 847A | CAL_PERIOD_PREDICT_GAIN_DECEL_847A | 2B | 43 | decel gain, 5B.2 clear: x0.67 |
| 847B | CAL_PERIOD_PREDICT_GAIN_DECEL_AVG_847B | 90 | 144 | decel gain, 5B.2 set: x2.25 |

#### CAL_FIXED_SPARK_ENABLE_847C / CAL_FIXED_SPARK_ADVANCE_847D — 0x847C-0x847D (2 bytes)
- Type: u8 flag + u8 advance. SELECT_SPARK_MODE_6F@ccd6: 847C != 0 selects spark mode 2, which uses the fixed advance 847D (CALC_SPARK_ADVANCE_TARGET_2C00@cde7).
- 847C = 0, so mode 2 is disabled in this ROM. Confidence: confirmed.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 847C | CAL_FIXED_SPARK_ENABLE_847C | 00 | 0 | 0 = disabled |
| 847D | CAL_FIXED_SPARK_ADVANCE_847D | 56 | 86 | +3.0 deg rel. B |

#### CAL_IDLE_SPARK_CORR_LIMITS_847E / _8480 — 0x847E-0x8481 (4 bytes)
- Type: 2 clamp pairs [max, min] for LIB_CLAMP_A_X0MAX_X1MIN, applied to SPARK_CORR_IDLE_SPEED_2C0F (0x80 neutral) in CALC_IDLE_SPEED_SPARK_CORR_2C0F@d089/d090.
- 847E/847F apply when 58.7 is clear. 8480/8481 apply when 58.7 is set.
- 847F and 8481 are read via X+1. Confidence: confirmed.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 847E | CAL_IDLE_SPARK_CORR_LIMITS_847E | 95 | 149 | max, +21 counts = +4.9 deg |
| 847F | (847E+1) min | 60 | 96 | min, -32 counts = -7.5 deg |
| 8480 | CAL_IDLE_SPARK_CORR_LIMITS_58B7_8480 | A0 | 160 | max (58.7), +32 counts = +7.5 deg |
| 8481 | (8480+1) min | 60 | 96 | min (58.7), -32 counts = -7.5 deg |

#### CAL_IDLE_SPARK_GAIN_8482 / _8483 — 0x8482-0x8483 (2 bytes)
- Type: u8 gains (/256). 2C0F = 0x80 - (DE - IDLE_TARGET_RPM_2CAA) x gain/256, then clamped by 847E/8480.
- DE is in 0.977 rpm units, so gain 171 gives -0.68 count per rpm of overspeed. The -32 clamp is reached about 47 rpm above target, and the +21 clamp about 31 rpm below target.
- 8482 applies when 58.7 is clear, 8483 when 58.7 is set. Used by CALC_IDLE_SPEED_SPARK_CORR_2C0F@d055-d079. Confidence: confirmed.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 8482 | CAL_IDLE_SPARK_GAIN_8482 | AB | 171 | x0.668 count per DE count |
| 8483 | CAL_IDLE_SPARK_GAIN_58B7_8483 | 80 | 128 | x0.500 (58.7) |

#### Surge / tip-in retard constants — 0x8484-0x8488 (5 bytes)
- 8484: filter gain. FILTER_ENGINE_ACCEL_2C33@d01b computes 2C33 = 2C32 + (2C33-2C32) x 8484/256, a first-order lag (248/256 keeps about 97 % per 16 ms).
- 8485: threshold on LOAD_RISE_RATE_C7. UPDATE_SURGE_RETARD_GAIN_2C1D@d3d3 sets 71.6 and 2C1D = 8486 when 58.7 && C7 >= 8485 && 46.4 && 49.4 (and, if 46.5, 2C1C still running).
- 2C1D then decays by 1 per 8.2 ms main-loop pass.
- 8487: reload of TIME_SINCE_IDLE_EXIT_2C1C while the throttle is closed (main loop, 13 x 8.2 ms = 106 ms). It is also used in INIT_08@cbe3.
- 8488: multiplier in the CALC_SPARK_SURGE_RETARD_2C29@cf89 retard product: (8488 x 2C1D << 3) x (accel - filtered) x DE ...
- Confidence: strong (code), meaning working.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 8484 | CAL_ACCEL_FILTER_GAIN_8484 | F8 | 248 | lag coefficient 248/256 |
| 8485 | CAL_SURGE_LOAD_RATE_THRESH_8485 | 40 | 64 | C7 threshold |
| 8486 | CAL_SURGE_RETARD_GAIN_8486 | 55 | 85 | 2C1D start value, decays 1/8.2 ms |
| 8487 | CAL_IDLE_EXIT_TIME_8487 | 0D | 13 | 13 x 8.192 ms = 106 ms |
| 8488 | CAL_SURGE_RETARD_SCALE_8488 | 20 | 32 | gain factor |

#### Acceleration (TPS) retard trigger — 0x8489-0x848A (2 bytes)
- 8489: TRIGGER_ACCEL_RETARD_2C1E@ceb0 fires when both TPS_DELTA_D5 and TPS_DELTA_D4 are above 8489 (0x80 offset, so 0x94 = +20 TPS counts per 8 ms on two consecutive samples), the throttle is not closed, and 2C11 = 0.
- 848A: on trigger, 2C1E = 848A. That is the number of crank events A during which tables 8500..851E are applied (TRIGGER_ACCEL_RETARD_2C1E@cec5). Confidence: strong.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 8489 | CAL_ACCEL_TRIGGER_THRESH_8489 | 94 | 148 | +20 TPS counts / 8 ms (0x80 offset) |
| 848A | CAL_ACCEL_RETARD_EVENTS_848A | 0A | 10 | 10 firings |

#### CAL_FUELCUT_RECOVERY_RETARD_848B (start values + decay steps) — 0x848B-0x8490 (6 bytes)
- UPDATE_FUELCUT_RECOVERY_RETARD_2C10@d197, per event A, when 58.7 or 58.6, and 43.0.
- At the end of fuel cut (falling edge of 67.4): 2C10 = 848B if 53.3 is set, else 848C.
- 2C10 then decays per firing by a step from 848D + 2 x (57.7 throttle closed) + (53.3 ? 0 : 1):
  - 848D: throttle open, 53.3.
  - 848E: throttle open, !53.3.
  - 848F: throttle closed, 53.3.
  - 8490: throttle closed, !53.3.
- 2C10 is subtracted from the advance in both idle and main mode (max-of-retards). Confidence: strong.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 848B | CAL_FUELCUT_RECOVERY_RETARD_848B | 80 | 128 | 53.3: 128 counts = 30.0 deg |
| 848C | CAL_FUELCUT_RECOVERY_RETARD_N53B3_848C | 2A | 42 | !53.3: 42 counts = 9.8 deg |
| 848D | CAL_FUELCUT_RECOVERY_DECAY_848D | FF | 255 | open, 53.3 (FF = cleared at once) |
| 848E | (848D+1) | 08 | 8 | open, !53.3 |
| 848F | CAL_FUELCUT_RECOVERY_DECAY_IDLE_848F | 01 | 1 | closed, 53.3 |
| 8490 | (848F+1) | 04 | 4 | closed, !53.3 |

#### CAL_EGR_ADV_THRESH_8491 — 0x8491 (1 byte)
- u8 threshold. CALC_SPARK_EGR_CORR_2C0C@d140 enables the additive map 87EC/8872 only when EGR_POS_2CC0 - EGR_ZERO_POS_2CC3 > 8491 (0x10). Confidence: strong (code), EGR meaning working.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 8491 | CAL_EGR_ADV_THRESH_8491 | 10 | 16 | EGR position counts above zero |

#### Knock control scalars — 0x8492-0x84A3 (18 bytes)
- Users: KNOCK_READ_NOISE_COUNT_AND_TRACK_REF@d9a1, KNOCK_SET_THRESHOLD_AND_OPEN_WINDOW@d908, KNOCK_UPDATE_RETARD_AND_OCTANE_SWITCH@d9e8, UPDATE_OCTANE_MAP_REVERT@db2e, INIT_08.
- Hold timers 2C4B/2C4D count down every RTI (4.096 ms) and are loaded with 8492 x 4.
- Knock window delay after the spark edge = F9 x 849D/512 us, i.e. 849D x 0.234 deg (149 -> 34.9 deg). It is clamped by 849B and then converted to TCNT ticks.
- Severity window 2C20 is decremented by the 3B.4 task (131 ms). Octane revert timer 2C21 is decremented by the 3B.6 task (524 ms).

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 8492 | CAL_KNOCK_RETARD_HOLD_8492 | 3C | 60 | hold = v x 4 x 4.096 ms = 983 ms before each 1-count recovery |
| 8493 | CAL_KNOCK_RETARD_RECOVER_STEP_8493 | 01 | 1 | 1 count = 0.23 deg per hold period |
| 8494 | CAL_KNOCK_NOISE_REF_STEP_8494 | 01 | 1 | noise ref 2C51 +/- step per spark |
| 8495 | CAL_KNOCK_NOISE_REF_MAX_8495 | FF | 255 | 2C51 max |
| 8496 | CAL_KNOCK_NOISE_REF_MIN_8496 | 05 | 5 | 2C51 min |
| 8497 | CAL_SPARK_ADVANCE_MAX_8497 | F7 | 247 | abs. max advance, +40.8 deg rel. B (approx. 50.8 BTDC) |
| 8498 | CAL_SPARK_ADVANCE_MIN_8498 | 11 | 17 | abs. min advance, -13.1 deg rel. B (approx. -3.1 BTDC) |
| 8499 | CAL_KNOCK_COUNT_THRESHOLD_8499 | 02 | 2 | knock pulses in window > v = knock |
| 849A | CAL_KNOCK_RETARD_STEP_849A | 04 | 4 | +4 counts = 0.94 deg per knocking spark |
| 849B | CAL_KNOCK_WINDOW_DELAY_MAX_849B | FFFF | 65535 | clamp of window delay (FFFF = none) |
| 849D | CAL_KNOCK_WINDOW_DELAY_FACTOR_849D | 95 | 149 | window opens 34.9 deg after spark |
| 849E | CAL_KNOCK_THRESHOLD_OFFSET_849E | 00 | 0 | added to 856E x 2C51/4 |
| 849F | CAL_KNOCK_SEVERITY_WINDOW_849F | 1F | 31 | 31 x 131 ms = 4.1 s |
| 84A0 | CAL_KNOCK_RETARD_MAPSWITCH_84A0 | FE | 254 | 2C05 >= v -> low-octane map 8718 (FE: unreachable, 2C4F max 26) |
| 84A1 | CAL_KNOCK_SEVERITY_MAPSWITCH_84A1 | 0055 | 85 | 2C07 sum >= v -> low-octane map |
| 84A3 | CAL_OCTANE_MAP_REVERT_DELAY_84A3 | FF | 255 | 255 x 524 ms = 134 s |

- Confidence: strong (code paths read). The hardware meaning of the knock interface is from g5.

#### Shift / torque-reduction retard — 0x84A4-0x84A6 (3 bytes)
- 84A4: TRIGGER_SHIFT_RETARD_WINDOW_2C48@d398 loads window 2C48 = 84A4 on the rising edge of 58.4, under the conditions 4C.1, 48.6, 45.3, !45.4, 58.6 and no faults. 2C48 is decremented in the 33 ms slot, so 15 = 0.49 s.
- 84A5: UPDATE_SHIFT_RETARD_2C0E@d180 sets 2C0E = 84A5 while 58.4 is set and the window is running.
- 84A6: afterwards 2C0E decays by 84A6 per firing.
- Confidence: strong (code). Shift meaning: working (58.4 comes from the PIA PA2/PA3 code).

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 84A4 | CAL_SHIFT_RETARD_WINDOW_84A4 | 0F | 15 | 15 x 32.8 ms = 0.49 s |
| 84A5 | CAL_SHIFT_RETARD_84A5 | 2B | 43 | 43 counts = 10.1 deg |
| 84A6 | CAL_SHIFT_RETARD_DECAY_84A6 | 09 | 9 | 9 counts per firing |

#### After-start advance — 0x84A7-0x84A9 (3 bytes)
- CALC_SPARK_AFTERSTART_CORR_2C14@d0ea runs in the 3B.1 task (16 ms).
- 84A9: in spark mode 1 (cranking/fixed) 2C1F = 84A9. 2C1F is decremented by the 3B.3 task (65.5 ms), so 64 = 4.2 s.
- 84A7 / 84A8: while 2C1F > 0, !58.7, !58.6, and the coolant is between the 4A.0 (>= 0x40) and 4A.1 (>= 0x80) thresholds, 2C14 = 84A7 if 53.3 is set, else 84A8. Otherwise 2C14 = 0.
- Confidence: strong.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 84A7 | CAL_AFTERSTART_ADV_84A7 | 1E | 30 | 53.3: +7.0 deg |
| 84A8 | CAL_AFTERSTART_ADV_N53B3_84A8 | 11 | 17 | !53.3: +4.0 deg |
| 84A9 | CAL_AFTERSTART_ADV_TIME_84A9 | 40 | 64 | 64 x 65.5 ms = 4.2 s |

#### Switch-edge spark steps (UPDATE_LOAD_SWITCH_SPARK_STEPS@d1df) — 0x84AA-0x84CA without 84BA (32 bytes)
**Mechanism:**
- The routine runs in the 3B.0 task (8.2 ms) and only when warm (4A.7, coolant >= 0xB0).
- On the rising edge of a switch bit, counter = 0x80 + on-duration. On the falling edge, counter = 0x80 - off-duration.
- Each run moves the counter 1 step toward 0x80.
- While counter > 0x80 the ADV value applies (2C16/2C18/2C1A). While counter < 0x80 the RET value applies (2C17/2C19/2C1B).
- These are only used in spark mode 4 (idle): 2C00 = 2C04 + max(ADV) - max(RET, 2C10).

**Tables:**
- SW1 = MODE_FLAGS_53 bit5 (0x20). Durations: on 84AA (58.2) / 84AB (!58.2), off 84AC (58.2) / 84AD (!58.2).
  - ADV table 84AE[6] and RET table 84B4[6], index = (58.7 ? 0 : 58.6 ? 2 : 4) + (58.2 ? 0 : 1).
- SW2 = 53.4 (0x10). Durations: on 84BB, off 84BD. ADV 84BF[3] and RET 84C2[3], index 58.7 / 58.6 / else.
- SW3 = 53.1 (0x02). Durations: on 84BC, off 84BE (both 0, so SW3 is disabled). ADV 84C5[3] and RET 84C8[3] are all 0.

Confidence: confirmed (code). The physical switches are unknown (load-request inputs: A/C, PS, electrical load candidates).

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 84AA | CAL_SW_STEP_COUNTS_84AA | 49 | 73 | SW1 on duration (58.2), 73 x 8.2 ms = 0.60 s |
| 84AB | CAL_SW1_ON_TIME_N58B2_84AB | 49 | 73 | SW1 on duration (!58.2) |
| 84AC | CAL_SW1_OFF_TIME_84AC | 1E | 30 | SW1 off duration (58.2), 0.25 s |
| 84AD | CAL_SW1_OFF_TIME_N58B2_84AD | 1E | 30 | SW1 off duration (!58.2) |
| 84BB | CAL_SW2_ON_TIME_84BB | 30 | 48 | SW2 (53.4) on duration, 0.39 s |
| 84BC | CAL_SW3_ON_TIME_84BC | 00 | 0 | SW3 (53.1) on duration (0 = off) |
| 84BD | CAL_SW2_OFF_TIME_84BD | 1E | 30 | SW2 off duration, 0.25 s |
| 84BE | CAL_SW3_OFF_TIME_84BE | 00 | 0 | SW3 off duration (0 = off) |

| table | addr | 58.7&58.2 | 58.7&!58.2 | 58.6&58.2 | 58.6&!58.2 | else&58.2 | else&!58.2 |
|---|---|---|---|---|---|---|---|
| SW1 ADV (2C16) | 84AE-84B3 | 0 | 0 | 17 | 25 | 25 | 15 |
| SW1 RET (2C17) | 84B4-84B9 | 0 | 0 | 42 | 42 | 42 | 25 |

| table | addr | 58.7 | 58.6 | else |
|---|---|---|---|---|
| SW2 ADV (2C18) | 84BF-84C1 | 0 | 42 | 42 |
| SW2 RET (2C19) | 84C2-84C4 | 0 | 25 | 25 |
| SW3 ADV (2C1A) | 84C5-84C7 | 0 | 0 | 0 |
| SW3 RET (2C1B) | 84C8-84CA | 0 | 0 | 0 |

Values are in advance counts (0.234 deg). For example, SW1 RET 42 = 9.8 deg retard for 0.25 s after switch-off.

#### CAL_IDLE_ENTRY_TIME_84BA — 0x84BA (1 byte)
- UPDATE_IDLE_ENTRY_TIMER_2C22@ce99 runs in the 3B.1 task (16.4 ms).
- With the throttle closed, !58.6 and warm, 2C22 = 84BA. Otherwise it counts down. It is 0 while the throttle is open.
- While 2C22 != 0, idle table 84D9 is used instead of 84E6/84F3 (CALC_SPARK_IDLE_BASE_2C12). Confidence: strong.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 84BA | CAL_IDLE_ENTRY_TIME_84BA | 12 | 18 | 18 x 16.4 ms = 295 ms |

#### CAL_SPARK_LIMIT_MARGIN_84CB — 0x84CB (1 byte)
- CALC_SPARK_ADVANCE_LIMIT_2C09@cd0f: in modes 1/4 under running conditions, 2C09 = clamp(2C13 + 2C0B + 2C14 + 84CB - 0x2B, 0, 8497). In all other cases 2C09 = 8497.
- With 84CB = 0xFF the sum always reaches 8497, so the limit is effectively the constant 0xF7. Confidence: confirmed.

| addr | name | hex | dec | physical / note |
|---|---|---|---|---|
| 84CB | CAL_SPARK_LIMIT_MARGIN_84CB | FF | 255 | FF = limiter inactive |

#### Idle base advance tables TBL_SPARK_IDLE_* — 0x84CC-0x84FF (4 x 13 bytes)
- Type: 4 x 1D u8, 13 points each, read with LIB_INTERP1D_U8 (no header).
- Axis: ENGINE_SPEED_DE clamped 0x200..0x800, index = (DE-0x200)/128, i.e. **500..2000 rpm in 125 rpm steps**.
- Output: SPARK_IDLE_BASE_2C12, in advance counts (0.234 deg), used in spark mode 4 (idle).
- Selection (CALC_SPARK_IDLE_BASE_2C12@ce5d):
  - 84CC if 58.7.
  - else 84D9 if !58.6 or 2C22 is running.
  - else 84E6 if warm (4A.7).
  - else 84F3 (cold).
- Rising values above about 1000 rpm give extra advance when idle speed rises. Combined with 2C0F this gives idle-speed control via spark.
- Confidence: strong.

| table | 500 | 625 | 750 | 875 | 1000 | 1125 | 1250 | 1375 | 1500 | 1625 | 1750 | 1875 | 2000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 84CC (58.7) | 85 | 85 | 85 | 86 | 87 | 91 | 104 | 115 | 128 | 142 | 155 | 168 | 181 |
| 84D9 (default) | 85 | 85 | 85 | 106 | 127 | 135 | 143 | 151 | 159 | 164 | 170 | 175 | 181 |
| 84E6 (58.6 warm) | 76 | 76 | 76 | 80 | 127 | 135 | 143 | 151 | 159 | 164 | 170 | 175 | 181 |
| 84F3 (58.6 cold) | 106 | 106 | 106 | 116 | 127 | 135 | 143 | 151 | 159 | 164 | 170 | 175 | 181 |
| 84CC deg BTDC* | 12.8 | 12.8 | 12.8 | 13.0 | 13.3 | 14.2 | 17.3 | 19.8 | 22.9 | 26.2 | 29.2 | 32.3 | 35.3 |
| 84D9 deg BTDC* | 12.8 | 12.8 | 12.8 | 17.7 | 22.7 | 24.5 | 26.4 | 28.3 | 30.2 | 31.3 | 32.7 | 33.9 | 35.3 |
| 84E6 deg BTDC* | 10.7 | 10.7 | 10.7 | 11.6 | 22.7 | 24.5 | 26.4 | 28.3 | 30.2 | 31.3 | 32.7 | 33.9 | 35.3 |
| 84F3 deg BTDC* | 17.7 | 17.7 | 17.7 | 20.1 | 22.7 | 24.5 | 26.4 | 28.3 | 30.2 | 31.3 | 32.7 | 33.9 | 35.3 |

(* deg BTDC = 10 + (v - 73) x 0.234, assuming event B = 10 deg BTDC.)

#### Acceleration retard tables TBL_ACCEL_RETARD_A..D — 0x8500-0x8527 (4 x 10 bytes)
- Type: 4 x u8[10], direct index (no interpolation), CALC_SPARK_ACCEL_RETARD_2C11@cecc (per event A).
- Index = 10 - min(2C1E, 10) = firings since the TPS tip-in trigger (0..9). 2C11 = 0 when 2C1E = 0 or rpm >= 5000 (38.6).
- Table selection:
  - Coolant >= 0xA0 (49.5): 8500 if 53.3, else 8514.
  - Cold: 850A if 53.3, else 851E. Both cold tables are all zero.
- Output: SPARK_RETARD_ACCEL_2C11 (counts, subtracted in main mode via max-of-retards). Confidence: strong.

| table | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|---|
| 8500 (warm, 53.3) | 21 | 20 | 19 | 18 | 17 | 16 | 15 | 14 | 13 | 1 |
| 850A (cold, 53.3) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 8514 (warm, !53.3) | 1 | 32 | 32 | 21 | 10 | 1 | 1 | 1 | 1 | 1 |
| 851E (cold, !53.3) | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

#### TBL_KNOCK_MAX_RETARD_VS_RPM_8528 — 0x8528-0x8535 (14 bytes)
- Type: 1D u8, 14 points, GET_DE_NORMALIZED + LIB_INTERP1D_U8. Axis: ENGINE_SPEED_DE, **500..7000 rpm in 500 rpm steps**.
- Output: KNOCK_RETARD_MAX_2C4F (counts, 0.234 deg) via CALC_KNOCK_RETARD_MAX_2C4F@d401.
- Meaning: maximum knock retard 2C4F. Knock control is effectively disabled below 1000 rpm (max 1 count). Also capped by 8E23 when the knock sensor has failed. Confidence: strong.

| in | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| val | 1 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 |
| deg | 0.2 | 6.1 | 6.1 | 6.1 | 6.1 | 6.1 | 6.1 | 6.1 | 6.1 | 6.1 | 6.1 | 6.1 | 6.1 | 6.1 |

#### TBL_KNOCK_SIGNIFICANT_RETARD_VS_RPM_8536 — 0x8536-0x8543 (14 bytes)
- Type: u8[14], direct index (no interpolation), KNOCK_UPDATE_RETARD_AND_OCTANE_SWITCH@daaa.
- Index = (min(DE>>8, 0x1C) - 2) >> 1, so index i covers 500(i+1)..500(i+2) rpm.
- Meaning: when the knock retard 2C05 increases and 2C05 >= this value, the event is "significant". It restarts severity window 2C20 (849F) and adds 2C05 to the sum 2C07, which drives the low-octane map switch (84A1). Confidence: strong.

| in | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| val | 21 | 21 | 10 | 10 | 10 | 4 | 10 | 17 | 17 | 17 | 17 | 17 | 17 | 17 |

#### TBL_SURGE_RETARD_MAX_VS_RPM_8544 — 0x8544-0x8551 (14 bytes)
- Type: 1D u8, 14 points, GET_DE_NORMALIZED + LIB_INTERP1D_U8. Axis: ENGINE_SPEED_DE, **500..7000 rpm in 500 rpm steps**.
- Output: SURGE_RETARD_MAX_2C31 (counts) via CALC_SURGE_RETARD_LIMIT_2C31@d001.
- Meaning: upper limit of the tip-in surge retard 2C29 (zero at 4500 rpm and above). Confidence: strong.

| in | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| val | 64 | 64 | 64 | 64 | 34 | 13 | 13 | 13 | 0 | 0 | 0 | 0 | 0 | 0 |

#### TBL_SPARK_ALTREF_CORR_VS_RPM_8552 — 0x8552-0x855F (14 bytes)
- Type: 1D u8, 14 points, GET_DE_NORMALIZED + LIB_INTERP1D_U8. Axis: ENGINE_SPEED_DE, **500..7000 rpm in 500 rpm steps**.
- Output: SPARK_CORR_ALTREF_2C0D via CALC_SPARK_ALTREF_CORR_2C0D@d16d.
- Meaning: additive advance correction (0x80 neutral) active only in SYNC_FALLBACK_STATE_6E.0 (= NE1 selected by $1002.7; was: alternate/backup reference mode). Retards by up to 12 counts (2.8 deg) at mid rpm. Confidence: working.

| in | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| val | 128 | 131 | 130 | 130 | 125 | 123 | 120 | 117 | 116 | 117 | 117 | 118 | 119 | 122 |
| delta deg | +0.0 | +0.7 | +0.5 | +0.5 | -0.7 | -1.2 | -1.9 | -2.6 | -2.8 | -2.6 | -2.6 | -2.3 | -2.1 | -1.4 |

#### TBL_SPARK_LATENCY_VS_RPM_8560 — 0x8560-0x856D (14 bytes)
- Type: 1D u8, 14 points, GET_DE_NORMALIZED + LIB_INTERP1D_U8. Axis: ENGINE_SPEED_DE, **500..7000 rpm in 500 rpm steps**.
- Output: SPARK_LATENCY_COMP_2C41 via CALC_SPARK_LATENCY_VS_RPM_2C41@cc7d. In 6E.0 mode CAL 8E24 is used instead.
- Meaning: time offset subtracted from both spark delays (2C3B/2C3D) after x4. This is coil/igniter latency compensation or an advance trim in the time domain. Units 4 us (if F9 = 1 us). Confidence: working.

| in | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| val | 108 | 108 | 111 | 108 | 103 | 100 | 96 | 93 | 92 | 92 | 91 | 90 | 88 | 88 |
| us | 432 | 432 | 444 | 432 | 412 | 400 | 384 | 372 | 368 | 368 | 364 | 360 | 352 | 352 |

#### TBL_KNOCK_THRESHOLD_GAIN_VS_RPM_856E — 0x856E-0x8582 (21 bytes)
- Type: u8[21], direct index, KNOCK_SET_THRESHOLD_AND_OPEN_WINDOW@d908.
- Index = min(DE>>8, 0x16) - 2 (>= 0), so index i covers 250(i+2)..250(i+3) rpm; the last entry is >= 5500 rpm.
- Output: KNOCK_THRESHOLD_2C50 = v x KNOCK_NOISE_REF_2C51 / 4 + 849E, saturated at FF. So 17 = 4.25 x noise reference. Confidence: strong.

| in | 500 | 750 | 1000 | 1250 | 1500 | 1750 | 2000 | 2250 | 2500 | 2750 | 3000 | 3250 | 3500 | 3750 | 4000 | 4250 | 4500 | 4750 | 5000 | 5250 | 5500 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| val | 17 | 17 | 17 | 17 | 18 | 18 | 19 | 19 | 20 | 20 | 21 | 20 | 19 | 19 | 18 | 18 | 18 | 18 | 18 | 18 | 18 |
| x noise | 4.25 | 4.25 | 4.25 | 4.25 | 4.50 | 4.50 | 4.75 | 4.75 | 5.00 | 5.00 | 5.25 | 5.00 | 4.75 | 4.75 | 4.50 | 4.50 | 4.50 | 4.50 | 4.50 | 4.50 | 4.50 |

#### TBL_SPARK_RETARD_VS_IAT_8583 — 0x8583-0x858D (11 bytes)
- Type: 1D u8, 11 points, LIB_INTERP1D_U8 on a "stretched" axis: if B5 <= 0xC0, x = B5 x 8; else x = (2 x B5 - 0xC0) x 8.
- Breakpoints (INTAKE_AIR_TEMP_B5 code): 0, 32, 64, 96, 128, 160, 192, 208, 224, 240, (256). The last point is only approached (B5 = FF gives index 9.94).
- Output: SPARK_RETARD_IAT_2C15 (counts, subtracted in main mode). CALC_SPARK_RETARD_IAT_2C15@ce29.
- Meaning: hot intake-air retard: 0 up to code 160, ramping to 21 at 192 and 30 at 224+. Confidence: strong (code), IAT identity working.

| in | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 208 | 224 | 240 | 256* |
|---|---|---|---|---|---|---|---|---|---|---|---|
| val | 0 | 0 | 0 | 0 | 0 | 0 | 21 | 26 | 30 | 30 | 30 |
| deg | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 4.9 | 6.1 | 7.0 | 7.0 | 7.0 |

#### TBL_SPARK_COLD_ADV_53B3_858E / TBL_SPARK_COLD_ADV_8599 — 0x858E-0x85A3 (2 x 11 bytes)
- Type: 2 x 1D u8, 11 points, same stretched axis on COOLANT_TEMP_B1 (0, 32, ... 192, 208, 224, 240, 256). Read with LIB_INTERP1D_U8.
- Output: SPARK_CORR_COOLANT_2C0B (neutral 43 = 0x2B), CALC_SPARK_COOLANT_CORR_2C0B@d0b2/d0b9.
- Used when neither 58.7 nor 58.6 is set: 858E if 53.3, else 8599. The two tables are identical in this ROM.
- Meaning: cold-engine advance, +75 counts (+17.6 deg) at the coldest code, neutral from code 128. Confidence: strong.

| table | 0 | 32 | 64 | 96 | 128 | 160 | 192 | 208 | 224 | 240 | 256* |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 858E (53.3) | 118 | 86 | 72 | 57 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| 8599 (!53.3) | 118 | 86 | 72 | 57 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| delta deg | +17.6 | +10.1 | +6.8 | +3.3 | +0.0 | +0.0 | +0.0 | +0.0 | +0.0 | +0.0 | +0.0 |

#### MAP_SPARK_COLD_ADV_53B3_85A6 — 0x85A4-0x85F2 (79 bytes incl. 2-byte header)
- Type: 2D u8 map, LIB_INTERP2D_U8. Header at 0x85A4 = [10, 6], so 11 rows x 7 cols.
- Rows: COOLANT_TEMP_B1 on the stretched axis (row index from TMP_Y_SAVE_24 = stretched B1 x 8, computed at d09a-d0a8).
- Columns: ENGINE_SPEED_DE clamped 0x400..0x1C00, (DE-0x400)>>2, so **1000..7000 rpm in 1000 rpm steps**.
- Output: SPARK_CORR_COOLANT_2C0B (neutral 43), CALC_SPARK_COOLANT_CORR_2C0B@d0d9.
- Meaning: cold advance as a function of coolant and rpm, used when 58.7 or 58.6. 85A6 is used if 53.3, 85F5 if !53.3. Confidence: strong.

| B1 \ rpm | 1000 | 2000 | 3000 | 4000 | 5000 | 6000 | 7000 |
|---|---|---|---|---|---|---|---|
| coolant 0 | 118 | 118 | 118 | 43 | 43 | 43 | 43 |
| coolant 32 | 92 | 92 | 92 | 43 | 43 | 43 | 43 |
| coolant 64 | 92 | 92 | 92 | 43 | 43 | 43 | 43 |
| coolant 96 | 92 | 92 | 92 | 43 | 43 | 43 | 43 |
| coolant 128 | 92 | 92 | 92 | 43 | 43 | 43 | 43 |
| coolant 160 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| coolant 192 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| coolant 208 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| coolant 224 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| coolant 240 | 43 | 43 | 43 | 34 | 26 | 26 | 26 |
| coolant 256* | 43 | 43 | 43 | 26 | 26 | 26 | 26 |

#### MAP_SPARK_COLD_ADV_85F5 — 0x85F3-0x8641 (79 bytes incl. 2-byte header)
- Type: 2D u8 map, LIB_INTERP2D_U8. Header at 0x85F3 = [10, 6], so 11 rows x 7 cols.
- Rows: COOLANT_TEMP_B1 on the stretched axis (row index from TMP_Y_SAVE_24 = stretched B1 x 8, computed at d09a-d0a8).
- Columns: ENGINE_SPEED_DE clamped 0x400..0x1C00, (DE-0x400)>>2, so **1000..7000 rpm in 1000 rpm steps**.
- Output: SPARK_CORR_COOLANT_2C0B (neutral 43), CALC_SPARK_COOLANT_CORR_2C0B@d0e0.
- Meaning: cold advance as a function of coolant and rpm, used when 58.7 or 58.6. 85A6 is used if 53.3, 85F5 if !53.3. Confidence: strong.

| B1 \ rpm | 1000 | 2000 | 3000 | 4000 | 5000 | 6000 | 7000 |
|---|---|---|---|---|---|---|---|
| coolant 0 | 118 | 118 | 118 | 43 | 43 | 43 | 43 |
| coolant 32 | 86 | 86 | 86 | 43 | 43 | 43 | 43 |
| coolant 64 | 77 | 77 | 77 | 43 | 43 | 43 | 43 |
| coolant 96 | 77 | 77 | 77 | 43 | 43 | 43 | 43 |
| coolant 128 | 77 | 77 | 77 | 43 | 43 | 43 | 43 |
| coolant 160 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| coolant 192 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| coolant 208 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| coolant 224 | 43 | 43 | 43 | 43 | 43 | 43 | 43 |
| coolant 240 | 43 | 43 | 43 | 34 | 26 | 26 | 26 |
| coolant 256* | 43 | 43 | 43 | 26 | 26 | 26 | 26 |

(* row 256 is only approached: B1 = FF gives row index 9.94.)

The two maps differ only at coolant 32..128 and 1000-3000 rpm. There 85A6 (53.3) gives 92 (+11.5 deg) and 85F5 gives 86/77 (+10.1/+7.9 deg). Both give 118 (+17.6 deg) at coolant 0 up to 3000 rpm. At hot coolant (row 240 and above) and 4000 rpm and above, both retard: 34/26 = -2.1/-4.0 deg.

#### MAP_SPARK_ADVANCE_BASE_8644 — 0x8642-0x8715 (212 bytes incl. 2-byte header)
- Type: 2D u8 map, LIB_INTERP2D_U8. Header 8642/8643 = [14, 13], so 15 rows x 14 cols, row-major. Data ends at 0x8715 (crosses the 0x86FF part boundary).
- Rows: ENGINE_LOAD_BD - 0x200, high byte = row index. Row r corresponds to BD = 0x200 + r x 0x100 (labels below). The physical unit of BD (air charge per intake) is not calibrated.
- Columns: GET_DE_NORMALIZED, **500..7000 rpm in 500 rpm steps**.
- Output: SPARK_MAP_BASE_2C13 in advance counts (0.234 deg/count, 73 = crank event B). Used by CALC_SPARK_BASE_MAP_2C13@ce4b in spark mode 8 (main).
- If knock flag 71.3 (low-octane mode) is set, the map at 0x8718 is used instead. Its header [14, 13] sits at 0x8716/0x8717 directly after this map. It is not catalogued here.
- Meaning: main ignition advance map. Confidence: strong.

| load \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0200 | 85 | 127 | 159 | 181 | 190 | 193 | 169 | 180 | 192 | 205 | 205 | 205 | 211 | 239 |
| BD 0300 | 112 | 163 | 167 | 181 | 190 | 193 | 169 | 180 | 192 | 205 | 205 | 205 | 211 | 239 |
| BD 0400 | 112 | 163 | 167 | 176 | 190 | 193 | 169 | 180 | 192 | 205 | 205 | 205 | 211 | 237 |
| BD 0500 | 112 | 131 | 149 | 157 | 171 | 180 | 166 | 176 | 186 | 199 | 200 | 202 | 206 | 231 |
| BD 0600 | 99 | 112 | 134 | 142 | 155 | 167 | 156 | 165 | 176 | 190 | 193 | 196 | 199 | 224 |
| BD 0700 | 86 | 105 | 126 | 133 | 146 | 156 | 147 | 158 | 169 | 183 | 186 | 190 | 193 | 216 |
| BD 0800 | 76 | 99 | 121 | 127 | 138 | 148 | 143 | 154 | 164 | 177 | 177 | 184 | 187 | 208 |
| BD 0900 | 66 | 97 | 117 | 125 | 134 | 143 | 139 | 151 | 161 | 172 | 171 | 178 | 182 | 200 |
| BD 0A00 | 56 | 95 | 114 | 121 | 130 | 141 | 138 | 149 | 159 | 170 | 168 | 172 | 178 | 192 |
| BD 0B00 | 45 | 91 | 112 | 119 | 129 | 139 | 136 | 148 | 157 | 166 | 165 | 166 | 174 | 172 |
| BD 0C00 | 34 | 79 | 96 | 114 | 126 | 136 | 135 | 148 | 156 | 160 | 160 | 158 | 162 | 152 |
| BD 0D00 | 34 | 77 | 96 | 105 | 111 | 132 | 132 | 146 | 146 | 153 | 156 | 149 | 149 | 152 |
| BD 0E00 | 34 | 77 | 96 | 105 | 111 | 132 | 128 | 142 | 128 | 144 | 150 | 149 | 149 | 152 |
| BD 0F00 | 34 | 77 | 96 | 105 | 111 | 132 | 128 | 142 | 128 | 144 | 150 | 149 | 149 | 152 |
| BD 1000 | 34 | 77 | 96 | 105 | 111 | 132 | 128 | 142 | 128 | 144 | 150 | 149 | 149 | 152 |

The same map in **deg BTDC = 10 + (v - 73) x 0.234** (assumption: crank event B = 10 deg BTDC base timing; subtract 10 for degrees relative to event B):

| load \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0200 | 12.8 | 22.7 | 30.2 | 35.3 | 37.4 | 38.1 | 32.5 | 35.1 | 37.9 | 40.9 | 40.9 | 40.9 | 42.3 | 48.9 |
| BD 0300 | 19.1 | 31.1 | 32.0 | 35.3 | 37.4 | 38.1 | 32.5 | 35.1 | 37.9 | 40.9 | 40.9 | 40.9 | 42.3 | 48.9 |
| BD 0400 | 19.1 | 31.1 | 32.0 | 34.1 | 37.4 | 38.1 | 32.5 | 35.1 | 37.9 | 40.9 | 40.9 | 40.9 | 42.3 | 48.4 |
| BD 0500 | 19.1 | 23.6 | 27.8 | 29.7 | 33.0 | 35.1 | 31.8 | 34.1 | 36.5 | 39.5 | 39.8 | 40.2 | 41.2 | 47.0 |
| BD 0600 | 16.1 | 19.1 | 24.3 | 26.2 | 29.2 | 32.0 | 29.5 | 31.6 | 34.1 | 37.4 | 38.1 | 38.8 | 39.5 | 45.4 |
| BD 0700 | 13.0 | 17.5 | 22.4 | 24.1 | 27.1 | 29.5 | 27.3 | 29.9 | 32.5 | 35.8 | 36.5 | 37.4 | 38.1 | 43.5 |
| BD 0800 | 10.7 | 16.1 | 21.2 | 22.7 | 25.2 | 27.6 | 26.4 | 29.0 | 31.3 | 34.4 | 34.4 | 36.0 | 36.7 | 41.6 |
| BD 0900 | 8.4 | 15.6 | 20.3 | 22.2 | 24.3 | 26.4 | 25.5 | 28.3 | 30.6 | 33.2 | 33.0 | 34.6 | 35.5 | 39.8 |
| BD 0A00 | 6.0 | 15.2 | 19.6 | 21.2 | 23.4 | 25.9 | 25.2 | 27.8 | 30.2 | 32.7 | 32.3 | 33.2 | 34.6 | 37.9 |
| BD 0B00 | 3.4 | 14.2 | 19.1 | 20.8 | 23.1 | 25.5 | 24.8 | 27.6 | 29.7 | 31.8 | 31.6 | 31.8 | 33.7 | 33.2 |
| BD 0C00 | 0.9 | 11.4 | 15.4 | 19.6 | 22.4 | 24.8 | 24.5 | 27.6 | 29.5 | 30.4 | 30.4 | 29.9 | 30.9 | 28.5 |
| BD 0D00 | 0.9 | 10.9 | 15.4 | 17.5 | 18.9 | 23.8 | 23.8 | 27.1 | 27.1 | 28.8 | 29.5 | 27.8 | 27.8 | 28.5 |
| BD 0E00 | 0.9 | 10.9 | 15.4 | 17.5 | 18.9 | 23.8 | 22.9 | 26.2 | 22.9 | 26.6 | 28.0 | 27.8 | 27.8 | 28.5 |
| BD 0F00 | 0.9 | 10.9 | 15.4 | 17.5 | 18.9 | 23.8 | 22.9 | 26.2 | 22.9 | 26.6 | 28.0 | 27.8 | 27.8 | 28.5 |
| BD 1000 | 0.9 | 10.9 | 15.4 | 17.5 | 18.9 | 23.8 | 22.9 | 26.2 | 22.9 | 26.6 | 28.0 | 27.8 | 27.8 | 28.5 |

Rows BD 0x0C00..0x1000 are identical, so the map saturates at high load.

#### Gaps
There are no unreferenced bytes in 0x8476-0x8715. Every byte not named directly (847F, 8481, 848E, 8490, 849C, 84A2, 84AF-84B3, 84B5-84B9, 84C0-84C1, 84C3-84C4, 84C6-84C7, 84C9-84CA, and the table bodies) is read through indexed addressing or is the low byte of a 16-bit constant. The tables 84CC..8715 are packed back-to-back.





## Part 2: Calibration catalogue 0x8700-0x8E5D (KL05, Mazda 626 KL V6, Denso)

Static analysis only. Raw image firmware/ECU_079753-1815.bin, CPU address = file offset + 0x8000.
Every value below was read from the image. Each layout comes from the code that reads it (the cross-reference list plus the annotated listing).
0x8700-0x8715 is the tail of MAP_SPARK_ADVANCE_BASE_8644 (15x14, 0x8644-0x8715), which belongs to range 0x8000-0x86FF and is not repeated here.

### 1. Table formats and interpolation

#### 1D tables

| Routine | Call convention | Layout / breakpoints |
|---|---|---|
| LIB_INTERP1D_U8 fe4a | A = index, B = fraction/256, X = table | out = X[i] + (X[i+1]-X[i])*B/256. When B = 0 only X[i] is read, so a table needs (max index + 1) bytes. The caller builds A:B, usually `(input - min) * k` with MUL, or GET_DE_NORMALIZED. |
| LIB_INTERP1D_U8_STEP32 fe63 | A = input (clamped to 0xE0) | A*8 -> index 0..7 with fraction, so 8 points at input 0x00,0x20,...,0xE0. Used for every coolant/IAT 8-point curve. |
| LIB_INTERP1D_U16 fe8f | A = index, B = fraction, X = word table | Same as the u8 version, with 16-bit words (index*2). The coolant tables are called with D = coolant*8 (index = coolant>>5, 8 points). |
| LIB_AXIS_NORMALIZE fe23 / LIB_TABLE1D_U8_HDR fe47 | 3-byte header [max,min,scale] at X-3 | Not used by any table in 0x8700-0x8E5D. All tables here have their axis scaling hard-coded in the caller. |
| Direct index (`TAB; ABX; LDAA 0,X`) | | No interpolation. Entry = high byte of `(input-min)*k`. |

Axes that recur:

- **rpm (GET_DE_NORMALIZED fe6f):** (clamp(ENGINE_SPEED_DE, 0x200..0x1C00) - 0x200)/2 -> index = (DE-0x200)/512. DE = rpm x 1.024, so the breakpoints are exactly 500, 1000, ... 7000 rpm (14 points). A shorter table (11 or 8 columns) is clamped at its last column (5500 or 4000 rpm).
- **Load (ENGINE_LOAD_BD):** air charge per 120 deg crank, raw units. The maps use (BD - 0x200) or (BD - 0x300); the high byte is the row index, so one row = 0x100 of BD. Values below the offset clamp to row 0. The rows are labelled with the BD value.
- **Coolant (COOLANT_TEMP_B1 / COOLANT_TEMP_FOR_CTRL_2CBB / COOLANT_TEMP_AT_START_B4):** NTC-linearised index, 0 = cold .. 0xFF = hot. The breakpoints 0x00..0xE0 are given in raw index units. The conversion to deg C is not proven; for orientation, the warm idle target is reached at 0xC0 and EGR is fully enabled at 0xA0.
- **IAT (INTAKE_AIR_TEMP_B5 / IAT_AT_START_B6):** same NTC index (same table 9E22 as coolant), 0 = cold.
- **Baro (BARO_PRESSURE_B7):** 0xCD = sea-level default. Factor tables have 0x80 = 1.0 at 0xCD.
- **Battery (BATTERY_VOLTAGE_B8):** raw ADC high byte. The conversion to volts is not established.

#### 2D maps (LIB_INTERP2D_U8 @ fee3)

Call: D (A = row index, B = row fraction) = first axis, $30/$31 (index, fraction) = second axis, X = map start.

- **Header:** 2 bytes at X-2 = [max row index R, max column index C]. Every map in this range has its header right before the data.
- **Layout:** row-major, (R+1) rows x (C+1) columns. A row is C+1 bytes long, and cell(r,c) = X[r*(C+1) + c]. Size = (R+1)*(C+1).
- **Clamping:** an index >= its maximum is set to the maximum with fraction 0. The last row and column are therefore used flat beyond the end of the axis.
- **Interpolation:** bilinear. The routine interpolates along the column axis in row r and in row r+1 (LIB_INTERP1D_U8), then blends the two results with the row fraction. It returns A = integer part and B = fraction.
- **Axes in this ROM:**
  - Rows (A) are always load: BD-0x200 or BD-0x300.
  - Columns ($30) are always rpm: GET_DE_NORMALIZED, 500 rpm per column.

Example: MAP_PURGE_DUTY_A_8BAE has header 0x8BAC = 0A 07, which gives 11 load rows x 8 rpm columns = 88 bytes (0x8BAE-0x8C05).

#### Units used below

- **Time bases:** RTI = 4.096 ms; main-loop tick = 8.192 ms; scheduler slot k runs every 2^(k+1) ticks.
- **TCNT:** 2 us per tick. The IAC valve PWM (PA3/OC5) has a period of 0x800 ticks = 4.096 ms.
- **Idle targets:** stored as /8 DE units, so rpm = v x 8 / 1.024 = v x 7.8125.
- **Spark advance:** 1 count = 0.234 deg crank (120/512, verified at d4c3-d4db). The count 0x49 means "spark exactly at reference event B". **Assumption:** event B is at about 10 deg BTDC, which gives deg BTDC = 10 + (v-73) x 0.234. Additive tables (EGR advance) are v x 0.234 deg.
- **Switch bits:** they are written as $53.x, $58.x, $7A.7 and so on, because their physical meaning is still open (see the 10_merged comments).
  - $53.3 selects the alternate map set throughout this range (A/T vs M/T or P/N candidate).
  - $58.6 / $58.7 are gear/selector states.
  - $7A.7 = A/C allowed.
  - $53.5 = large load switch.

### 2. Coverage and unreferenced bytes

All referenced addresses 0x8716-0x8E5D are covered. Unreferenced bytes:

| Range | Bytes | Content | Assessment |
|---|---|---|---|
| 0x8AED | 1 | 04 | Directly after TBL_ISC_AFTERSTART_IAT_DECAY_8AE5 (8 entries read, direct index 0..7). It has the same value as the last entries, so it is probably a 9th point of a 9-point table (like its twin 8ADC) that the code never reaches. |
| 0x8D8B-0x8D8C | 2 | 02 06 | Between the fan delays and the VRIS table. Not fill, so unused or spare constants. |
| 0x8DA2-0x8E0F | 110 | 3F x 110 | Padding (0x3F SWI fill, as in the code gaps). |

There are no other gaps. The scalar blocks 0x8A16-0x8A43, 0x8A59-0x8A7D, 0x8B99-0x8BA7, 0x8C60-0x8C6B, 0x8D78-0x8D8A and 0x8E10-0x8E32 are referenced byte by byte. 0x8E53-0x8E5D (dwell table) ends immediately before RESET_ENTRY 0x8E5E.



### 3. Catalogue (by address)

#### 0x8716-0x87E9  MAP_SPARK_ADVANCE_KNOCK_FALLBACK_8718

- **Type:** 2D map u8 15x14 (LIB_INTERP2D_U8, 2-byte header at X-2)
- **Axes / input:** rows: ENGINE_LOAD_BD - 0x200, 0x100 per row (row r = BD 0x(2+r)00; below 0x200 -> row 0); cols: GET_DE_NORMALIZED(ENGINE_SPEED_DE): 500 rpm per column, 500..7000 rpm
- **Output / units:** SPARK_MAP_BASE_2C13, spark-advance counts: 1 count = 0.234 deg crank (verified d4c3), 0x49 = spark at event B; deg BTDC = 10 + (v-73)*0.234 assuming event B = 10 deg BTDC
- **Meaning:** Base spark advance map used instead of MAP_SPARK_ADVANCE_BASE_8644 when IGN_KNOCK_FLAGS_71.3 is set (octane/knock limit reached or knock sensor fault); CALC_SPARK_BASE_MAP_2C13 @ce52
- **Confidence:** strong

Header at 0x8716 = 0E 0D (max row index 14, max column index 13) -> 15 rows x 14 columns = 210 bytes.

Header 0x8716/0x8717 directly follows MAP_SPARK_ADVANCE_BASE_8644 (0x8644-0x8715, other range).

Rows = ENGINE_LOAD_BD - 0x200, 0x100 per row (row r = BD 0x(2+r)00; below 0x200 -> row 0); columns = GET_DE_NORMALIZED(ENGINE_SPEED_DE): 500 rpm per column, 500..7000 rpm.

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0x0200 | 85 | 127 | 159 | 181 | 190 | 193 | 169 | 180 | 192 | 205 | 205 | 205 | 211 | 239 |
| BD 0x0300 | 112 | 163 | 167 | 181 | 190 | 193 | 169 | 180 | 192 | 205 | 205 | 205 | 211 | 239 |
| BD 0x0400 | 112 | 163 | 167 | 176 | 190 | 193 | 169 | 180 | 192 | 205 | 205 | 205 | 211 | 237 |
| BD 0x0500 | 112 | 131 | 149 | 157 | 171 | 180 | 166 | 176 | 186 | 199 | 200 | 202 | 206 | 231 |
| BD 0x0600 | 99 | 112 | 134 | 142 | 155 | 167 | 156 | 165 | 176 | 190 | 193 | 196 | 199 | 224 |
| BD 0x0700 | 86 | 105 | 126 | 133 | 146 | 156 | 147 | 158 | 169 | 183 | 186 | 190 | 193 | 216 |
| BD 0x0800 | 76 | 99 | 121 | 127 | 138 | 148 | 143 | 154 | 164 | 177 | 177 | 184 | 187 | 208 |
| BD 0x0900 | 66 | 97 | 117 | 125 | 134 | 143 | 139 | 151 | 161 | 172 | 171 | 178 | 182 | 200 |
| BD 0x0A00 | 56 | 95 | 114 | 121 | 130 | 141 | 138 | 149 | 159 | 170 | 168 | 172 | 178 | 192 |
| BD 0x0B00 | 45 | 79 | 113 | 119 | 129 | 139 | 136 | 148 | 157 | 166 | 165 | 166 | 174 | 172 |
| BD 0x0C00 | 18 | 60 | 93 | 114 | 122 | 137 | 127 | 142 | 156 | 160 | 160 | 158 | 162 | 152 |
| BD 0x0D00 | 15 | 55 | 73 | 90 | 98 | 128 | 102 | 129 | 146 | 153 | 156 | 149 | 149 | 152 |
| BD 0x0E00 | 15 | 55 | 73 | 90 | 98 | 122 | 102 | 105 | 124 | 145 | 150 | 149 | 149 | 152 |
| BD 0x0F00 | 15 | 55 | 73 | 90 | 98 | 122 | 102 | 105 | 109 | 135 | 145 | 149 | 149 | 152 |
| BD 0x1000 | 15 | 55 | 73 | 90 | 98 | 122 | 102 | 105 | 109 | 134 | 145 | 149 | 149 | 152 |

Same map in deg BTDC (assumption: event B = 10 deg BTDC; 0.234 deg/count):

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0x0200 | 12.8 | 22.6 | 30.1 | 35.3 | 37.4 | 38.1 | 32.5 | 35.0 | 37.8 | 40.9 | 40.9 | 40.9 | 42.3 | 48.8 |
| BD 0x0300 | 19.1 | 31.1 | 32.0 | 35.3 | 37.4 | 38.1 | 32.5 | 35.0 | 37.8 | 40.9 | 40.9 | 40.9 | 42.3 | 48.8 |
| BD 0x0400 | 19.1 | 31.1 | 32.0 | 34.1 | 37.4 | 38.1 | 32.5 | 35.0 | 37.8 | 40.9 | 40.9 | 40.9 | 42.3 | 48.4 |
| BD 0x0500 | 19.1 | 23.6 | 27.8 | 29.7 | 32.9 | 35.0 | 31.8 | 34.1 | 36.4 | 39.5 | 39.7 | 40.2 | 41.1 | 47.0 |
| BD 0x0600 | 16.1 | 19.1 | 24.3 | 26.1 | 29.2 | 32.0 | 29.4 | 31.5 | 34.1 | 37.4 | 38.1 | 38.8 | 39.5 | 45.3 |
| BD 0x0700 | 13.0 | 17.5 | 22.4 | 24.0 | 27.1 | 29.4 | 27.3 | 29.9 | 32.5 | 35.7 | 36.4 | 37.4 | 38.1 | 43.5 |
| BD 0x0800 | 10.7 | 16.1 | 21.2 | 22.6 | 25.2 | 27.6 | 26.4 | 29.0 | 31.3 | 34.3 | 34.3 | 36.0 | 36.7 | 41.6 |
| BD 0x0900 | 8.4 | 15.6 | 20.3 | 22.2 | 24.3 | 26.4 | 25.4 | 28.3 | 30.6 | 33.2 | 32.9 | 34.6 | 35.5 | 39.7 |
| BD 0x0A00 | 6.0 | 15.1 | 19.6 | 21.2 | 23.3 | 25.9 | 25.2 | 27.8 | 30.1 | 32.7 | 32.2 | 33.2 | 34.6 | 37.8 |
| BD 0x0B00 | 3.4 | 11.4 | 19.4 | 20.8 | 23.1 | 25.4 | 24.7 | 27.6 | 29.7 | 31.8 | 31.5 | 31.8 | 33.6 | 33.2 |
| BD 0x0C00 | -2.9 | 7.0 | 14.7 | 19.6 | 21.5 | 25.0 | 22.6 | 26.1 | 29.4 | 30.4 | 30.4 | 29.9 | 30.8 | 28.5 |
| BD 0x0D00 | -3.6 | 5.8 | 10.0 | 14.0 | 15.9 | 22.9 | 16.8 | 23.1 | 27.1 | 28.7 | 29.4 | 27.8 | 27.8 | 28.5 |
| BD 0x0E00 | -3.6 | 5.8 | 10.0 | 14.0 | 15.9 | 21.5 | 16.8 | 17.5 | 21.9 | 26.8 | 28.0 | 27.8 | 27.8 | 28.5 |
| BD 0x0F00 | -3.6 | 5.8 | 10.0 | 14.0 | 15.9 | 21.5 | 16.8 | 17.5 | 18.4 | 24.5 | 26.8 | 27.8 | 27.8 | 28.5 |
| BD 0x1000 | -3.6 | 5.8 | 10.0 | 14.0 | 15.9 | 21.5 | 16.8 | 17.5 | 18.4 | 24.3 | 26.8 | 27.8 | 27.8 | 28.5 |


Compared with MAP_SPARK_ADVANCE_BASE_8644 (same layout): 49 of 210 cells differ, all in rows 9,10,11,12,13,14 (BD >= 0x0B00); difference 8644-8718 = -1..37 counts (8718 is less advanced in 46 cells, max 8.7 deg; 3 cell(s) 1 count more advanced: row 9 col 2, row 10 col 5, row 12 col 9).

#### 0x87EA-0x886F  MAP_SPARK_EGR_ADV_53B3_87EC

- **Type:** 2D map u8 12x11 (LIB_INTERP2D_U8, 2-byte header at X-2)
- **Axes / input:** rows: ENGINE_LOAD_BD - 0x300, 0x100 per row (row r = BD 0x(3+r)00); cols: GET_DE_NORMALIZED, 500 rpm per column, 500..5500 rpm (clamped above)
- **Output / units:** SPARK_CORR_EGR_2C0C, additive spark-advance counts (added in mode-8 base sum), 0.234 deg/count
- **Meaning:** Extra advance while the EGR valve is open (EGR_POS_2CC0-EGR_ZERO_POS_2CC3 > CAL_EGR_ADV_THRESH_8491, no EGR fault, EGR variant) - map for MODE_FLAGS_53.3 set (d153)
- **Confidence:** working

Header at 0x87EA = 0B 0A (max row index 11, max column index 10) -> 12 rows x 11 columns = 132 bytes.

Rows = ENGINE_LOAD_BD - 0x300, 0x100 per row (row r = BD 0x(3+r)00); columns = GET_DE_NORMALIZED, 500 rpm per column, 500..5500 rpm (clamped above).

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0x0300 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| BD 0x0400 | 0 | 0 | 26 | 34 | 33 | 19 | 16 | 15 | 0 | 0 | 0 |
| BD 0x0500 | 0 | 0 | 32 | 32 | 32 | 17 | 9 | 9 | 11 | 18 | 0 |
| BD 0x0600 | 0 | 0 | 32 | 29 | 32 | 27 | 18 | 20 | 21 | 27 | 0 |
| BD 0x0700 | 0 | 0 | 27 | 32 | 27 | 27 | 19 | 21 | 19 | 25 | 0 |
| BD 0x0800 | 0 | 0 | 23 | 31 | 31 | 27 | 16 | 21 | 23 | 23 | 0 |
| BD 0x0900 | 0 | 0 | 21 | 24 | 26 | 29 | 16 | 16 | 22 | 23 | 0 |
| BD 0x0A00 | 0 | 0 | 14 | 14 | 16 | 17 | 16 | 15 | 17 | 15 | 0 |
| BD 0x0B00 | 0 | 0 | 11 | 12 | 15 | 15 | 13 | 10 | 15 | 14 | 0 |
| BD 0x0C00 | 0 | 0 | 9 | 6 | 6 | 7 | 4 | 4 | 11 | 13 | 0 |
| BD 0x0D00 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| BD 0x0E00 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

Additive advance in deg crank (0.234 deg/count):

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0x0300 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 |
| BD 0x0400 | 0.0 | 0.0 | 6.1 | 8.0 | 7.7 | 4.4 | 3.7 | 3.5 | 0.0 | 0.0 | 0.0 |
| BD 0x0500 | 0.0 | 0.0 | 7.5 | 7.5 | 7.5 | 4.0 | 2.1 | 2.1 | 2.6 | 4.2 | 0.0 |
| BD 0x0600 | 0.0 | 0.0 | 7.5 | 6.8 | 7.5 | 6.3 | 4.2 | 4.7 | 4.9 | 6.3 | 0.0 |
| BD 0x0700 | 0.0 | 0.0 | 6.3 | 7.5 | 6.3 | 6.3 | 4.4 | 4.9 | 4.4 | 5.9 | 0.0 |
| BD 0x0800 | 0.0 | 0.0 | 5.4 | 7.3 | 7.3 | 6.3 | 3.7 | 4.9 | 5.4 | 5.4 | 0.0 |
| BD 0x0900 | 0.0 | 0.0 | 4.9 | 5.6 | 6.1 | 6.8 | 3.7 | 3.7 | 5.1 | 5.4 | 0.0 |
| BD 0x0A00 | 0.0 | 0.0 | 3.3 | 3.3 | 3.7 | 4.0 | 3.7 | 3.5 | 4.0 | 3.5 | 0.0 |
| BD 0x0B00 | 0.0 | 0.0 | 2.6 | 2.8 | 3.5 | 3.5 | 3.0 | 2.3 | 3.5 | 3.3 | 0.0 |
| BD 0x0C00 | 0.0 | 0.0 | 2.1 | 1.4 | 1.4 | 1.6 | 0.9 | 0.9 | 2.6 | 3.0 | 0.0 |
| BD 0x0D00 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 |
| BD 0x0E00 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 |


#### 0x8870-0x88F5  MAP_SPARK_EGR_ADV_8872

- **Type:** 2D map u8 12x11 (LIB_INTERP2D_U8, 2-byte header at X-2)
- **Axes / input:** rows: ENGINE_LOAD_BD - 0x300, 0x100 per row; cols: GET_DE_NORMALIZED, 500 rpm per column, 500..5500 rpm
- **Output / units:** SPARK_CORR_EGR_2C0C, additive spark-advance counts (0.234 deg/count)
- **Meaning:** As 0x87EC but used when MODE_FLAGS_53.3 is clear (d15a); larger values
- **Confidence:** working

Header at 0x8870 = 0B 0A (max row index 11, max column index 10) -> 12 rows x 11 columns = 132 bytes.

Rows = ENGINE_LOAD_BD - 0x300, 0x100 per row; columns = GET_DE_NORMALIZED, 500 rpm per column, 500..5500 rpm.

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0x0300 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| BD 0x0400 | 0 | 0 | 65 | 75 | 65 | 42 | 31 | 30 | 0 | 0 | 0 |
| BD 0x0500 | 0 | 0 | 58 | 64 | 57 | 63 | 57 | 53 | 23 | 38 | 0 |
| BD 0x0600 | 0 | 0 | 51 | 52 | 49 | 53 | 38 | 40 | 43 | 47 | 0 |
| BD 0x0700 | 0 | 0 | 46 | 50 | 41 | 41 | 33 | 35 | 33 | 34 | 0 |
| BD 0x0800 | 0 | 0 | 39 | 42 | 34 | 34 | 28 | 26 | 27 | 28 | 0 |
| BD 0x0900 | 0 | 0 | 35 | 29 | 27 | 27 | 22 | 22 | 22 | 23 | 0 |
| BD 0x0A00 | 0 | 0 | 27 | 23 | 21 | 20 | 16 | 15 | 17 | 15 | 0 |
| BD 0x0B00 | 0 | 0 | 14 | 15 | 16 | 15 | 13 | 10 | 15 | 14 | 0 |
| BD 0x0C00 | 0 | 0 | 21 | 11 | 11 | 13 | 7 | 3 | 11 | 13 | 0 |
| BD 0x0D00 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| BD 0x0E00 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |

Additive advance in deg crank (0.234 deg/count):

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0x0300 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 |
| BD 0x0400 | 0.0 | 0.0 | 15.2 | 17.6 | 15.2 | 9.8 | 7.3 | 7.0 | 0.0 | 0.0 | 0.0 |
| BD 0x0500 | 0.0 | 0.0 | 13.6 | 15.0 | 13.3 | 14.7 | 13.3 | 12.4 | 5.4 | 8.9 | 0.0 |
| BD 0x0600 | 0.0 | 0.0 | 11.9 | 12.2 | 11.5 | 12.4 | 8.9 | 9.4 | 10.1 | 11.0 | 0.0 |
| BD 0x0700 | 0.0 | 0.0 | 10.8 | 11.7 | 9.6 | 9.6 | 7.7 | 8.2 | 7.7 | 8.0 | 0.0 |
| BD 0x0800 | 0.0 | 0.0 | 9.1 | 9.8 | 8.0 | 8.0 | 6.6 | 6.1 | 6.3 | 6.6 | 0.0 |
| BD 0x0900 | 0.0 | 0.0 | 8.2 | 6.8 | 6.3 | 6.3 | 5.1 | 5.1 | 5.1 | 5.4 | 0.0 |
| BD 0x0A00 | 0.0 | 0.0 | 6.3 | 5.4 | 4.9 | 4.7 | 3.7 | 3.5 | 4.0 | 3.5 | 0.0 |
| BD 0x0B00 | 0.0 | 0.0 | 3.3 | 3.5 | 3.7 | 3.5 | 3.0 | 2.3 | 3.5 | 3.3 | 0.0 |
| BD 0x0C00 | 0.0 | 0.0 | 4.9 | 2.6 | 2.6 | 3.0 | 1.6 | 0.7 | 2.6 | 3.0 | 0.0 |
| BD 0x0D00 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 |
| BD 0x0E00 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 | 0.0 |


#### 0x88F6-0x8A15  MAP_ISC_LOAD_ADDER_88F6

- **Type:** byte table 288 = 3 groups x 6 rows x 16, direct index (no interpolation)
- **Axes / input:** switch-combination index (see below)
- **Output / units:** ISC_LOAD_ADDER_STEADY_2C81, ISC flow units
- **Meaning:** Steady ISC air adder for the active combination of load inputs (A/C, electrical loads, $53.5 big load, gear/selector states)
- **Confidence:** confirmed (layout) / working (physical meaning of the switch bits)

Index B is built at df49-df89 (9-bit, the carry selects 0x89F6 = 0x88F6+0x100, so it is one contiguous 288-byte table 0x88F6-0x8A15):

- low nibble (column): bit3 = $53.6, bit2 = $53.1, bit1 = $53.4, bit0 = $57.1 (electrical-load type inputs);
- +0x10 per "load row" k: +0x10 if $7A.7 (A/C allowed); if $53.5: +0x20, +0x10 if $58.2, +0x10 more if $7A.7 => k = 0..5;
- +0x60 if $53.3 clear, another +0x60 if also $58.6 => three 96-byte groups.

Output ISC_LOAD_ADDER_STEADY_2C81 (ISC flow units, summed with kicks into 2C80, then x4 added to the ISC base flow).

| group / row \ low nibble | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | A | B | C | D | E | F |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| G0: $53.3 set / k0: no $53.5, no $7A.7 (+0x000) | 0 | 8 | 10 | 18 | 10 | 17 | 23 | 34 | 10 | 18 | 24 | 39 | 23 | 34 | 34 | 39 |
| G0: $53.3 set / k1: $7A.7 only (+0x010) | 78 | 78 | 84 | 84 | 79 | 79 | 87 | 87 | 89 | 89 | 89 | 89 | 89 | 89 | 89 | 89 |
| G0: $53.3 set / k2: $53.5 (+0x020) | 16 | 24 | 26 | 34 | 26 | 33 | 41 | 56 | 24 | 37 | 43 | 56 | 40 | 54 | 56 | 56 |
| G0: $53.3 set / k3: $53.5+$58.2 (+0x030) | 27 | 38 | 42 | 53 | 30 | 41 | 52 | 65 | 40 | 34 | 65 | 67 | 53 | 65 | 67 | 67 |
| G0: $53.3 set / k4: $53.5+$7A.7 (+0x040) | 100 | 100 | 108 | 108 | 106 | 106 | 111 | 111 | 104 | 104 | 111 | 111 | 111 | 111 | 111 | 111 |
| G0: $53.3 set / k5: $53.5+$7A.7+$58.2 (+0x050) | 106 | 106 | 111 | 111 | 103 | 103 | 111 | 111 | 114 | 114 | 114 | 114 | 114 | 114 | 114 | 114 |
| G1: $53.3 clear, $58.6 clear / k0: no $53.5, no $7A.7 (+0x060) | 0 | 10 | 14 | 24 | 14 | 24 | 29 | 34 | 8 | 18 | 26 | 34 | 26 | 34 | 34 | 37 |
| G1: $53.3 clear, $58.6 clear / k1: $7A.7 only (+0x070) | 85 | 85 | 91 | 91 | 90 | 90 | 97 | 97 | 93 | 93 | 96 | 96 | 103 | 103 | 103 | 103 |
| G1: $53.3 clear, $58.6 clear / k2: $53.5 (+0x080) | 16 | 22 | 24 | 36 | 26 | 34 | 41 | 48 | 20 | 30 | 38 | 56 | 40 | 56 | 62 | 62 |
| G1: $53.3 clear, $58.6 clear / k3: $53.5+$58.2 (+0x090) | 33 | 42 | 47 | 55 | 40 | 50 | 67 | 70 | 46 | 54 | 70 | 72 | 65 | 71 | 72 | 72 |
| G1: $53.3 clear, $58.6 clear / k4: $53.5+$7A.7 (+0x0A0) | 109 | 109 | 119 | 119 | 125 | 125 | 125 | 125 | 109 | 109 | 113 | 113 | 121 | 121 | 124 | 124 |
| G1: $53.3 clear, $58.6 clear / k5: $53.5+$7A.7+$58.2 (+0x0B0) | 114 | 114 | 121 | 121 | 123 | 123 | 123 | 123 | 118 | 118 | 118 | 118 | 123 | 123 | 123 | 123 |
| G2: $53.3 clear, $58.6 set / k0: no $53.5, no $7A.7 (+0x0C0) | 0 | 10 | 16 | 28 | 14 | 26 | 46 | 60 | 8 | 20 | 42 | 56 | 47 | 56 | 56 | 62 |
| G2: $53.3 clear, $58.6 set / k1: $7A.7 only (+0x0D0) | 120 | 120 | 123 | 123 | 123 | 123 | 128 | 128 | 120 | 120 | 128 | 128 | 134 | 134 | 134 | 134 |
| G2: $53.3 clear, $58.6 set / k2: $53.5 (+0x0E0) | 20 | 36 | 36 | 39 | 32 | 36 | 52 | 69 | 20 | 33 | 52 | 69 | 64 | 69 | 70 | 74 |
| G2: $53.3 clear, $58.6 set / k3: $53.5+$58.2 (+0x0F0) | 40 | 50 | 54 | 60 | 48 | 56 | 77 | 77 | 50 | 59 | 76 | 76 | 77 | 77 | 77 | 77 |
| G2: $53.3 clear, $58.6 set / k4: $53.5+$7A.7 (+0x100) | 138 | 138 | 138 | 138 | 150 | 150 | 150 | 150 | 138 | 138 | 145 | 145 | 150 | 150 | 154 | 154 |
| G2: $53.3 clear, $58.6 set / k5: $53.5+$7A.7+$58.2 (+0x110) | 159 | 159 | 162 | 162 | 159 | 159 | 162 | 162 | 159 | 159 | 162 | 162 | 162 | 162 | 162 | 162 |


#### 0x8A16-0x8A43  ISC load kicks, decays and steady adders (scalars, CALC_ISC_FLOW_REQUEST_AND_DUTY / UPDATE_ISC_MODE_AND_DECAY_KICKS)

All values are ISC flow units (same unit as 2C80; summed and x4 into the request). Kicks are loaded on the rising (or falling) edge of an input, then reduced by their decay step on every call of UPDATE_ISC_MODE_AND_DECAY_KICKS (e485).

| addr | name | type | raw | physical | meaning | conf. |
|---|---|---|---|---|---|---|
| 0x8A16 | CAL_ISC_KICK_7A7_ON_8A16 | u8 | 0x00 (0) |  | Kick 2C86 loaded when A/C allowed ($7A.7) turns on (decays by 8A34) | confirmed |
| 0x8A17 | CAL_ISC_RAMPIN_7A7_58_7_8A17 | u8 | 0x1E (30) |  | A/C-on ramp-in 2C87 (subtracted from adder sum, decays by 8A1D) when $58.7 | confirmed |
| 0x8A18 | CAL_ISC_RAMPIN_7A7_58_6_8A18 | u8 | 0x1E (30) |  | A/C-on ramp-in 2C87 when $58.6 | confirmed |
| 0x8A19 | CAL_ISC_RAMPIN_7A7_OTHER_8A19 | u8 | 0x00 (0) |  | A/C-on ramp-in 2C87 when neither $58.7 nor $58.6 | confirmed |
| 0x8A1A | CAL_ISC_KICK_7A7_OFF_58_7_8A1A | u8 | 0x1E (30) |  | Kick 2C88 when A/C allowed turns off, $58.7 (decays by 8A1E) | confirmed |
| 0x8A1B | CAL_ISC_KICK_7A7_OFF_58_6_8A1B | u8 | 0x1E (30) |  | Kick 2C88 on A/C off, $58.6 | confirmed |
| 0x8A1C | CAL_ISC_KICK_7A7_OFF_OTHER_8A1C | u8 | 0x00 (0) |  | Kick 2C88 on A/C off, other | confirmed |
| 0x8A1D | CAL_ISC_RAMPIN_7A7_DECAY_8A1D | u8 | 0x01 (1) |  | Decay step of 2C87 per call of e485 (slot 2) | confirmed |
| 0x8A1E | CAL_ISC_KICK_7A7_OFF_DECAY_8A1E | u8 | 0x01 (1) |  | Decay step of 2C88 per call | confirmed |
| 0x8A1F | CAL_ISC_KICK_53_5_8A1F | u8 | 0x30 (48) |  | Kick 2C89 when $53.5 turns on, $58.2 set, $53.3 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A20 | CAL_ISC_KICK_53_5_ON_B58_2_N53_3_8A20 | u8 | 0x40 (64) |  | Kick 2C89 when $53.5 turns on, $58.2 set, !$53.3 & !$58.6 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A21 | CAL_ISC_KICK_53_5_ON_B58_2_N53_3_58_6_8A21 | u8 | 0x38 (56) |  | Kick 2C89 when $53.5 turns on, $58.2 set, !$53.3 & $58.6 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A22 | CAL_ISC_KICK_53_5_ON_NB58_2_53_3_8A22 | u8 | 0x28 (40) |  | Kick 2C89 when $53.5 turns on, $58.2 clear, $53.3 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A23 | CAL_ISC_KICK_53_5_ON_NB58_2_N53_3_8A23 | u8 | 0x28 (40) |  | Kick 2C89 when $53.5 turns on, $58.2 clear, !$53.3 & !$58.6 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A24 | CAL_ISC_KICK_53_5_ON_NB58_2_N53_3_58_6_8A24 | u8 | 0x28 (40) |  | Kick 2C89 when $53.5 turns on, $58.2 clear, !$53.3 & $58.6 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A25 | CAL_ISC_KICK_53_5_OFF_B58_2_53_3_8A25 | u8 | 0x00 (0) |  | Kick 2C8A when $53.5 turns off, $58.2 set, $53.3 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A26 | CAL_ISC_KICK_53_5_OFF_B58_2_N53_3_8A26 | u8 | 0x00 (0) |  | Kick 2C8A when $53.5 turns off, $58.2 set, !$53.3 & !$58.6 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A27 | CAL_ISC_KICK_53_5_OFF_B58_2_N53_3_58_6_8A27 | u8 | 0x00 (0) |  | Kick 2C8A when $53.5 turns off, $58.2 set, !$53.3 & $58.6 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A28 | CAL_ISC_KICK_53_5_OFF_NB58_2_53_3_8A28 | u8 | 0x00 (0) |  | Kick 2C8A when $53.5 turns off, $58.2 clear, $53.3 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A29 | CAL_ISC_KICK_53_5_OFF_NB58_2_N53_3_8A29 | u8 | 0x00 (0) |  | Kick 2C8A when $53.5 turns off, $58.2 clear, !$53.3 & !$58.6 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A2A | CAL_ISC_KICK_53_5_OFF_NB58_2_N53_3_58_6_8A2A | u8 | 0x00 (0) |  | Kick 2C8A when $53.5 turns off, $58.2 clear, !$53.3 & $58.6 (X=8A1F/8A22/8A25/8A28 by $58.2, +1 if !$53.3, +1 more if $58.6) | confirmed |
| 0x8A2B | CAL_ISC_KICK_53_5_OFF_DECAY_53_3_8A2B | u8 | 0x01 (1) |  | Decay of 2C8A when $53.3 | confirmed |
| 0x8A2C | CAL_ISC_KICK_53_5_OFF_DECAY_OTHER_8A2C | u8 | 0x07 (7) |  | Decay of 2C8A when !$53.3 & !$58.6 | confirmed |
| 0x8A2D | CAL_ISC_KICK_53_5_OFF_DECAY_58_6_8A2D | u8 | 0x07 (7) |  | Decay of 2C8A when !$53.3 & $58.6 | confirmed |
| 0x8A2E | CAL_ISC_KICK_OTHER_LOADS_8A2E | u8 | 0x28 (40) |  | Kick 2C8B on $57.1 rising, $53.3 set | confirmed |
| 0x8A2F | CAL_ISC_KICK_57_1_N53_3_8A2F | u8 | 0x28 (40) |  | Kick 2C8B on $57.1 rising, $53.3 clear | confirmed |
| 0x8A30 | CAL_ISC_KICK_53_4_8A30 | u8 | 0x3D (61) |  | Kick 2C8C on $53.4 rising | confirmed |
| 0x8A31 | CAL_ISC_KICK_53_1_8A31 | u8 | 0x00 (0) |  | Kick 2C8D on $53.1 rising | confirmed |
| 0x8A32 | CAL_ISC_KICK_53_6_8A32 | u8 | 0x00 (0) |  | Kick 2C8E on $53.6 rising | confirmed |
| 0x8A33 | CAL_ISC_KICK_53_7_8A33 | u8 | 0x00 (0) |  | Kick 2C8F on $53.7 rising | confirmed |
| 0x8A34 | CAL_ISC_KICK_7A7_ON_DECAY_8A34 | u8 | 0x01 (1) |  | Decay of 2C86 | confirmed |
| 0x8A35 | CAL_ISC_KICK_53_5_ON_DECAY_53_3_8A35 | u8 | 0x0C (12) |  | Decay of 2C89 when $53.3 | confirmed |
| 0x8A36 | CAL_ISC_KICK_53_5_ON_DECAY_OTHER_8A36 | u8 | 0x0C (12) |  | Decay of 2C89 when !$53.3 & !$58.6 | confirmed |
| 0x8A37 | CAL_ISC_KICK_53_5_ON_DECAY_58_6_8A37 | u8 | 0x0C (12) |  | Decay of 2C89 when !$53.3 & $58.6 | confirmed |
| 0x8A38 | CAL_ISC_KICK_57_1_DECAY_8A38 | u8 | 0x02 (2) |  | Decay step of kick 2C8B per call of e485 | confirmed |
| 0x8A39 | CAL_ISC_KICK_53_4_DECAY_8A39 | u8 | 0x18 (24) |  | Decay step of kick 2C8C per call of e485 | confirmed |
| 0x8A3A | CAL_ISC_KICK_53_1_DECAY_8A3A | u8 | 0x01 (1) |  | Decay step of kick 2C8D per call of e485 | confirmed |
| 0x8A3B | CAL_ISC_KICK_53_6_DECAY_8A3B | u8 | 0x01 (1) |  | Decay step of kick 2C8E per call of e485 | confirmed |
| 0x8A3C | CAL_ISC_KICK_53_7_DECAY_8A3C | u8 | 0x01 (1) |  | Decay step of kick 2C8F per call of e485 | confirmed |
| 0x8A3D | CAL_ISC_KICK_58_6_DECAY_8A3D | u8 | 0x01 (1) |  | Decay step of kick 2C90 per call of e485 | confirmed |
| 0x8A3E | CAL_ISC_ADDER_53_7_8A3E | u8 | 0x06 (6) |  | Steady adder 2C83 while $53.7, $53.3 set | confirmed |
| 0x8A3F | CAL_ISC_ADDER_53_7_OTHER_8A3F | u8 | 0x08 (8) |  | Steady adder 2C83 while $53.7, !$53.3 & !$58.6 | confirmed |
| 0x8A40 | CAL_ISC_ADDER_53_7_58_6_8A40 | u8 | 0x0C (12) |  | Steady adder 2C83 while $53.7, !$53.3 & $58.6 | confirmed |
| 0x8A41 | CAL_ISC_ADDER_53_0_8A41 | u8 | 0x00 (0) |  | Steady adder 2C84 while $53.0, $53.3 set | confirmed |
| 0x8A42 | CAL_ISC_ADDER_53_0_OTHER_8A42 | u8 | 0x00 (0) |  | Steady adder 2C84 while $53.0, !$53.3 & !$58.6 | confirmed |
| 0x8A43 | CAL_ISC_ADDER_53_0_58_6_8A43 | u8 | 0x00 (0) |  | Steady adder 2C84 while $53.0, !$53.3 & $58.6 | confirmed |


#### 0x8A44-0x8A4B  TBL_ISC_KICK_58_6_VS_COOLANT_8A44

- **Type:** 1D u8, 8 pts (LIB_INTERP1D_U8_STEP32)
- **Axes / input:** COOLANT_TEMP_B1 (0 cold..FF hot, clamp 0xE0, 0x20/pt)
- **Output / units:** ISC_KICK_58_6_ON_2C90, ISC flow units
- **Meaning:** Kick added to the ISC request when $58.6 comes on (gear-engagement candidate); decays by 8A3D
- **Confidence:** confirmed

| coolant B1 | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 0 | 0 | 0 | 44 | 32 | 20 | 16 | 16 |


#### 0x8A4C-0x8A4C  Idle target filter

| addr | name | type | raw | physical | meaning | conf. |
|---|---|---|---|---|---|---|
| 0x8A4C | CAL_ISC_TARGET_FILTER_8A4C | u8 | 0xD8 (216) |  | LIB_FILTER16 coefficient for IDLE_TARGET_RPM_2CAA (blend weight /256) | confirmed |


#### 0x8A4D-0x8A58  CAL_ISC_TARGET_MIN_LOADS_8A4D

- **Type:** u8 array 4 rows x 3 columns (X base by column, offsets 0/3/6/9 by row)
- **Axes / input:** column by $53.3/$58.6, row by active load input
- **Output / units:** minimum idle target /8 in DE units (x8/1.024 = rpm)
- **Meaning:** Minimum idle target while a load is active: 2CAE = max of active rows, then max with coolant target; x8 -> 2CAC
- **Confidence:** confirmed

| condition \ column | col0: $53.3 (X=8A4D) | col1: !$53.3 & !$58.6 (X=8A4E) | col2: !$53.3 & $58.6 (X=8A4F) |
|---|---|---|---|
| +0: $7A.7 (A/C allowed) | 106 (828 rpm) | 106 (828 rpm) | 102 (797 rpm) |
| +3: $53.5 | 84 (656 rpm) | 84 (656 rpm) | 80 (625 rpm) |
| +6: two of $53.6/$53.4/$53.1 | 90 (703 rpm) | 90 (703 rpm) | 90 (703 rpm) |
| +9: PIA PB4 read back low | 109 (852 rpm) | 109 (852 rpm) | 105 (820 rpm) |


#### 0x8A59-0x8A7D  ISC learning / feedback / limits (scalars)

| addr | name | type | raw | physical | meaning | conf. |
|---|---|---|---|---|---|---|
| 0x8A59 | CAL_ISC_LEARN_DELAY_8A59 | u8 | 0x13 (19) |  | Calls with stable feedback before learning (2CB4 reload) | confirmed |
| 0x8A5A-0x8A5B | CAL_ISC_LEARN_MAX_8A5A | u16 | 0x028B (651) |  | Upper limit of learned ISC flow KAM $1C (also warm-start validity check 96c4) | confirmed |
| 0x8A5C-0x8A5D | CAL_ISC_LEARN_MIN_8A5C | u16 | 0x01D2 (466) |  | Lower limit of learned ISC flow KAM $1C | confirmed |
| 0x8A5E | CAL_ISC_ERROR_AVG_N_8A5E | u8 | 0x40 (64) |  | Number of \|rpm error\| samples averaged into 2CA6 | confirmed |
| 0x8A5F | CAL_ISC_STABLE_ERROR_8A5F | u8 | 0x20 (32) | 31 rpm | Mean \|rpm error\| limit for stable idle $77.6 (DE units) | confirmed |
| 0x8A60 | CAL_ISC_LEARN_SAMPLES_8A60 | u8 | 0x40 (64) |  | Integrator samples averaged per learning step | confirmed |
| 0x8A61 | CAL_ISC_DASHPOT_GAIN_58_6_8A61 | u8 | 0x70 (112) |  | Dashpot rpm gain used when $58.6 (instead of TBL 8B75) | confirmed |
| 0x8A62 | CAL_ISC_DASHPOT_TPS_SPAN_8A62 | u8 | 0x0B (11) |  | TPS opening (8-bit counts above closed+deadband) for full dashpot | confirmed |
| 0x8A63 | CAL_ISC_DASHPOT_DECAY_8A63 | u8 | 0x08 (8) |  | Dashpot 2C91 decay step (normal) | confirmed |
| 0x8A64 | CAL_ISC_DASHPOT_DECAY_ALT_8A64 | u8 | 0x08 (8) |  | Dashpot 2C91 decay step when !$58.7 and OUTPUT_INHIBIT_COUNTER_19B active | confirmed |
| 0x8A65 | CAL_DASHPOT_FUEL_DELAY_THRESH_8A65 | u8 | 0x01 (1) |  | Fuel state delay FUEL_STATE_DELAY_18A is held (bb8d) / only counts down (bce2) while dashpot 2C91 <= this | strong |
| 0x8A66 | CAL_ISC_TRANSIENT_LIMITS_8A66 | u8 | 0x1C (28) |  | Transient compensation: rate 2C6F low threshold (gain 0 below) | working |
| 0x8A67 | CAL_ISC_TRANSIENT_HIGH_8A67 | u8 | 0x20 (32) |  | Transient compensation: rate high threshold (full gain at/above) | working |
| 0x8A68 | CAL_ISC_TRANSIENT_GAIN_MAX_8A68 | u8 | 0xE8 (232) |  | Transient compensation: max gain 2C6E (linear between 8A66 and 8A67) | working |
| 0x8A69 | CAL_ISC_TRANSIENT_FILTER_8A69 | u8 | 0xE8 (232) |  | LIB_FILTER16 coefficient for filtered per-rev flow 2C68 (e045) | working |
| 0x8A6A | CAL_ISC_IDLE_ENTRY_RED_8A6A | u8 | 0x15 (21) |  | Idle-entry reduction 2C96 when $53.3 (x8 flow units, subtracted) | working |
| 0x8A6B | CAL_ISC_IDLE_ENTRY_RED_N53_3_8A6B | u8 | 0x08 (8) |  | Idle-entry reduction 2C96 when !$53.3 | working |
| 0x8A6C | CAL_ISC_IDLE_ENTRY_RED_DECAY_8A6C | u8 | 0x02 (2) |  | Decay step of 2C96 (e5c6) | confirmed |
| 0x8A6D | CAL_ISC_FB_RELAX_STEP_8A6D | u8 | 0x0C (12) |  | Integrator 2C9A relax step towards 0x400 when feedback off | confirmed |
| 0x8A6E | CAL_IDLE_HOLD_TIME_8A6E | u8 | 0x04 (4) |  | Reload of IDLE_HOLD_TIMER_2CB5 (x65 ms) while $74.4 | working |
| 0x8A6F | CAL_ISC_FB_MAX_8A6F | u8 | 0xC0 (192) | cap 0x0600 | Integrator cap /8 (x8 = 0x600) | confirmed |
| 0x8A70-0x8A71 | CAL_ISC_FB_NEUTRAL_8A70 | u16 | 0x0400 (1024) |  | Integrator neutral value | confirmed |
| 0x8A72-0x8A73 | CAL_ISC_FLOW_MAX_8A72 | u16 | 0x0B85 (2949) |  | Maximum ISC flow request 2C58 | confirmed |
| 0x8A74 | CAL_ISC_OVERSPEED_INTERVAL_8A74 | u8 | 0x17 (23) |  | Calls between overspeed-reduction steps (2C98 reload) | confirmed |
| 0x8A75 | CAL_ISC_OVERSPEED_MAX_8A75 | u8 | 0xFF (255) |  | Maximum overspeed reduction 2C97 | confirmed |
| 0x8A76 | CAL_ISC_RPM_ADDER_RAMP_8A76 | u8 | 0x40 (64) |  | 2C5D ramp-up step (limited by TBL 8B83) | confirmed |
| 0x8A77 | CAL_ISC_RPM_ADDER_RAMP_DOWN_8A77 | u8 | 0x40 (64) |  | 2C5D ramp-down step | confirmed |
| 0x8A78 | CAL_ISC_NEAR_TARGET_TIME_8A78 | u8 | 0x5B (91) |  | Reload of ISC_NEAR_TARGET_TIMER_2CBA | confirmed |
| 0x8A79-0x8A7A | CAL_ISC_NEAR_TARGET_SET_8A79 | u16 | 0x0033 (51) | 50 rpm | $76.1 set while rpm < target + this (DE units) | confirmed |
| 0x8A7B-0x8A7C | CAL_ISC_NEAR_TARGET_CLR_8A7B | u16 | 0x0166 (358) | 350 rpm | $76.1 cleared at rpm >= target + this | confirmed |
| 0x8A7D | CAL_ISC_TRANSIENT_NEAR_TGT_ENA_8A7D | u8 | 0x01 (1) |  | Nonzero: per-rev transient compensation at idle only while 2CBA timer runs (e116) | confirmed |


#### 0x8A7E-0x8AA9  TBL_ISC_FLOW_TO_ONTIME_8A7E

- **Type:** 1D u16, 22 pts (LIB_INTERP1D_U16)
- **Axes / input:** ISC_FLOW_REQUEST_2C58 (clamp 0xC00): F<0x300 -> index F/64 (pts 0..12, 64 flow units apart); F>=0x300 -> index (F>>8)+9 (pts 12..21, 256 apart)
- **Output / units:** IAC_DUTY_ONTIME_2C56 in TCNT ticks (2 us); PWM period 0x800 ticks = 4.096 ms; clamped 8E27..8E25
- **Meaning:** IAC valve linearisation: required air flow -> valve on-time
- **Confidence:** strong

| flow 2C58 | 0x000 | 0x040 | 0x080 | 0x0C0 | 0x100 | 0x140 | 0x180 | 0x1C0 | 0x200 | 0x240 | 0x280 | 0x2C0 | 0x300 | 0x400 | 0x500 | 0x600 | 0x700 | 0x800 | 0x900 | 0xA00 | 0xB00 | 0xC00 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 486 | 645 | 710 | 760 | 800 | 835 | 865 | 895 | 925 | 955 | 985 | 1010 | 1040 | 1135 | 1240 | 1335 | 1425 | 1505 | 1600 | 1680 | 1750 | 2049 |
| duty % | 23.7 | 31.5 | 34.7 | 37.1 | 39.1 | 40.8 | 42.2 | 43.7 | 45.2 | 46.6 | 48.1 | 49.3 | 50.8 | 55.4 | 60.5 | 65.2 | 69.6 | 73.5 | 78.1 | 82.0 | 85.4 | 100.0 |


#### 0x8AAA-0x8AB3  TBL_ISC_FB_STEP_VS_ERROR_8AAA

- **Type:** 1D u8, 10 entries, direct index (no interpolation)
- **Axes / input:** |ENGINE_SPEED_DE - IDLE_TARGET_RPM_2CAA| clamp 0xA0: index = (err-0x10)>>4 (entry i for err 16+16i .. 31+16i DE units)
- **Output / units:** integrator step added to / subtracted from ISC_FB_INTEGRATOR_2C9A per call
- **Meaning:** ISC idle-speed feedback gain vs speed error
- **Confidence:** confirmed

| \|err\| from (DE / rpm) | <32/31 | 32/31 | 48/47 | 64/62 | 80/78 | 96/94 | 112/109 | 128/125 | 144/141 | 160/156 |
|---|---|---|---|---|---|---|---|---|---|---|
| value | 0 | 2 | 2 | 4 | 6 | 8 | 10 | 10 | 12 | 14 |


#### 0x8AB4-0x8ABB  TBL_ISC_FB_FLOOR_VS_COOLANT_8AB4

- **Type:** 1D u8, 8 pts (STEP32)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** value x8 (D>>5) = integrator floor ISC_FB_FLOOR_2C9E (also learn-ready check in e5d7)
- **Meaning:** Lower limit of ISC feedback integrator vs coolant
- **Confidence:** confirmed

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 0 | 0 | 0 | 0 | 0 | 0 | 96 | 96 |
| floor | 0x000 | 0x000 | 0x000 | 0x000 | 0x000 | 0x000 | 0x300 | 0x300 |


#### 0x8ABC-0x8AC3  TBL_ISC_AFTERSTART_COOLANT_8ABC

- **Type:** 1D u8, 8 pts (STEP32)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** ISC_AFTERSTART_ADDER_COOLANT_2C7A initial value (flow units, x4 into request)
- **Meaning:** After-start ISC air adder set during start phase $67.0, $53.3 set
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 255 | 255 | 192 | 72 | 54 | 39 | 39 | 39 |


#### 0x8AC4-0x8ACB  TBL_ISC_AFTERSTART_COOLANT_N53_3_8AC4

- **Type:** 1D u8, 8 pts (STEP32)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** ISC_AFTERSTART_ADDER_COOLANT_2C7A initial value
- **Meaning:** As 8ABC for $53.3 clear
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 255 | 255 | 192 | 128 | 78 | 64 | 64 | 64 |


#### 0x8ACC-0x8AD3  TBL_ISC_AFTERSTART_DECAY_8ACC

- **Type:** 1D u8, 8 entries direct index
- **Axes / input:** COOLANT_TEMP_AT_START_B4 >> 5 (clamp 0xE0)
- **Output / units:** decay step of 2C7A per call (e475); also x8 added to integrator compare in e874
- **Meaning:** Decay rate of the coolant after-start adder vs coolant at start
- **Confidence:** strong

| coolant at start B4 | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 5 | 5 | 5 | 2 | 3 | 4 | 4 | 4 |


#### 0x8AD4-0x8ADB  TBL_ISC_DASHPOT_GAIN_VS_COOLANT_8AD4

- **Type:** 1D u8, 8 entries direct index
- **Axes / input:** COOLANT_TEMP_B1 >> 5 (clamp 0xE0)
- **Output / units:** factor multiplied with the rpm gain -> ISC_DASHPOT_GAIN_2C95 = tbl*gain/128
- **Meaning:** Dashpot (throttle-close air hold) gain vs coolant
- **Confidence:** confirmed

| coolant B1 | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 145 | 145 | 145 | 145 | 145 | 145 | 128 | 128 |


#### 0x8ADC-0x8AE4  TBL_ISC_AFTERSTART_IAT_8ADC

- **Type:** 1D u8, 9 pts (LIB_INTERP1D_U8, index 0..7 + fraction)
- **Axes / input:** (INTAKE_AIR_TEMP_B5 - 0x80)*16 -> index (B5-0x80)/16; 0 below 0x80
- **Output / units:** ISC_AFTERSTART_ADDER_IAT_2C7B initial value
- **Meaning:** Hot-restart ISC adder vs intake air temperature (only hot IAT >= 0x80 contributes)
- **Confidence:** strong

| IAT B5 | 0x80 | 0x90 | 0xA0 | 0xB0 | 0xC0 | 0xD0 | 0xE0 | 0xF0 | (0x100) |
|---|---|---|---|---|---|---|---|---|---|
| value | 32 | 32 | 78 | 78 | 78 | 96 | 96 | 96 | 96 |


#### 0x8AE5-0x8AEC  TBL_ISC_AFTERSTART_IAT_DECAY_8AE5

- **Type:** 1D u8, 8 entries direct index
- **Axes / input:** (IAT_AT_START_B6 - 0x80) >> 4
- **Output / units:** decay step of 2C7B per call (e43b); also x8 in integrator compare (e89a)
- **Meaning:** Decay of the hot-restart adder vs IAT at start
- **Confidence:** strong

| IAT at start B6 | 0x80 | 0x90 | 0xA0 | 0xB0 | 0xC0 | 0xD0 | 0xE0 | 0xF0 |
|---|---|---|---|---|---|---|---|---|
| value | 1 | 1 | 4 | 4 | 4 | 4 | 4 | 4 |


#### 0x8AEE-0x8AFD  TBL_ISC_AIR_OFFSET_VS_COOLANT_8AEE

- **Type:** U16 8 pts (LIB_INTERP1D_U16 with index = coolant*8)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB (0xC0 in fixed mode $74.6), 0x20/pt
- **Output / units:** ISC_AIR_OFFSET_2C5A (flow units, subtracted from request)
- **Meaning:** Coolant-dependent air offset subtracted from the ISC request, $53.3 set
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 3064 | 3064 | 2228 | 1335 | 860 | 655 | 614 | 614 |


#### 0x8AFE-0x8B0D  TBL_ISC_AIR_OFFSET_VS_COOLANT_N53_3_8AFE

- **Type:** U16 8 pts (LIB_INTERP1D_U16 with index = coolant*8)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** ISC_AIR_OFFSET_2C5A
- **Meaning:** As 8AEE for $53.3 clear
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 3064 | 3064 | 2228 | 1335 | 860 | 783 | 705 | 705 |


#### 0x8B0E-0x8B1D  TBL_ISC_BASE_FLOW_C_8B0E

- **Type:** U16 8 pts (LIB_INTERP1D_U16 with index = coolant*8)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB (index fixed 0x600 = coolant 0xC0 in fixed mode)
- **Output / units:** ISC_BASE_FLOW_C_2C77 = tbl x TBL_ISC_BARO_FACTOR_8E4B/128
- **Meaning:** ISC base flow vs coolant, default selection (not $58.6, not $58.7-without-A/C), $53.3 set
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 4915 | 2170 | 1644 | 1091 | 701 | 557 | 439 | 439 |


#### 0x8B1E-0x8B2D  TBL_ISC_BASE_FLOW_C_N53_3_8B1E

- **Type:** U16 8 pts (LIB_INTERP1D_U16 with index = coolant*8)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** ISC_BASE_FLOW_C_2C77
- **Meaning:** As 8B0E for $53.3 clear
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 4915 | 2920 | 1851 | 1110 | 840 | 655 | 506 | 506 |


#### 0x8B2E-0x8B3D  TBL_ISC_BASE_FLOW_A_8B2E

- **Type:** U16 8 pts (LIB_INTERP1D_U16 with index = coolant*8)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** ISC_BASE_FLOW_A_2C73
- **Meaning:** ISC base flow vs coolant used when $58.7 and A/C not allowed
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 4915 | 2170 | 1644 | 1091 | 701 | 557 | 439 | 439 |


#### 0x8B3E-0x8B4D  TBL_ISC_BASE_FLOW_B_8B3E

- **Type:** U16 8 pts (LIB_INTERP1D_U16 with index = coolant*8)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** ISC_BASE_FLOW_B_2C75
- **Meaning:** ISC base flow vs coolant used when $58.6
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 4915 | 2920 | 1853 | 1110 | 840 | 655 | 602 | 602 |


#### 0x8B4E-0x8B55  TBL_IDLE_TARGET_DEFAULT_VS_ECT_8B4E

- **Type:** 1D u8, 8 pts (STEP32)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** IDLE_TARGET_DEFAULT_2CB1, idle target /8 in DE units (x8/1.024 = rpm)
- **Meaning:** Coolant idle-speed target, default case
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 230 | 230 | 218 | 160 | 128 | 96 | 84 | 84 |
| rpm | 1797 | 1797 | 1703 | 1250 | 1000 | 750 | 656 | 656 |


#### 0x8B56-0x8B5D  TBL_IDLE_TARGET_A_VS_ECT_8B56

- **Type:** 1D u8, 8 pts (STEP32)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** IDLE_TARGET_A_2CAF (/8 DE units)
- **Meaning:** Coolant idle target used when $58.7 and A/C not allowed (identical to 8B4E here)
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 230 | 230 | 218 | 160 | 128 | 96 | 84 | 84 |
| rpm | 1797 | 1797 | 1703 | 1250 | 1000 | 750 | 656 | 656 |


#### 0x8B5E-0x8B65  TBL_IDLE_TARGET_B_VS_ECT_8B5E

- **Type:** 1D u8, 8 pts (STEP32)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** IDLE_TARGET_B_2CB0 (/8 DE units)
- **Meaning:** Coolant idle target used when $58.6 (lower; in-gear/Drive candidate)
- **Confidence:** strong

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 154 | 154 | 141 | 115 | 99 | 87 | 80 | 80 |
| rpm | 1203 | 1203 | 1102 | 898 | 773 | 680 | 625 | 625 |


#### 0x8B66-0x8B6D  TBL_IDLE_THRESHOLD_OFS_8B66

- **Type:** 1D u8, 8 pts (STEP32)
- **Axes / input:** COOLANT_TEMP_FOR_CTRL_2CBB
- **Output / units:** value/4 added to target/32 -> IDLE_RPM_THRESHOLD_2CB2 (DE/32 units = 31.25 rpm)
- **Meaning:** Offset above idle target for the idle/decel rpm threshold used by a465/a8c4
- **Confidence:** confirmed

| coolant 2CBB | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 64 | 64 | 64 | 64 | 64 | 64 | 64 | 64 |
| offset rpm | 500 | 500 | 500 | 500 | 500 | 500 | 500 | 500 |


#### 0x8B6E-0x8B74  TBL_ISC_DASHPOT_DEADBAND_VS_RPM_8B6E

- **Type:** 1D u8, 7 pts (LIB_INTERP1D_U8)
- **Axes / input:** (DE clamp 0x800) - 0x200, index = >>8: 250 rpm per point, 500..2000 rpm
- **Output / units:** ISC_DASHPOT_TPS_DEADBAND_2C93, TPS 8-bit counts
- **Meaning:** TPS opening above learned closed position ignored by the dashpot
- **Confidence:** confirmed

| rpm | 500 | 750 | 1000 | 1250 | 1500 | 1750 | 2000 |
|---|---|---|---|---|---|---|---|
| value | 1 | 1 | 1 | 1 | 1 | 1 | 1 |


#### 0x8B75-0x8B82  TBL_ISC_DASHPOT_GAIN_VS_RPM_8B75

- **Type:** 1D u8, 14 pts (GET_DE_NORMALIZED + LIB_INTERP1D_U8)
- **Axes / input:** engine speed, 500 rpm/pt
- **Output / units:** ISC_DASHPOT_GAIN_RPM_2C94 (used when $58.7 or 19B active)
- **Meaning:** Dashpot gain vs engine speed
- **Confidence:** confirmed

| rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 20 | 100 | 120 | 128 | 143 | 158 | 174 | 194 | 204 | 225 | 255 | 255 | 255 | 255 |


#### 0x8B83-0x8B90  TBL_ISC_RPM_ADDER_MAX_8B83

- **Type:** 1D u8, 14 pts (GET_DE_NORMALIZED + LIB_INTERP1D_U8)
- **Axes / input:** engine speed, 500 rpm/pt
- **Output / units:** upper limit of ISC_RPM_ADDER_2C5D (x16 flow units)
- **Meaning:** Limit of the off-idle ISC rpm adder (ramps with 8A76/8A77)
- **Confidence:** confirmed

| rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 | 6000 | 6500 | 7000 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 0 | 0 | 0 | 0 | 30 | 61 | 70 | 78 | 87 | 96 | 96 | 96 | 96 | 96 |


#### 0x8B91-0x8B98  TBL_ISC_OVERSPEED_STEP_8B91

- **Type:** 1D u8, 8 entries direct index
- **Axes / input:** (DE - target) clamp 0x200, -0x40, x4 -> index: 64 DE (62.5 rpm) per entry, entry 0 = 62.5 rpm over target
- **Output / units:** step (x (2C5C+0x80)/256) added to ISC_OVERSPEED_REDUCTION_2C97
- **Meaning:** Overspeed (rpm above target) reduction step
- **Confidence:** confirmed

| rpm over target | 62 | 125 | 188 | 250 | 312 | 375 | 438 | 500 |
|---|---|---|---|---|---|---|---|---|
| value | 5 | 5 | 15 | 26 | 36 | 51 | 56 | 67 |


#### 0x8B99-0x8BA7  Canister purge scalars (CALC_PURGE_DUTY_EC17, INIT_10_PURGE_INIT, RTI_PURGE_SOFT_PWM_ED8A)

| addr | name | type | raw | physical | meaning | conf. |
|---|---|---|---|---|---|---|
| 0x8B99 | CAL_PURGE_START_DELAY_8B99 | u8 | 0x01 (1) |  | Purge start delay 2CD5 (x65 ms) when A/C not allowed | strong |
| 0x8B9A | CAL_PURGE_START_DELAY_AC_8B9A | u8 | 0x01 (1) |  | Purge start delay 2CD5 when $7A.7 | strong |
| 0x8B9B | CAL_PURGE_RAMP_START_8B9B | u8 | 0x00 (0) |  | Start value of purge ramp factor 2CD3 | strong |
| 0x8B9C | CAL_PURGE_RAMP_STEP_8B9C | u8 | 0x1B (27) |  | Ramp 2CD3 increment per 65 ms | strong |
| 0x8B9D-0x8B9E | CAL_PURGE_O2CORR_MAX_8B9D | u16 | 0x07F8 (2040) | 1.992 | Upper O2-feedback correction limit (0x154/0x158, 0x400 = 1.0) for purge window $79.1 | strong |
| 0x8B9F-0x8BA0 | CAL_PURGE_O2CORR_MIN_8B9F | u16 | 0x0000 (0) | 0.000 | Lower O2-correction limit | strong |
| 0x8BA1-0x8BA2 | CAL_PURGE_O2CORR_HYST_8BA1 | u16 | 0x0200 (512) | 0.500 | Hysteresis of the O2 window | strong |
| 0x8BA3 | CAL_PURGE_REDUCTION_MAX_8BA3 | u8 | 0xFF (255) |  | Maximum purge reduction 2CD4 (/256) | strong |
| 0x8BA4 | CAL_PURGE_REDUCTION_STEP_8BA4 | u8 | 0x02 (2) |  | Purge reduction step per 16 ms | strong |
| 0x8BA5 | CAL_PURGE_RAMP_HOLD_8BA5 | u8 | 0x00 (0) |  | Ramp hold count 2CD6 after enable | working |
| 0x8BA6 | CAL_PURGE_HOLDOFF_8BA6 | u8 | 0x00 (0) |  | Hold-off 2CD7 reload while $74.4 clear (x262 ms) | working |
| 0x8BA7 | CAL_PURGE_FIXED_STEPS_8BA7 | u8 | 0x03 (3) |  | Fixed purge on-steps (of 25) while O2 response timers 0124/0125 run | working |


#### 0x8BA8-0x8BAB  TBL_PURGE_BARO_FACTOR_8BA8

- **Type:** 1D u8, 4 pts (LIB_INTERP1D_U8)
- **Axes / input:** (BARO_PRESSURE_B7 clamp 0x6D..0xCD - 0x6D)*8: 0x20 per point
- **Output / units:** PURGE_BARO_FACTOR_2CD2; duty = map*(2CD2+0x80)/256 (0x80 = x1.0)
- **Meaning:** Altitude factor for purge duty (flat = disabled here)
- **Confidence:** strong

| baro B7 | 0x6D | 0x8D | 0xAD | 0xCD |
|---|---|---|---|---|
| value | 128 | 128 | 128 | 128 |


#### 0x8BAC-0x8C05  MAP_PURGE_DUTY_A_8BAE

- **Type:** 2D map u8 11x8 (LIB_INTERP2D_U8, 2-byte header at X-2)
- **Axes / input:** rows: ENGINE_LOAD_BD - 0x200, 0x100 per row (BD 0x200..0xC00); cols: GET_DE_NORMALIZED, 500 rpm per column, 500..4000 rpm (clamped above)
- **Output / units:** PURGE_DUTY_RAW_2CCE base, 0..0xFF = 0..100 % of the 25-step (~102 ms) soft PWM on $1033.2
- **Meaning:** Canister purge base duty, $53.3 set (ed0e)
- **Confidence:** strong

Header at 0x8BAC = 0A 07 (max row index 10, max column index 7) -> 11 rows x 8 columns = 88 bytes.

Rows = ENGINE_LOAD_BD - 0x200, 0x100 per row (BD 0x200..0xC00); columns = GET_DE_NORMALIZED, 500 rpm per column, 500..4000 rpm (clamped above).

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 |
|---|---|---|---|---|---|---|---|---|
| BD 0x0200 | 0 | 22 | 50 | 65 | 81 | 96 | 111 | 127 |
| BD 0x0300 | 0 | 31 | 73 | 96 | 119 | 142 | 165 | 189 |
| BD 0x0400 | 0 | 41 | 99 | 131 | 162 | 194 | 226 | 255 |
| BD 0x0500 | 0 | 53 | 129 | 171 | 213 | 255 | 255 | 255 |
| BD 0x0600 | 0 | 67 | 167 | 221 | 255 | 255 | 255 | 255 |
| BD 0x0700 | 0 | 84 | 213 | 255 | 255 | 255 | 255 | 255 |
| BD 0x0800 | 0 | 107 | 255 | 255 | 255 | 255 | 255 | 255 |
| BD 0x0900 | 0 | 144 | 255 | 255 | 255 | 255 | 255 | 255 |
| BD 0x0A00 | 0 | 211 | 255 | 255 | 255 | 255 | 255 | 255 |
| BD 0x0B00 | 0 | 232 | 255 | 255 | 255 | 255 | 255 | 255 |
| BD 0x0C00 | 0 | 255 | 255 | 255 | 255 | 255 | 255 | 255 |


#### 0x8C06-0x8C5F  MAP_PURGE_DUTY_B_8C08

- **Type:** 2D map u8 11x8 (LIB_INTERP2D_U8, 2-byte header at X-2)
- **Axes / input:** rows: ENGINE_LOAD_BD - 0x200, 0x100 per row; cols: GET_DE_NORMALIZED, 500..4000 rpm
- **Output / units:** PURGE_DUTY_RAW_2CCE base (0..0xFF)
- **Meaning:** Canister purge base duty, $53.3 clear (ed15)
- **Confidence:** strong

Header at 0x8C06 = 0A 07 (max row index 10, max column index 7) -> 11 rows x 8 columns = 88 bytes.

Rows = ENGINE_LOAD_BD - 0x200, 0x100 per row; columns = GET_DE_NORMALIZED, 500..4000 rpm.

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 |
|---|---|---|---|---|---|---|---|---|
| BD 0x0200 | 0 | 22 | 43 | 57 | 70 | 83 | 97 | 110 |
| BD 0x0300 | 0 | 31 | 63 | 83 | 103 | 123 | 143 | 163 |
| BD 0x0400 | 0 | 41 | 86 | 113 | 141 | 168 | 195 | 222 |
| BD 0x0500 | 0 | 53 | 112 | 148 | 184 | 221 | 255 | 255 |
| BD 0x0600 | 0 | 67 | 144 | 191 | 238 | 255 | 255 | 255 |
| BD 0x0700 | 0 | 84 | 184 | 245 | 255 | 255 | 255 | 255 |
| BD 0x0800 | 0 | 107 | 234 | 255 | 255 | 255 | 255 | 255 |
| BD 0x0900 | 0 | 144 | 255 | 255 | 255 | 255 | 255 | 255 |
| BD 0x0A00 | 0 | 211 | 255 | 255 | 255 | 255 | 255 | 255 |
| BD 0x0B00 | 0 | 232 | 255 | 255 | 255 | 255 | 255 | 255 |
| BD 0x0C00 | 0 | 255 | 255 | 255 | 255 | 255 | 255 | 255 |


#### 0x8C60-0x8C6B  EGR scalars (CALC_EGR_TARGET_EE0A, DIAG_EGR_STUCK_EF1D, CALC_EGR_COOLANT_FACTOR_EF8C)

| addr | name | type | raw | physical | meaning | conf. |
|---|---|---|---|---|---|---|
| 0x8C60 | CAL_EGR_STUCK_TIME_8C60 | u8 | 0x25 (37) | 1.21 s | EGR stuck-detection timer reload (x32.8 ms) | strong |
| 0x8C61 | CAL_EGR_STUCK_ERR_8C61 | u8 | 0x33 (51) |  | Position error 2CCA (EGR position ADC counts) that starts stuck detection | strong |
| 0x8C62 | CAL_EGR_MOVE_THRESH_8C62 | u8 | 0x1A (26) |  | Position movement that clears the stuck flag $78.7 | strong |
| 0x8C63 | CAL_EGR_ECT_START_8C63 | u8 | 0x98 (152) |  | COOLANT_TEMP_B1 below which EGR coolant factor 2CC7 = 0 | strong |
| 0x8C64 | CAL_EGR_ECT_FULL_8C64 | u8 | 0xA0 (160) |  | COOLANT_TEMP_B1 at/above which 2CC7 = 8C65 (linear between) | strong |
| 0x8C65 | CAL_EGR_ECT_FACTOR_MAX_8C65 | u8 | 0x80 (128) |  | Full EGR coolant factor (0x80 = 1.0) | strong |
| 0x8C66 | CAL_EGR_TIPIN_DTPS_8C66 | u8 | 0x10 (16) |  | TPS delta (D4/D5 - 0x80, two samples) for tip-in | strong |
| 0x8C67 | CAL_EGR_TIPOUT_DTPS_8C67 | u8 | 0x10 (16) |  | Negative TPS delta for tip-out | strong |
| 0x8C68 | CAL_EGR_TIPIN_FACTOR_8C68 | u8 | 0x40 (64) |  | EGR transient factor 2CC6 during tip-in hold (0x80 = 1.0) | strong |
| 0x8C69 | CAL_EGR_TIPOUT_FACTOR_8C69 | u8 | 0x00 (0) |  | EGR transient factor during tip-out hold (0 = EGR cut) | strong |
| 0x8C6A | CAL_EGR_TIPIN_HOLD_8C6A | u8 | 0x1B (27) |  | Tip-in hold count (2CBF = 0x80 + this, x4.1 ms) | strong |
| 0x8C6B | CAL_EGR_TIPOUT_HOLD_8C6B | u8 | 0x3E (62) |  | Tip-out hold count (2CBF = 0x80 - this, x4.1 ms) | strong |


#### 0x8C6C-0x8CF1  MAP_EGR_TARGET_A_8C6E

- **Type:** 2D map u8 12x11 (LIB_INTERP2D_U8, 2-byte header at X-2)
- **Axes / input:** rows: ENGINE_LOAD_BD - 0x300, 0x100 per row (BD 0x300..0xE00); cols: GET_DE_NORMALIZED, 500..5500 rpm
- **Output / units:** EGR_MAP_2CC8: EGR valve lift above learned zero, in EGR position-sensor 8-bit ADC counts (target 2CC9 = 2CC3 + map x coolant factor x transient factor)
- **Meaning:** EGR target valve position, $53.3 set (eee7)
- **Confidence:** strong

Header at 0x8C6C = 0B 0A (max row index 11, max column index 10) -> 12 rows x 11 columns = 132 bytes.

Rows = ENGINE_LOAD_BD - 0x300, 0x100 per row (BD 0x300..0xE00); columns = GET_DE_NORMALIZED, 500..5500 rpm.

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0x0300 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| BD 0x0400 | 0 | 0 | 14 | 27 | 43 | 30 | 35 | 42 | 0 | 0 | 0 |
| BD 0x0500 | 0 | 0 | 32 | 68 | 97 | 66 | 45 | 53 | 56 | 60 | 0 |
| BD 0x0600 | 0 | 0 | 45 | 90 | 126 | 160 | 105 | 120 | 125 | 131 | 0 |
| BD 0x0700 | 0 | 0 | 62 | 114 | 158 | 179 | 116 | 128 | 136 | 144 | 0 |
| BD 0x0800 | 0 | 0 | 86 | 143 | 184 | 192 | 125 | 138 | 147 | 162 | 0 |
| BD 0x0900 | 0 | 0 | 107 | 177 | 192 | 192 | 136 | 153 | 163 | 192 | 0 |
| BD 0x0A00 | 0 | 0 | 97 | 116 | 131 | 144 | 155 | 180 | 192 | 192 | 0 |
| BD 0x0B00 | 0 | 0 | 120 | 141 | 160 | 169 | 192 | 192 | 192 | 192 | 0 |
| BD 0x0C00 | 0 | 0 | 91 | 96 | 96 | 96 | 96 | 192 | 192 | 192 | 0 |
| BD 0x0D00 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| BD 0x0E00 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |


#### 0x8CF2-0x8D77  MAP_EGR_TARGET_B_8CF4

- **Type:** 2D map u8 12x11 (LIB_INTERP2D_U8, 2-byte header at X-2)
- **Axes / input:** rows: ENGINE_LOAD_BD - 0x300, 0x100 per row; cols: GET_DE_NORMALIZED, 500..5500 rpm
- **Output / units:** EGR_MAP_2CC8 (EGR position ADC counts above zero)
- **Meaning:** EGR target valve position, $53.3 clear (eee0)
- **Confidence:** strong

Header at 0x8CF2 = 0B 0A (max row index 11, max column index 10) -> 12 rows x 11 columns = 132 bytes.

Rows = ENGINE_LOAD_BD - 0x300, 0x100 per row; columns = GET_DE_NORMALIZED, 500..5500 rpm.

| load row \ rpm | 500 | 1000 | 1500 | 2000 | 2500 | 3000 | 3500 | 4000 | 4500 | 5000 | 5500 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| BD 0x0300 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| BD 0x0400 | 0 | 0 | 59 | 94 | 110 | 51 | 70 | 84 | 0 | 0 | 0 |
| BD 0x0500 | 0 | 0 | 79 | 121 | 124 | 138 | 147 | 167 | 112 | 120 | 0 |
| BD 0x0600 | 0 | 0 | 106 | 135 | 136 | 154 | 176 | 192 | 192 | 192 | 0 |
| BD 0x0700 | 0 | 0 | 129 | 149 | 160 | 192 | 192 | 192 | 192 | 192 | 0 |
| BD 0x0800 | 0 | 0 | 145 | 176 | 192 | 192 | 192 | 192 | 192 | 192 | 0 |
| BD 0x0900 | 0 | 0 | 165 | 192 | 192 | 192 | 192 | 192 | 192 | 192 | 0 |
| BD 0x0A00 | 0 | 0 | 192 | 192 | 192 | 192 | 192 | 192 | 192 | 192 | 0 |
| BD 0x0B00 | 0 | 0 | 192 | 192 | 192 | 192 | 192 | 192 | 192 | 192 | 0 |
| BD 0x0C00 | 0 | 0 | 192 | 192 | 192 | 192 | 192 | 192 | 192 | 192 | 0 |
| BD 0x0D00 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| BD 0x0E00 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |


#### 0x8D78-0x8D8A  PRC / A/C relay / VRIS / fan scalars (UPDATE_PRC_SOLENOID_F344, UPDATE_AC_RELAY_F1E5, ARM_VRIS_TIMER_F1D3, UPDATE_FAN_RELAYS_F38C)

| addr | name | type | raw | physical | meaning | conf. |
|---|---|---|---|---|---|---|
| 0x8D78 | CAL_PRC_DURATION_8D78 | u8 | 0x39 (57) | ~114 s | PRC (fuel pressure regulator control) solenoid on-time after hot start (x~2 s) | strong |
| 0x8D79 | CAL_AC_ON_DELAY_A_8D79 | u8 | 0x09 (9) | 74 ms | A/C relay on-delay (x8.2 ms), $53.3 | strong |
| 0x8D7A | CAL_AC_ON_DELAY_B_8D7A | u8 | 0x08 (8) | 66 ms | A/C relay on-delay, $58.6 | strong |
| 0x8D7B | CAL_AC_ON_DELAY_C_8D7B | u8 | 0x08 (8) | 66 ms | A/C relay on-delay, other | strong |
| 0x8D7C | CAL_AC_OFF_DELAY_A_8D7C | u8 | 0x0E (14) | 115 ms | A/C relay off-delay (x8.2 ms), $53.3 | strong |
| 0x8D7D | CAL_AC_OFF_DELAY_B_8D7D | u8 | 0x09 (9) | 74 ms | A/C relay off-delay, $58.6 | strong |
| 0x8D7E | CAL_AC_OFF_DELAY_C_8D7E | u8 | 0x09 (9) | 74 ms | A/C relay off-delay, other | strong |
| 0x8D7F | CAL_AC_AFTERSTART_INHIBIT_8D7F | u8 | 0x0C (12) | 3.1 s | A/C inhibit after cranking (x262 ms) | strong |
| 0x8D80 | CAL_AC_LOAD_CUT_8D80 | u8 | 0x01 (1) |  | A/C cut retrigger (x65 ms) while $53.5 and electrical load and !$51.2 | working |
| 0x8D81 | CAL_AC_TIPIN_CUT_8D81 | u8 | 0x14 (20) | 5.2 s | A/C cut after throttle passes $4F.3 in gear (x262 ms) | strong |
| 0x8D82 | CAL_AC_LAUNCH_WINDOW_8D82 | u8 | 0x06 (6) | 197 ms | Window after leaving idle for launch cut (x32.8 ms) | strong |
| 0x8D83 | CAL_AC_LAUNCH_CUT_A_8D83 | u8 | 0x00 (0) |  | Launch A/C cut time, $53.3 (x262 ms) | strong |
| 0x8D84 | CAL_AC_LAUNCH_CUT_B_8D84 | u8 | 0x08 (8) | 2.1 s | Launch A/C cut time, $53.3 clear (x262 ms) | strong |
| 0x8D85 | CAL_AC_OVERHEAT_CUT_8D85 | u8 | 0xFF (255) | 67 s | A/C cut while fan-temperature flag $4B.2 (x262 ms) | strong |
| 0x8D86 | CAL_AC_OVERHEAT_REARM_8D86 | u8 | 0x14 (20) | 5.2 s | Re-arm delay after overheat cut (x262 ms) | strong |
| 0x8D87 | CAL_VRIS_OVERRIDE_TIME_8D87 | u8 | 0x01 (1) |  | VRIS_OVERRIDE_TIMER_2CD8 reload while $53.0 | working |
| 0x8D88 | CAL_FAN2_AC_OPTION_8D88 | u8 | 0x00 (0) |  | Nonzero = fan 2 follows A/C relay | working |
| 0x8D89 | CAL_FAN_ON_DELAY_8D89 | u8 | 0x0A (10) | 82 ms | Fan relay on-delay (x8.2 ms) | strong |
| 0x8D8A | CAL_FAN_OFF_DELAY_8D8A | u8 | 0x07 (7) | 57 ms | Fan relay off-delay (x8.2 ms) | strong |


#### 0x8D8B-0x8D8C  (unreferenced)

2 bytes `02 06`, never referenced by code (no absolute load, not inside any indexed table). Not 0x3F fill, so probably an unused calibration constant pair (spare/variant parameter) rather than padding.

#### 0x8D8D-0x8DA1  TBL_VRIS_STATE_8D8D

- **Type:** byte table 3 x 7, direct index
- **Axes / input:** rpm band from RPM_BAND_FLAGS_41 (thresholds as named in 10_merged), throttle bits $4F.6/$4F.7
- **Output / units:** VRIS_MAP_VALUE_2CD9, nibble state codes
- **Meaning:** Variable resonance induction system solenoid state vs rpm band and throttle
- **Confidence:** strong

Index = highest set bit of RPM_BAND_FLAGS_41 (0..6) + 7 if $4F.6 + 7 more if also $4F.7. Value: high nibble = state forced also during the 2CD8 override window, low nibble = state otherwise (ORed); state bits0/1 -> pattern table F1CF (0C/08/04/00) on PIA PB3:PB2 (active low): state 1 = PB2 low = VRIS1 solenoid on, 2 = PB3, 3 = both. All low nibbles are 0 here.

| throttle row \ rpm band ($41) | band0 (<500) | band1 (500-1875) | band2 (1875-2687) | band3 (2687-3250) | band4 (3250-4250) | band5 (4250-6250) | band6 (>=6250) |
|---|---|---|---|---|---|---|---|
| row0: !$4F.6 (+0), unreachable because CAL 8120 = 0 keeps $4F.6 set | 0x00 | 0x10 | 0x10 | 0x10 | 0x10 | 0x10 | 0x10 |
| row1: $4F.6 & !$4F.7 (+7) | 0x00 | 0x10 | 0x10 | 0x10 | 0x10 | 0x10 | 0x10 |
| row2: $4F.6 & $4F.7 (+14) | 0x00 | 0x00 | 0x00 | 0x00 | 0x10 | 0x30 | 0x00 |


#### 0x8DA2-0x8E0F  (padding)

110 bytes of 0x3F (the SWI opcode used as fill everywhere in this ROM). Never referenced: padding between the table block and the miscellaneous constants at 0x8E10.

#### 0x8E10-0x8E28  Miscellaneous scalars: TPS/coolant defaults, engine sync, dwell, spark reference, IAC limits

| addr | name | type | raw | physical | meaning | conf. |
|---|---|---|---|---|---|---|
| 0x8E10 | CAL_IDLE_TPS_DEFAULT_8E10 | u8 | 0xBE (190) |  | Default learned closed-throttle TPS (KAM 0003) | strong |
| 0x8E11 | CAL_COOLANT_FAILSAFE_8E11 | u8 | 0x90 (144) |  | Coolant substitute for 2CBB on sensor fault | strong |
| 0x8E12 | CAL_SYNC_TIMEOUT_EDGES_8E12 | u8 | 0x1A (26) |  | Crank edges allowed without valid cam edge (E2 init) | confirmed |
| 0x8E13 | CAL_CRANK_TIMEOUT_TICKS_8E13 | u8 | 0x0B (11) |  | Main-loop ticks without crank edge while cranking -> crank fault | confirmed |
| 0x8E14 | CAL_CAM_EDGES_NO_CRANK_8E14 | u8 | 0x06 (6) |  | Cam edges without crank edge -> crank fault | confirmed |
| 0x8E15 | CAL_START_BLANKING_8E15 | u8 | 0x18 (24) |  | Start blanking reload of E5 | confirmed |
| 0x8E16 | CAL_AUX_CHECK_WINDOW_8E16 | u8 | 0x12 (18) |  | Crank edges per aux (FFD2) pulse plausibility window | confirmed |
| 0x8E17 | CAL_AUX_MIN_PULSES_8E17 | u8 | 0x0F (15) |  | Minimum aux pulses per window | confirmed |
| 0x8E18 | CAL_CAM_EDGES_AFTER_START_8E18 | u8 | 0x03 (3) |  | Cam edges required after start before releasing PORT_1002.7 | confirmed |
| 0x8E19 | CAL_ENGINE_STOP_TIMEOUT_8E19 | u8 | 0x0C (12) | 1.57 s | Engine stopped after this many 131 ms ticks without crank event | confirmed |
| 0x8E1A | CAL_AFTER_START_TIME_8E1A | u8 | 0x0A (10) |  | Reload of AFTER_START_TIMER_019E | confirmed |
| 0x8E1B | CAL_FIXED_SPARK_COUNT_8E1B | u8 | 0x02 (2) |  | Fixed-reference sparks after start/resync | strong |
| 0x8E1C | CAL_DWELL_PERIOD_FACTOR_8E1C | u8 | 0xC0 (192) | 75 % of period | Running dwell limit = EF x this/256 | strong |
| 0x8E1D | CAL_DWELL_CRANK_FACTOR_8E1D | u8 | 0x80 (128) | 50 % of period | Cranking dwell = E9 x this/256 | strong |
| 0x8E1E | CAL_IGN_STALL_TIMEOUT_8E1E | u8 | 0x50 (80) |  | Ignition stall timeout reload (slow ticks) | strong |
| 0x8E1F | CAL_DWELL_LOWRPM_OFFSET_8E1F | u8 | 0x4B (75) |  | Low-rpm dwell offset (x8 ticks) | working |
| 0x8E20 | CAL_DWELL_MAX_CRANK_8E20 | u8 | 0x60 (96) | 0x1800 ticks = 12.3 ms | Max cranking dwell (<<6 ticks), init of 2C3F | strong |
| 0x8E21 | CAL_LATE_SPARK_MARGIN_8E21 | u8 | 0x08 (8) | 1.9 deg | If advance > 8E22-8E21 spark is scheduled from event A, else from event B | strong |
| 0x8E22 | CAL_SPARK_ADVANCE_FIXED_8E22 | u8 | 0x49 (73) | event B = ~10 deg BTDC (assumed) | Advance count equal to reference event B (fixed/cranking timing; zero point of the spark delay) | strong |
| 0x8E23 | CAL_KNOCK_RETARD_SENSOR_FAIL_8E23 | u8 | 0x05 (5) | 1.2 deg retard | Knock retard cap when knock control off with sensor fault $7C.4 | strong |
| 0x8E24 | CAL_SPARK_LATENCY_ALTREF_8E24 | u8 | 0x19 (25) |  | Spark latency replacing table 8560 in fallback reference mode $6E.0 (x4 ticks) | working |
| 0x8E25-0x8E26 | CAL_ISC_ONTIME_MAX_8E25 | u16 | 0x0801 (2049) | 100.0 % | Max IAC on-time (period 0x800) | strong |
| 0x8E27-0x8E28 | CAL_ISC_ONTIME_MIN_8E27 | u16 | 0x019A (410) | 20.0 % | Min IAC on-time | strong |


#### 0x8E29-0x8E30  CAL_EGR_VAC_SERVO_8E29 / CAL_EGR_VENT_SERVO_8E2D

- **Type:** 2 records of 4 bytes
- **Axes / input:** EGR position error 2CCA
- **Output / units:** EGR_DUTY_2CCB (0..25000)
- **Meaning:** EGR position servo gain/deadband parameters
- **Confidence:** strong

Record layout [0] full-on error (EGR position ADC counts), [1] deadband, [2..3] u16 minimum duty (x2, scale 25000 = 100 %). duty = 0 for err <= deadband, 25000 for err >= full-on, else 2*min + (25000-2*min)*(err-deadband)/(full-deadband). Selected by direction flag $78.0 (UPDATE_EGR_SERVO_PWM_EFB5).

| addr | name | used for | full-on error | deadband | min duty |
|---|---|---|---|---|---|
| 0x8E29-0x8E2C | CAL_EGR_VAC_SERVO_8E29 | open direction, vacuum solenoid (PWDTY2) | 0x78 (120) | 0x02 (2) | 0x07D0 (2000) -> 4000/25000 = 16 % |
| 0x8E2D-0x8E30 | CAL_EGR_VENT_SERVO_8E2D | close direction, vent solenoid (PWDTY1) | 0x14 (20) | 0x02 (2) | 0x07D0 (2000) -> 4000/25000 = 16 % |


#### 0x8E31-0x8E32  CAL_PURGE_DUTY_CLAMP_8E31

- **Type:** record 2 x u8 [max,min]
- **Output / units:** purge duty limits
- **Meaning:** Purge duty clamp
- **Confidence:** confirmed

Clamp record for LIB_CLAMP_A_X0MAX_X1MIN: [max 0xFF, min 0x00] applied to PURGE_DUTY_RAW_2CCE -> PURGE_DUTY_2CCF (no limit in this calibration).


#### 0x8E33-0x8E3A  TBL_IAT_DENSITY_8E33

- **Type:** 1D u8, 8 pts (STEP32)
- **Axes / input:** INTAKE_AIR_TEMP_B5 (0 cold..FF hot), 0x20/pt
- **Output / units:** IAT_DENSITY_FACTOR_CB (0x80 = 1.0), combined with baro factor into AIR_DENSITY_CORR_CD
- **Meaning:** Air density correction vs intake air temperature (fuel/load)
- **Confidence:** strong

| IAT B5 | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 189 | 169 | 148 | 128 | 113 | 97 | 82 | 70 |
| factor | 1.48 | 1.32 | 1.16 | 1.00 | 0.88 | 0.76 | 0.64 | 0.55 |


#### 0x8E3B-0x8E42  TBL_ISC_IAT_FACTOR_8E3B

- **Type:** 1D u8, 8 pts (STEP32)
- **Axes / input:** INTAKE_AIR_TEMP_B5
- **Output / units:** ISC_IAT_FACTOR_2C5C, used as (2C5C+0x80)/256 on the ISC request
- **Meaning:** ISC flow correction vs intake air temperature (more air when hot)
- **Confidence:** strong

| IAT B5 | 0x00 | 0x20 | 0x40 | 0x60 | 0x80 | 0xA0 | 0xC0 | 0xE0 |
|---|---|---|---|---|---|---|---|---|
| value | 41 | 56 | 70 | 84 | 99 | 114 | 128 | 143 |
| factor | 0.66 | 0.72 | 0.77 | 0.83 | 0.89 | 0.95 | 1.00 | 1.06 |


#### 0x8E43-0x8E4A  TBL_BARO_FACTOR_8E43

- **Type:** 1D u8, 8 pts (LIB_INTERP1D_U8)
- **Axes / input:** (BARO_PRESSURE_B7 clamp 0x6D..0xDD - 0x6D)*16: 0x10 per point
- **Output / units:** BARO_CORR_FACTOR_CC (0x80 at B7 = 0xCD = sea-level default)
- **Meaning:** Barometric density correction (load/fuel)
- **Confidence:** strong

| baro B7 | 0x6D | 0x7D | 0x8D | 0x9D | 0xAD | 0xBD | 0xCD | 0xDD |
|---|---|---|---|---|---|---|---|---|
| value | 0 | 15 | 40 | 61 | 87 | 107 | 128 | 148 |


#### 0x8E4B-0x8E52  TBL_ISC_BARO_FACTOR_8E4B

- **Type:** 1D u8, 8 pts (LIB_INTERP1D_U8)
- **Axes / input:** (BARO_PRESSURE_B7 clamp 0x6D..0xDD - 0x6D)*16
- **Output / units:** multiplier for ISC base flows 2C73/2C75/2C77: flow x v/128 (0x80 = 1.0)
- **Meaning:** ISC base-flow altitude compensation (more IAC flow at low pressure)
- **Confidence:** strong

| baro B7 | 0x6D | 0x7D | 0x8D | 0x9D | 0xAD | 0xBD | 0xCD | 0xDD |
|---|---|---|---|---|---|---|---|---|
| value | 161 | 152 | 143 | 138 | 132 | 130 | 128 | 124 |
| factor | 1.26 | 1.19 | 1.12 | 1.08 | 1.03 | 1.02 | 1.00 | 0.97 |


#### 0x8E53-0x8E5D  TBL_DWELL_VS_BATTERY_8E53

- **Type:** 1D u8, 11 pts (LIB_INTERP1D_U8)
- **Axes / input:** (BATTERY_VOLTAGE_B8 clamp 0x53..0xF3 - 0x53)*16: 0x10 per point
- **Output / units:** DWELL_BASE_BATTERY_2C42 = value x 32 TCNT ticks (x 2 us = value x 64 us)
- **Meaning:** Ignition dwell time vs battery voltage
- **Confidence:** strong

| battery B8 | 0x53 | 0x63 | 0x73 | 0x83 | 0x93 | 0xA3 | 0xB3 | 0xC3 | 0xD3 | 0xE3 | 0xF3 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| value | 192 | 192 | 192 | 181 | 157 | 132 | 112 | 102 | 90 | 80 | 78 |
| ms | 12.29 | 12.29 | 12.29 | 11.58 | 10.05 | 8.45 | 7.17 | 6.53 | 5.76 | 5.12 | 4.99 |



