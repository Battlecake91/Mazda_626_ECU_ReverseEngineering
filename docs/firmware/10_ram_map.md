# 10 - RAM and I/O Register Map

> Generated from the annotated Ghidra project (`ghidra/symbols/all_symbols.tsv`) by `ghidra/scripts/gen_docs.py`.
> In chapter texts `57.7` = byte 0x57 bit 7; some generated comments write bits as hex masks (`57.80` = mask 0x80).

## Keep-alive RAM (not cleared at reset)

| Addr | Name | Meaning | Conf. |
|---|---|---|---|
| `0000` | `KAM_MAGIC_5AA5_0000` | Keep-alive RAM valid marker: 0x5AA5 written at 971E, checked at 96A6 (CHECK_KEEP_ALIVE_RAM); separate value 0xAA55 is checked at 8EB1 as self-test reset marker | confirmed |
| `0003` | `KAM_TPS_CLOSED_LEARNED_0003` | Learned closed-throttle TPS (10-bit counts <=255), complement at 0x0002; default CAL 8E10 = 0xBE / Warm-start-preserved learned throttle-closed ADC value (10-bit counts, < 0x100); 57.10 closed when TPS_RAW10_CE <= 0003+CAL8036-CAL8037 | strong |
| `0005` | `KAM_IDLE_TPS_STEP_0005` |  |  |
| `0006` | `KAM_O2_LEARN_CORR_BANK1_INV_06` | Complement copy of 0x07 (battery-backed RAM 0x00-0x1F is not cleared at boot) | strong |
| `0007` | `KAM_O2_LEARN_CORR_BANK1_07` | Learned bank-1 correction (0x80 neutral, 821E..821D), stored with complement in 0x06, default 0x80 at 96F4 | strong |
| `0008` | `KAM_O2_LEARN_AIRFLOW_BANK1_INV_08` | Complement copy of 0x09 | strong |
| `0009` | `KAM_O2_LEARN_AIRFLOW_BANK1_09` | Airflow (BB>>4) at which bank-1 correction was learned, used to scale 0x15C | strong |
| `000A` | `KAM_O2_LEARN_CORR_BANK2_INV_0A` | Complement copy of 0x0B | strong |
| `000B` | `KAM_O2_LEARN_CORR_BANK2_0B` | Learned bank-2 correction (0x80 neutral) | strong |
| `000C` | `KAM_O2_LEARN_AIRFLOW_BANK2_INV_0C` | Complement copy of 0x0D | strong |
| `000D` | `KAM_O2_LEARN_AIRFLOW_BANK2_0D` | Airflow reference for bank-2 learned value | strong |
| `000E` | `PERSIST_FLAGS_0F_COMPL_0E` | Complement copy of persistent flag byte $0F (pair checked by warm-start test 96a4) | confirmed |
| `000F` | `PERSIST_FLAGS_0F` | Battery-backed flag byte (init 0x00); bit0 set after first completed ISC learning cycle (e9c8) | confirmed |
| `0011` | `KAM_IDLE_TPS_LEARNED_FLAG_0011` | 1 = idle TPS learned, 0 = default; complement at 0x0010 | working |
| `0012` | `KAM_O2_LEARN_VALID_INV_12` | Complement copy of 0x13 | strong |
| `0013` | `KAM_O2_LEARN_VALID_13` | Learn-valid flags: bit7 bank1 (0x07/0x09 valid), bit6 bank2 (0x0B/0x0D valid); reset to 0x00 (with 0x12=FF) at 96EE | strong |
| `0014` | `DTC_MEM_7C_INV_14` | Complement of DTC_MEM_7C_15 (retained RAM integrity check) | strong |
| `0015` | `DTC_MEM_7C_15` | Stored DTCs from $7C (codes 01,02,03,04,05,08), battery-backed | strong |
| `0016` | `DTC_MEM_7E_INV_16` | Complement of DTC_MEM_7E_17 | strong |
| `0017` | `DTC_MEM_7E_17` | Stored DTCs from $7E (codes 09,10,12,14,16,69) | strong |
| `0018` | `DTC_MEM_82_INV_18` | Complement of DTC_MEM_82_19 | strong |
| `0019` | `DTC_MEM_82_19` | Stored DTCs from $82 (codes 15,17,23,24 O2 sensors/feedback) | strong |
| `001A` | `ISC_LEARNED_FLOW_COMPL_1A` | 16-bit complement of ISC learned value $1C (warm-start integrity check 96bb) | confirmed |
| `001C` | `KAM_ISC_LEARNED_FLOW_1C` | 16-bit keep-alive value (default 0x0200, complement at 0x001A, valid range CAL 8A5C..8A5A); consumer outside g1 / 16-bit battery-backed ISC adaptive offset (default 0x200, valid 0x1D2..0x28B), added as 2*1C-0x400 to the ISC flow request; updated by e6cb | confirmed |

## Internal RAM

| Addr | Name | Meaning | Conf. |
|---|---|---|---|
| `0024` | `TMP_Y_SAVE_24` |  |  |
| `0026` | `PTR_WORK_26` |  |  |
| `0028` | `WORK_INDEX_28` |  |  |
| `002A` | `INJ_TIMER_DELTA_TMP_2A` |  |  |
| `002C` | `PORTA_SNAPSHOT_2C` |  |  |
| `0030` | `LIB_SCRATCH_30` | Math library scratch $30-$35 | confirmed |
| `0036` | `ISR_ACTIVE_FLAGS_36` | In-ISR markers: bit1 TOC1, bit5 TOC5, bit6 custom FFD4 | confirmed |
| `0037` | `ISR_ACTIVE_FLAGS_37` | In-ISR markers: bit0 RTI, bit1 TIC1, bit2 TIC2, bit3 TIC3, bit6 custom FFD2 | confirmed |
| `0038` | `SYS_FLAGS_38` | RPM band bits from ENGINE_PERIOD_CURRENT_E9: bit0 >=2000, bit1 >=2500, bit2 >=3000, bit3 >=3500, bit4 >=4000, bit5 >=4500, bit6 >=5000, bit7 >=5500 rpm | confirmed |
| `0039` | `TASK_FLAGS_39` | Engine-event task flags from TIC1 path: bit7 every 720 deg, bit6 every 360 deg, bit5 and bit3 every 120 deg, bit2/bit1 per TIC1 edge type (A19D) | confirmed |
| `003A` | `TOF_EVENT_FLAG_3A` | bit7 set by TOF ISR, only cleared by main loop | confirmed |
| `003B` | `RTI_TASK_FLAGS_3B` | bit0 every 8.2 ms, bit k (k>=1) every 2^(k+1) x 4.096 ms (bit7 = 1.05 s); consumed by DISPATCH_RTI_TIMED_TASKS | confirmed |
| `003C` | `RTI_TASK_FLAGS_3C` | bit0 every 8.2 ms (odd RTI ticks), bit1 every 488 ticks = 2.0 s | confirmed |
| `003D` | `ENGINE_STALL_IDLE_FLAGS_3D` | bit0 idle switch debounced, bit1 idle-learn conditions met, bit2 TPS average valid, bit3 prev bit2, bit4 learned value deviates, bit5 prev bit0, bit6 no crank event / engine stopped, bit7 prev DIGITAL_INPUTS_55.0 / bit6 = engine stopped (set by stall timeout 98e7/9776, cleared on engine event a094) | strong |
| `003F` | `REV_LIMIT_FLAGS_3F` | .01 rpm >= REV_LIMIT_RPM_FF (over-rev fuel cut) .02 rpm >= 4500 (speed limiter qualifier) | strong |
| `0040` | `RPM_FLAGS_40` | rpm >= thr bits: .01 1500 .02 1000 .04 5250 .08 2750 .10 3750 .20 4750 .40 5750 (hyst 94 rpm) | confirmed |
| `0041` | `RPM_BAND_FLAGS_41` | rpm >= thr bits: .01 500 .02 1875 .04 2687 .08 3250 .10 4250 .20 6250 | confirmed |
| `0042` | `RPM_IDLE_FLAGS_42` | .01 rpm >= IDLE_RPM_THRESHOLD_2CB2 (hyst 94) .02 idle target reached since start (released after stop delay) .04 rpm >= 1000 | strong |
| `0043` | `RPM_FLAGS_43` | Hysteresis rpm flags from a45e; bit3 = rpm>=~2000 (CAL 8071), bit4 = rpm>=~500 (CAL 8073) / .01 rpm >= IDLE_RPM_THRESHOLD_2CB2 (hyst 312) .08 >= 2000 (period averaging) .10 >= 500 rpm engine running (hyst 188) .20 >= 5250 | confirmed |
| `0044` | `RPM_FLAGS_44` | rpm >= thr bits: .01 4000 .02 5750 .08 875 .10 2500 .20 1312 .40 1000 .80 3500 | confirmed |
| `0045` | `RPM_FLAGS_45` | rpm >= thr bits: .01 1687 .02 1687 .04 4000 .08 1000 .10 7000 .20 1844 .40 2344 .80 2844 | confirmed |
| `0046` | `RPM_FLAGS_46` | rpm >= thr bits: .01 3344 .02 3844 .04 4344 .08 1000 .10 1000 .20 4844 .40 750 .80 5500 | confirmed |
| `0047` | `RPM_FLAGS_47` | .10 rpm >= 4000 (hyst 94) .40 rpm >= 1500 (hyst 687); other bits written elsewhere | confirmed |
| `0048` | `COOLANT_FLAGS_48` | B1 >= thr bits (hyst 8): .01 A0 .02 C0 .04 28 .08 A0 .10 A0 .20 40 (hyst 0x10) .40 A0 .80 60 | confirmed |
| `0049` | `STATE_FLAGS_49` | Coolant band bits from TBL 80D7: .01 FE .02 FE .04 E0 .08 C0 .10 A0 .20 A0 .40 B0 .80 C0 (B1 >= thr, hyst 8) | confirmed |
| `004A` | `COOLANT_THRESH_FLAGS_4A` | Coolant band bits from TBL 80E7: .01 40 .02 80 .04 C0 .08 40 .10 B0 .20 A0 .40 B0 .80 B0 (hyst 8) / Coolant B1 hysteresis bits (table 80E7): b0 >=0x40, b1 >=0x80, b6/b7 >=0xB0 (warm) | confirmed |
| `004B` | `TEMP_A0_FLAGS_4B` | TEMP_SENSOR_A0 (B2>>2) low-voltage (hot) bits: .01 <=6B (rel >71) .02 <=79 (rel >7F) .04 <=63 (rel >6D) .08 <=67 (rel >6C) | confirmed |
| `004C` | `LOAD_FLAGS_4C` | load8 >= thr bits: .01 rpm table 8140 .02 0x1A .04 rpm table 814E .08 0x32 .10 rpm table 816A (0 below 3000 rpm) .20 0x36 .40 0x19 .80 0x6F | confirmed |
| `004D` | `LOAD_FLAGS_4D` | .01 load8 >= rpm table 8178 (hyst 0x0C) .02 load8 >= 0xFF (disabled) | confirmed |
| `004E` | `AIRFLOW_FLAGS_4E` | airflow8 >= thr bits: .02 A0 .08 3C .10 B4 .40 50 | confirmed |
| `004F` | `THROTTLE_FLAGS_4F` | Throttle opening bits: .01 >= rpm table 8186 (0x85, WOT) .02 >=85 .04 >=28 .08 >=99 .10 >=43 .20 >=06 (off idle) .40 >=0 .80 >=85 | strong |
| `0050` | `IAT_FLAGS_50` | INTAKE_AIR_TEMP_B5 >= thr bits (hyst 8): .01 A0 .02 C8 .04 C0 .08 40 | confirmed |
| `0051` | `BARO_FLAGS_51` | BARO_PRESSURE_B7 >= thr bits (hyst 3): .01 AC .02 BA .04 8D | strong |
| `0052` | `VEHICLE_SPEED_FLAGS_52` | VEHICLE_SPEED_COUNT_010A >= thr bits: .01 CB (speed limiter) .02 06 .04 06 .08 FF .10 06 .20 0B | strong |
| `0053` | `MODE_FLAGS_53` | IC3 input port 0x2800 with active-low bits inverted (mask by variant), bit2 forced; bit3 selects many alternate tables / Debounced IC3 switch inputs (2 equal samples); bit meaning per IC3 doc (D3=IC6:8 direct); .08 selects alternative tables (fuel cut, airflow filter, O2 delay, idle target) - likely P/N or A/T range switch; .02/.10/.40 load requests (57.04) / IC3 (2800) switch inputs, polarity-normalised by variant: .0 selects O2 bank for monitor/VRIS timer, .1/.4/.6 electrical-load type switches (-> $57.2), .3 selects EGR/purge maps and A/C delays, .2 ROM/RAM-test select in factory mode, .5 test-mode shift key; physical switches unidentified | strong |
| `0054` | `IC3_INPUT_LAST_SAMPLE_54` | Previous normalised IC3 sample for debounce | confirmed |
| `0055` | `SWITCH_INPUTS_55` | PIA port A bits0-3 + bit6 = PIA PB6 low + bit7 = MCU_PORT_1031 bit3 low (diagnostic TEST input candidate); bit0 starter signal candidate, bit1 idle switch candidate / Debounced inputs: .01-.08 PIA PA0..PA3 (.01 starter signal, .02 idle switch undebounced, .04/.08 2-bit code -> 58.08/58.10/58.20), .40 PIA PB6 (ext B8) inverted, .80 MCU 1031 bit3 inverted / Debounced inputs (acad): .0 PIA PA0 (tester/STA-type line, aborts actuator test, required for factory test), .1 PIA PA1 idle switch, .2/.3 PIA PA2/PA3, .6 A/C switch request (PIA PB6 low, ext. B8), .7 TEN grounded ($1031 bit3 low) | strong |
| `0056` | `SWITCH_INPUTS_LAST_SAMPLE_56` | Previous raw sample for SWITCH_INPUTS_55 debounce | confirmed |
| `0057` | `ENGINE_THROTTLE_STATE_FLAGS_57` | .01 ADC2-switch (variant A) .02 any of 7B.01/.04/.10 .04 load request (53.10/.02/.40 or .02) .08 PB6 input with off-delay .10 TPS closed vs learned .20 idle (closed throttle) .40 idle >= CAL805C ticks .80 idle >= CAL805B ticks (main idle flag, used very widely) / b7 throttle closed confirmed after 805B delay, b6 after 805C, b5 closed-throttle raw (idle switch or TPS), b4 TPS above learned closed + 8036 | strong |
| `0058` | `ENGINE_STATE_FLAGS_58` | .02 idle >= CAL805D ticks .04 ADC2-switch (variants 5E&0x0E) .08/.10/.20 decoded PA2/PA3 two-bit input .40 not starter/53.08/53.04, after-start timer 0, not stalled .80 53.08 set and 53.04 clear | strong |
| `0059` | `ADC_PHASE_FLAGS_59` | bit7 toggles each RTI: 1 = bulk conversion phase, 0 = mux advance phase | confirmed |
| `005A` | `ENGINE_SYNC_FLAGS_5A` | .01 sync search pending .02 expected cam edge missing .04 unexpected cam edge .08 phase synchronised .10 cam (PA1) low at this crank edge .20 cam low at previous crank edge .40 captured crank edge rising .80 captured crank edge falling | confirmed |
| `005B` | `ENGINE_EDGE_INIT_FLAGS_5B` | .80 first falling crank edge seen (sync processing enabled) .40 IC1 edge sense initialised .20 IC2 edge sense initialised .10 PORT_1002.7 asserted by sync error .08/.04 period updated/averaged (A014) | strong |
| `005C` | `VARIANT_SCALE_SEL_5C` | From CAL 8031: 1/2/4 selects airflow/charge scale factors (CD/81/CA, 95/77/6E) / From CAL 8031: 1,2 or 4; selects airflow scale (0x95/0x77/0x6E in 9ad7) and charge factor (9bf7) / One-hot from CAL 8031 (1->bit0, 2->bit1, else bit2); selects BD scale 0x7F/0x32/0x9A in be1f | confirmed |
| `005D` | `VARIANT_CONFIG_5D` | Copy of CAL 8030 (0x41): bit6 dual O2 sensors (ADC5 used), bit1 ADC2 used as switch input, bit0/bit1 coding options / Copy of CAL 8030 (0x41): .01 ADC2 switch input used .02 alternative input polarity/ADC2 strap .40 second O2 sensor on ADC_RESULT_BUF_5 | strong |
| `005E` | `VARIANT_CODE_STRAPS_5E` | Hardware coding from PIA PA5/PA6/PA7 (pull-up/down coding resistors) and ADC2 / Decoded PIA PA5/PA6/PA7 coding straps: .01 (PA5=0,PA6=1) .02 (PA5=1,PA6=0) .04 (PA5=1,PA6=1,PA7=0) .08 (PA5=PA6=PA7=1) .10 (PA5=0,PA7=1); .02/.08 force baro default; .02 enables speed limiter / Variant code from PIA PA5..PA7 coding straps (resistor-populated pins 7-9): .1 = no EGR/PRC variant, .4 = alternative fan logic, .2/.3 other variants (written AF06) | strong |
| `005F` | `O2_B_FLAGS_5F` | .01 delayed rich .02 2-sample >=0.55V .04 last >=0.55V .08 toggled .10 activated (has been rich) .20 not switching .40 >=0.45V .80 >=0.55V | strong |
| `0060` | `O2_B_DIAG_FLAGS_60` | .01 response test active .02 switch event latch .04 activation timeout armed .08 rich excursion seen .10 lean excursion seen | strong |
| `0061` | `O2_A_FLAGS_61` | Same layout as O2_B_FLAGS_5F for sensor A | strong |
| `0062` | `O2_A_DIAG_FLAGS_62` | Same layout as O2_B_DIAG_FLAGS_60 for sensor A | strong |
| `0063` | `INJ_CH_START_MODE_FLAGS_63` | Bits 1..6 = channel A..F currently scheduled in start (cranking) mode, bit7 = start-injection phase active (016B!=0 or START); compared with 0064 to avoid adding to a pulse of the other mode. Was INJ_OUTPUT_TARGET_FLAGS_63 | confirmed |
| `0064` | `INJ_CH_LAST_MODE_FLAGS_64` | Bits 1..6: copy of 0063 channel bit at the last SCHEDULE_INJ_CH_x call (0x7E after init/stall); if 63 xor 64 the new pulse replaces instead of extends. Was INJ_OUTPUT_SHADOW_FLAGS_64 | confirmed |
| `0065` | `INJ_CRANK_SPLIT_LOAD_REQ_65` | Bits 1..6: request for channel A..F to load the crank pulse 0126 into its split-pulse remaining word (consumed in RTI) | confirmed |
| `0066` | `INJ_CRANK_SPLIT_ACTIVE_66` | Bits 1..6: channel A..F uses RTI split cranking pulses; cleared when sequential injection takes over | confirmed |
| `0067` | `ENGINE_FUEL_STATE_67` | Was MEAS_ENABLE_FLAGS_67; one-hot engine state: bit0 = engine stopped (set by INIT_05/CHECK_ENGINE_STOPPED/b4c8), other bits (02..80) running states set by bc5x / One-hot fuel state written by UPDATE_FUEL_MODE_67: 0x01 start/crank (also set by stall detect 98e7), 0x02/0x08 fuel cut, 0x10 decel fuel cut, 0x20/0x40 open loop, 0x80 normal closed loop. Was MEAS_ENABLE_FLAGS_67 (misleading) / Existing name kept; actually one-hot fuel/engine mode from BC4A: 0x01 crank/stopped, 0x10 deceleration fuel cut (candidate), 0x80 normal (closed loop allowed); others unknown | strong |
| `0068` | `FUEL_CUT_COND_FLAGS_68` | bit1 = engine speed above fuel-cut threshold 019C/019D (hysteresis), bit2 = decel fuel-cut enable conditions met (bb7e) | strong |
| `0069` | `INJ_GROUP_MODE_FLAGS_69` | bit1 crank pulse method (1 direct 2*126+128, 0 RTI split), bit2/bit3 bank B/D/F cut (prev/now), bit4/bit5 bank A/C/E cut (prev/now), bit6 = copy of 58.6 | confirmed |
| `006A` | `OUTPUT_STATE_FLAGS_6A` | Previous-state copies for edge detection: bit0=58.7, bit2=58.6, bit5=57.7, bit6=55.0, bit7=55.0 (b824), bit1=PIA PB4, bit3=57.7, bit4 unused here | confirmed |
| `006B` | `OUTPUT_REQUEST_FLAGS_6B` | bit3 event-enrich request (58.6 rise), bit4 fuel-cut request (bd19), bit5 prev 58.5, bit6 prime-pulse request (58.5 rise), bit7 58.5-rise latch; bit0 set by TIC1 ISR at phase 0/6 / Existing name; bits used here: b0 once-per-rev O2 step tick (ISR phase 0/6), b1 enrich map 0x13C below 8209, b2 closed-loop global enable | confirmed |
| `006C` | `O2_FB_FLAGS_BANK1_6C` | Bank-1 feedback flags: b7 closed loop enabled, b6 reset to 0x400 request, b5 PRC-off richen step, b4 CL started with PRC on, b3 new learn value, b2 step tick, b1 O2-check ramp active | strong |
| `006D` | `O2_FB_FLAGS_BANK2_6D` | Bank-2 feedback flags, same layout as O2_FB_FLAGS_BANK1_6C | strong |
| `006E` | `SYNC_FALLBACK_STATE_6E` | Crank-signal source state: .01 mirror of $1002.7 (1 = NE1 selected) .02 NE2 check window started .04 NE2 pulse check failed (latched) .08 NE2 pulse check passed; .40/.80 used by UPDATE_INJ_PHASE_AND_DISPATCH. $1002 bit7 selects which crank signal feeds TIC1: set = NE1 (start, below 500 rpm, faults, TEN), cleared = NE2 once NE2 has been verified via the FFD2 pulse count (interpretation from PR #1, Pavel Hrolovich; consistent with DTC 02 = NE2 / 04 = NE1) | strong |
| `006F` | `SPARK_MODE_6F` | One-hot spark mode: 1 fixed/crank, 2 fixed 847D, 4 idle, 8 map | strong |
| `0070` | `SPARK_MODE_ISR_70` | Copy of 6F for ISR (D891 uses bits 0x05) | strong |
| `0071` | `IGN_KNOCK_FLAGS_71` | b0 copy of 49.7, b3 use knock fallback map 8718, b4 clear knock retard request, b6 surge retard active, b7 spark late (scheduled from event B) / Bits (knock part): bit3 = low-octane spark map selected (ce4e uses 2D map 8718 instead of 8644), bit4 = map-switch event (ce41 clears retard 2C05 once), bit0 = previous state of $49.7; bits 6/7 written by other ignition code | strong |
| `0072` | `IGN_PREV_INPUTS_72` | Previous states for edge detection: b0 53.5, b1 53.4, b2 53.1, b6 67.4 fuel cut, b7 58.4 | strong |
| `0073` | `KNOCK_HW_FLAGS_73` | bit2 = knock window armed via custom compare $1054 (set d908, cleared d99d/ccbc); bit1 = copy of $1031.1 latched in FFD4 ISR | confirmed |
| `0074` | `ISC_MODE_FLAGS_74` | Exclusive ISC mode bits 7=engine not running/crank, 6=fixed/adjust mode ($55.7), 5=idle feedback, 4=off-idle open loop (e485); bit3 = duty at min clamp or zero request, bit2 = duty at max clamp (anti-windup) | confirmed |
| `0075` | `ISC_LOAD_INPUTS_PREV_75` | Previous-state snapshot of ISC load inputs for edge detection: b7=$7A.7 b6=$53.5 b5=$57.1 b4=$53.4 b3=$53.1 b2=$53.6 b1=$53.7 b0=$58.6 | confirmed |
| `0076` | `ISC_STATUS_FLAGS_76` | bit0 = ISC learn-ready (e5d7), bit1 = rpm near/below target in idle (dcaa) | confirmed |
| `0077` | `ISC_STATUS_FLAGS_77` | bit7/bit1 = previous $58.7, bit6 = idle rpm stable (mean error < CAL 8A5F), bit5 = idle feedback active, bit4 = feedback permitted, bit3 = load-change event, bit2 = previous $57.2, bit0 = previous $57.5 | confirmed |
| `0078` | `EGR_FLAGS_78` | .0 servo direction open (vacuum), .2 force closed, .5 position out of range once, .6 position sensor fault, .7 valve stuck suspicion | strong |
| `0079` | `PURGE_FLAGS_79` | .0 purge enabled, .1 O2 correction outside window (increase reduction) | strong |
| `007A` | `STATE_FLAGS_7A` | .0 sensors OK & warm (PB5 logic), .1 injection inhibit/cut active, .3 prev $4F.4, .4 prev long-idle $57.7, .5 prev tip-in state, .6 prev A/C allowed, .7 A/C allowed (no cut active and A/C requested) | strong |
| `007B` | `FAN_FLAGS_7B` | .0 fan1 request, .1 fan1 request edge, .2 fan2 request, .3 fan2 edge, .4 fan3 request, .5 fan3 edge | confirmed |
| `007C` | `DTC_FLAGS_ENGINE_7C` | Current engine-signal DTC bits (verified via TBL_DTC_FLASH_BITS_F7A6/F7F3): .1=code01 IGF ignition confirmation (no writer in this firmware), .6=02 NE2 crank signal (missing while NE2 selected), .3=03 G cam signal, .2=04 NE1 crank signal (missing while NE1 selected), .4=05 knock, .7=08 airflow meter, .0=actuator-test baseline fault; MIL mask 0xDC | confirmed |
| `007D` | `DIAG_FAULT_PENDING_7D` | First-detection flags for 7C (bit7 AFM, bit4 mux X1) | confirmed |
| `007E` | `DTC_FLAGS_SENSOR_7E` | Current sensor DTC bits (verified via F7A6/F7F3): .0=09 coolant, .1=10 intake air temp, .2=12 throttle pos, .3=14 baro, .4=16 EGR, .5=69 fan thermo sensor; MIL mask 0x3F | confirmed |
| `007F` | `SENSOR_FAULT_PENDING_7F` | Current out-of-range flags, same bit layout as 7E | strong |
| `0080` | `DTC_ACTTEST_80` | Actuator circuit test DTC bits: .0=25 PRC, .1=26 purge, .2=28 EGR vacuum, .3=29 EGR vent, .4=34 IAC, .6=67 fan relay (do not light MIL) | confirmed |
| `0081` | `DTC_ACTTEST_81` | Actuator circuit test DTC bits: .1=41 VRIS1, .2=46 VRIS2 (do not light MIL) | confirmed |
| `0082` | `DTC_FLAGS_O2_82` | O2/feedback DTC bits (verified via F7A6/F7F3): .0=15, .1=17, .2=23, .3=24; MIL mask 0x0F | confirmed |
| `0083` | `DIAG_LAMP_FLAGS_83` | .5 prev engine running ($43.4), .6 prev TEN state ($55.7), .7 monitor lamp on (normal mode) | confirmed |
| `0085` | `TCNT_SLICE_LAST_85` | Last TCNT high nibble; main loop time slice runs when it changes (8.192 ms) | confirmed |
| `0086` | `SCHED_TICK_COUNTER_86` | Slot dispatcher counter, incremented every 8.192 ms | confirmed |
| `0087` | `RTI_TICK_COUNTER_87` | RTI tick counter (4.096 ms) | confirmed |
| `0088` | `RTI_2S_COUNTER_88` | Counts odd RTI ticks 0..243 for the 2 s flag 3C.1 | confirmed |
| `0089` | `LOOP_TIME_TCNT_LAST_89` | TCNT high byte at last slice for loop-time measurement | confirmed |
| `008A` | `LOOP_TIME_ACCU_8A` | Accumulated slice durations (TCNT high byte units = 512 us) | confirmed |
| `008C` | `LOOP_TIME_COUNT_8C` | Slice counter 0..7 for loop-time measurement | confirmed |
| `008D` | `LOOP_TIME_SUM8_8D` | Duration of last 8 slices (512 us units); no reader found (diagnostic) | confirmed |
| `008F` | `MAIN_LOOP_ALIVE_CNT_8F` | Was LOOP_TEMP_8F; cleared every main loop, incremented in ADC scan; >=12 stops external watchdog kicks | confirmed |
| `0090` | `ADC_MUX_SELECT_VALUE_90` | Current TC4051 select value (00..E0) | confirmed |
| `0092` | `ADC0_AFM_RAW_92` | ADC ch0 16-bit left-justified: airflow meter signal (-> CALC_AIRFLOW_FROM_AFM) | strong |
| `0094` | `ADC1_TPS_RAW_94` | ADC ch1: throttle position sensor (idle learn, delta for transients, default 0xBE ~0.93 V) | strong |
| `0096` | `ADC2_SWITCH_RAW_96` | ADC ch2: used only as digital input (bit7) for variant coding (aeb7) and switch at adde when VARIANT_CONFIG_5D bit0/1 set | working |
| `0098` | `ADC3_RAW_98` | ADC ch3: 8-bit high byte used by efb5/ede5 closed loop driving PWM ch1 (range 0A..F3, fault 78.5/78.6); sensor unidentified | working |
| `009A` | `ADC4_RAW_9A` | ADC ch4: stored but no reader found | unknown |
| `009C` | `ADC5_O2_SENSOR_2_RAW_9C` | ADC ch5: second O2 sensor (used if VARIANT_CONFIG_5D.6), x4 gain to 0112, thresholds 0.45/0.55 V | strong |
| `009E` | `ADC6_O2_SENSOR_1_RAW_9E` | ADC ch6: O2 sensor 1, x4 gain (0-1.25 V) to 0111, thresholds 0x5C (0.45 V) / 0x71 (0.55 V) -> 61.6/61.7 | strong |
| `00A2` | `ADC_MUX_INDEX_A2` | Mux position index 0..7 | confirmed |
| `00A3` | `ADC_MUX_X0_RAW_A3` | Mux X0 result; no direct reader found | unknown |
| `00A5` | `ADC_MUX_X1_RAW_A5` | Mux X1 result, only plausibility-checked 0x40..0xC0 (reference/bias voltage candidate) | working |
| `00A7` | `ADC_MUX_X2_BARO_RAW_A7` | Mux X2: barometric pressure sensor (valid 0x4D..0xE6) | strong |
| `00A9` | `ADC_MUX_X3_X7_BATT_RAW_A9` | Mux X3 and X7 (same buffer) plus extra sample when stopped: battery voltage | strong |
| `00AB` | `ADC_MUX_X4_COOLANT_RAW_AB` | Mux X4: engine coolant temperature NTC (valid 07..F8) | strong |
| `00AD` | `ADC_MUX_X5_FANTEMP_RAW_AD` | Mux X5: second temperature sensor used for fan control (valid 3B..F8 when engine warm) | working |
| `00AF` | `ADC_MUX_X6_IAT_RAW_AF` | Mux X6: intake air temperature NTC (valid 07..F8) | strong |
| `00B1` | `COOLANT_TEMP_B1` | Was ENGINE_LOAD_INDEX_B1; NTC-linearised coolant temperature (0 cold .. FF hot), default from raw 4C; 25 consumers incl. after-start map 833C (with B4), fan logic / RENAMED from ENGINE_LOAD_INDEX_B1: coolant temperature code from ADC mux ch 0x80 via NTC table 9E22 (same table as IAT B5), fail-safe 0x4C, sensor fault 7E.01; axis of 8-pt warm-up tables (STEP32) and of LIB_INTERP1D_U16_BY_LOAD_B1; higher value = hotter / Coolant temperature index (ADC AB via thermistor table 9E22, 0 cold..FF hot, fault default 0x4C); used for start count, cranking PW, warm-up/after-start tables. Was ENGINE_LOAD_INDEX_B1 (wrong: thermistor curve, cold=more fuel) / Rename suggestion for ENGINE_LOAD_INDEX_B1: ADC mux 0x80 through thermistor table 9E22 (fault default 0x4C, flag 7E.0), drives coolant threshold bits 48/49/4A and cold-start spark advance; higher = hotter / Coolant temperature (rename of ENGINE_LOAD_INDEX_B1: from ADC $AB via thermistor table 9E22, fault -> $7E.0 = code 09 ECT, default 0x4C; higher = hotter) | strong |
| `00B2` | `FAN_TEMP_SENSOR_RAW10_B2` | 10-bit mux X5 value (fault => 0x0040), thresholds 80F7..80FC -> 4B fan bits, also c270 / 10-bit ADC value of mux ch 0xA0 (range check 0x3B..0xF8, upper limit 0xFF when coolant <0xA0, fault 7E.20); low value = hot NTC; used for hot-restart logic (c270) and flags 4B; probably fuel temperature | working |
| `00B4` | `COOLANT_TEMP_AT_START_B4` | COOLANT_TEMP_B1 tracked while engine stopped, frozen when running / Copy of B1 latched while in START mode | strong |
| `00B5` | `INTAKE_AIR_TEMP_B5` | NTC-linearised intake air temperature (default raw 79) / Intake air temperature code from ADC mux ch 0xC0 via NTC table 9E22, fail-safe 0x79, fault 7E.02; drives air density factor table 8E33 (0x80 at B5=0x60) in 9cfb / Second thermistor (ADC AF, same table 9E22, fault default 0x79); used in density factor CD and after-start enrichment / Second thermistor input via table 9E22 (fault default 0x79, flag 7E.1); used for hot-air spark retard 2C15 / Intake air temperature (ADC $AF via table 9E22, fault -> $7E.1 = code 10) | strong |
| `00B6` | `IAT_AT_START_B6` | IAT_B5 tracked while engine stopped, frozen when running | strong |
| `00B7` | `BARO_PRESSURE_B7` | Barometric pressure 8-bit (default 0xCD = sea level, also when 5E bit1/bit3 or SPECIAL_MODE=5A) / Barometric/atmospheric pressure code from ADC mux ch 0x40 (valid 0x4D..0xE6, default 0xCD, forced 0xCD for variants 5E.02/5E.08); drives density factor table 8E43 (0x80 at 0xCD) / Barometric pressure (ADC $A7, fault -> $7E.3 = code 14, default 0xCD) | strong |
| `00B8` | `BATTERY_VOLTAGE_B8` | Battery voltage 8-bit (mux X3/X7), -> injector dead time 82A2 (INJ_DELAY_OFFSET_128) and 8E53 limit / ADC mux channel 0x60 high byte; injector dead-time axis (dead time falls monotonically from FF to 1A), sampled every RTI during cranking. Was ADC_MUX_60_OR_E0_HIGHBYTE_B8 / ADC mux 0x60/E0 high byte; axis of dwell table 8E53 (dwell falls with voltage) | strong |
| `00B9` | `AFM_RAW10_B9` | AFM ADC 10-bit clamped to CAL 8055 (0x333) | strong |
| `00BB` | `AIRFLOW_RATE_BB` | Linearised air flow rate from AFM (or rpm-based limp-home value) / Linearised air-flow-meter value from ADC_RESULT_BUF_0 (9ad7, 16-bit table 9AF5), scaled by engine variant factor; 12-bit used range / Linearized airflow (written 9B6A via LIB_INTERP1D_U16 table 9AF5); BB*E9 gives load; averaged for O2 learning | strong |
| `00BD` | `ENGINE_LOAD_BD` | Corrected air charge per 120 deg (density-corrected, limited) = main engine load / Air charge per intake: airflow*period (00BF) filtered (C1/C3), limited by rpm max table (C9) and multiplied by density factor CD; >>5 = load8 used for flags 4C/4D / Filtered load / air quantity per intake x density factor CD (9c2e); base of INJ_PW_BASE_134 / Engine load (airflow per rev, limited/filtered at 9CA8); Y axis of spark maps (BD-0x200, BD-0x300) | strong |
| `00BF` | `AIR_CHARGE_RAW_BF` | Airflow x period x variant factor = raw air charge per 120 deg | strong |
| `00C1` | `AIR_CHARGE_FILT_A_C1` | AIR_CHARGE_RAW_BF filtered, coefficient TBL 8194 vs rpm | strong |
| `00C3` | `AIR_CHARGE_FILT_B_C3` | AIR_CHARGE_RAW_BF filtered, coefficient TBL 81A2/81B0 vs rpm | strong |
| `00C5` | `ENGINE_LOAD_SLOW_C5` | Slow-filtered ENGINE_LOAD_BD (CAL 8061) | strong |
| `00C7` | `LOAD_RISE_RATE_C7` | (BD - C5) x 8 when positive (acceleration) / Positive rate of BASE_LOAD_BD (BD - filtered C5)<<3, accel enrichment input / (BD - filtered BD) <<3 from 9CD5, tip-in detector used by D3A9 | strong |
| `00C8` | `LOAD_FALL_RATE_C8` | (C5 - BD) x 8 when positive (deceleration) / Negative rate of BASE_LOAD_BD, decel enleanment input | strong |
| `00C9` | `LOAD_LIMIT_C9` | Max air charge vs rpm (TBL 815C) | strong |
| `00CB` | `IAT_DENSITY_FACTOR_CB` | TBL 8E33[IAT], 0x80 = 1.0 | strong |
| `00CC` | `BARO_CORR_FACTOR_CC` | TBL 8E43[BARO], 0x80 = 1.0 / Factor (0x80=1.0, via LIB_MUL_X_BY_FACTOR) from ADC B7 table 8E43; squared on cranking PW (possibly barometric correction) | strong |
| `00CD` | `AIR_DENSITY_CORR_CD` | Combined IAT x baro correction, 0x80 = 1.0 | strong |
| `00CE` | `TPS_RAW10_CE` | TPS 10-bit (prev in D0) / Throttle position 10-bit (ADC_RESULT_BUF_1>>6, 0xFF<<2 on fault 7E.04); previous in 00D0 | strong |
| `00D0` | `TPS_RAW10_PREV_D0` | Previous TPS 10-bit sample (8 ms earlier) | strong |
| `00D2` | `TPS_8BIT_D2` | TPS 8-bit (prev in D3) / Throttle position 8-bit (ADC_RESULT_BUF_1 10-bit >>2), previous in D3 | strong |
| `00D3` | `TPS_8BIT_PREV_D3` | Previous TPS 8-bit | strong |
| `00D4` | `TPS_DELTA_D4` | TPS change per 8 ms, 0x80 offset (prev in D5) | strong |
| `00D5` | `TPS_DELTA_PREV_D5` | Previous TPS_DELTA_D4 | strong |
| `00D6` | `TPS_CLOSED_LEARNED_8BIT_D6` | KAM 0x0003 / 4 for comparison with TPS_8BIT_D2 / Learned throttle-closed position (RAM 0003, 10-bit counts) /4 for comparison with TPS_8BIT_D2 | strong |
| `00D7` | `IDLE_TPS_AVG_MIN_D7` | Minimum of averaged idle TPS samples | strong |
| `00D8` | `IDLE_TPS_SUM_D8` | Accumulator of TPS samples for idle learning | strong |
| `00DA` | `IDLE_TPS_SAMPLE_CNT_DA` | Remaining samples (2^CAL 803C) | strong |
| `00DB` | `IDLE_TPS_STEP_DIR_DB` | 0x7F/0x81/0x80 step direction for KAM 0x0005 | working |
| `00DC` | `IDLE_SWITCH_DEBOUNCE_DC` | Debounce counter for idle switch (LIB_STEP_LIMIT, CAL 8034/8035) | working |
| `00DD` | `CRANK_EVENT_TIMEOUT_DD` | 131 ms counter since last TIC1 period update; > CAL 8E19 = engine stopped | confirmed |
| `00DE` | `ENGINE_SPEED_DE` | Engine speed = 20480000/E9 = rpm x 1.024 (512 = 500 rpm); 0 when stopped / Engine speed, 16 bit, written by CALC_ENGINE_SPEED_SCALE_FROM_PERIOD_A09E (DE = ~20480000/ENGINE_PERIOD_CURRENT_E9 via hidden LSRD;STD $DE tail at a0d6); LSB ~0.977 rpm (1024 = 1000 rpm), cleared on stall; DE*8>>8 = 31.25 rpm/count / Engine speed word (cleared at stall), axis of rpm tables; DE>>5 compared to fuel-cut thresholds / Engine speed (rpm-like, 0x200..0x1C00 axis in GET_DE_NORMALIZED); compared with idle target 2CAA in idle spark control / 16-bit engine speed computed from period E9 (a09e..a0dc, STD $DE); idle target tables x8 give 640..1840 so 1 LSB = 1 rpm is likely / Engine speed, most likely 1 rpm/bit (map columns every 0x200, running flag $43.4 at >=0x200, idle targets x8 ~ 670..1840) | confirmed |
| `00E0` | `ENGINE_PHASE_0_11_E0` | Crank phase 0..11 (60 deg steps over 720 deg), 0x0B = unsynchronised start value | strong |
| `00E1` | `CRANK_EDGE_TIMEOUT_E1` | Main-loop tick counter since last crank (IC1) edge while starter active; cleared by every crank edge; limit CAL 8E13 | confirmed |
| `00E2` | `ENGINE_SYNC_TIMEOUT_COUNTER_E2` | Down-counter (init CAL 8E12) decremented by custom FFD2 interrupt; 0 => fault 7C.3 / Crank edges allowed without a valid cam edge (reload CAL 8E12 = 26); reaching 0 sets 7C.08 sync lost and clears 5A.08 | confirmed |
| `00E3` | `CAM_EDGES_SINCE_CRANK_E3` | TIC2 edges since reset (saturating); >= CAL 8E14 => fault 7C.2/7C.6 / Number of IC2 (cam) edges since the last IC1 (crank) edge, sat 0xFF; >= CAL 8E14 means crank signal missing | confirmed |
| `00E4` | `ENGINE_PHASE_PENDING_SYNC_E4` | Candidate phase during sync search (0..11, 0x0B = idle); copied to ENGINE_PHASE_0_11_E0 when two cam transitions 6 edges apart confirm | confirmed |
| `00E5` | `START_BLANKING_E5` | Loaded with CAL 8E15 at starter-on at standstill (a0ef), decremented in a449; blocks aux pulse plausibility counting | confirmed |
| `00E6` | `CAM_EDGES_AFTER_START_E6` | Init CAL 8E18, decremented per TIC2 edge; 0 required before leaving bypass mode / Loaded with CAL 8E18 (3) at start, decremented per cam edge; must be 0 before PORT_1002.7 can be released (a0ef) | confirmed |
| `00E7` | `CRANK_EDGE_WINDOW_E7` | Crank edge counter for the aux pulse plausibility window (length CAL 8E16 = 18 edges) | confirmed |
| `00E8` | `AUX_PULSE_COUNT_E8` | NE2 candidate pulses counted by the FFD2 handler while NE1 is selected ($1002.7 set); compared with CAL 8E17 after 18 crank edges -> 6E.08 ok / 6E.04 fault (with CAL 8032 = 0 -> DTC 02) | strong |
| `00E9` | `ENGINE_PERIOD_CURRENT_E9` | Time per 120 deg crank (between A events) = 2 x TCNT delta => 1 us units if TCNT = 2 us; FFFF = stopped. RPM = 20,000,000 / E9 | strong |
| `00EB` | `ENGINE_EVENT_A_PERIOD_RAW_EB` | Raw A-event period (1 us), before averaging | confirmed |
| `00ED` | `ENGINE_PERIOD_PREVIOUS_ED` | Previous ENGINE_PERIOD_CURRENT_E9 | confirmed |
| `00EF` | `ENGINE_EVENT_B_PERIOD_FILTERED_EF` | B-event period, averaged with previous at >=2000 rpm | confirmed |
| `00F1` | `ENGINE_EVENT_B_PERIOD_RAW_F1` | Raw B-event period (1 us) | confirmed |
| `00F3` | `ENGINE_CAPTURE_DELTA_CORRECTED_F3` | TIC1 + (TCNT - 2 - MCU_CUSTOM_CAPTURE_52): latency-corrected edge time | strong |
| `00F5` | `ENGINE_CAPTURE_LAST_EVENT_A_F5` |  |  |
| `00F7` | `ENGINE_CAPTURE_LAST_EVENT_B_F7` |  |  |
| `00F9` | `PREDICTED_ENGINE_PERIOD_F9` | Predicted 120 deg period (us) = E9 +/- acceleration term (gains 8478..847B), used for spark/dwell timing | strong |
| `00FB` | `FUEL_CUT_RPM_FB` | CORRECTION_OR_OFFSET_FB renamed: decel fuel-cut rpm threshold (31.25 rpm/count) by coolant, TBL 81BE/81C6; bafc: rpm >= value -> 68.02 | strong |
| `00FC` | `FUEL_CUT_RPM_ALT1_FC` | Decel fuel-cut rpm by coolant TBL 81CE, used by bafc when 53.01 and 58.80 | strong |
| `00FD` | `FUEL_CUT_RPM_ALT2_FD` | Decel fuel-cut rpm by coolant TBL 81D6, used by bafc when 58.08 and 58.40 | strong |
| `00FE` | `FUEL_CUT_RPM_MIN_FE` | max(FUEL_CUT_RPM_FB, CAL 8064 0x43=2094 rpm), used by bafc when 53.08 clear and (58.40 clear or 6B.80) | strong |
| `00FF` | `REV_LIMIT_RPM_FF` | Over-rev fuel-cut rpm (31.25 rpm/count): 0xF0=7500 warm, 0xB0=5500 cold or coolant sensor fault | strong |
| `0100` | `LOAD_THR_RPM_0100` | Load threshold over rpm (TBL 8140) for flag 4C.01 | confirmed |
| `0101` | `LOAD_THR_RPM_0101` | Load threshold over rpm (TBL 816A) for flag 4C.10 | confirmed |
| `0102` | `LOAD_THR_RPM_0102` | Load threshold over rpm (TBL 814E) for flag 4C.04 | confirmed |
| `0103` | `LOAD_THR_RPM_0103` | Load threshold over rpm (TBL 8178) for flag 4D.01 | confirmed |
| `0104` | `TPS_WOT_THR_RPM_0104` | Throttle opening threshold over rpm (TBL 8186) for flag 4F.01 (WOT) | confirmed |
| `0105` | `ENGINE_STOP_DELAY_0105` | Reloaded with CAL 8063 while rpm >= CAL 806D (312 rpm), counts down otherwise; flag 42.02 can only clear when 0 | strong |
| `0106` | `IDLE_TIMER_0106` | Reloaded with CAL 805B (0x2A) while not idle, decremented by ae8a; 0 and idle -> 57.80 | strong |
| `0107` | `IDLE_TIMER_0107` | Reloaded with CAL 805C (0x0A) while not idle; 0 and idle -> 57.40 | strong |
| `0108` | `IDLE_TIMER_0108` | Reloaded with CAL 805D (0x01) while not idle; 0 and idle -> 58.02 | strong |
| `0109` | `PB6_OFF_DELAY_0109` | Reloaded with CAL 805E while SWITCH_INPUTS_55.40 set, counts down otherwise; 57.08 = input or delay running | strong |
| `010A` | `VSS_PULSES_3WIN_10A` | Sum of VSS pulses over last 3 windows of 5 TOF (~1.97 s); vehicle speed / VSS rising edges in the last 3 windows of 4 timer overflows (~393 ms); proportional to vehicle speed | strong |
| `010B` | `VSS_LAST_CAPTURE_010B` | TIC3 time of last accepted VSS edge (glitch filter reference) | confirmed |
| `010D` | `VSS_EDGE_COUNT_10D` | VSS pulses in current 655 ms window (TIC3) / Rising VSS edges counted in current window (af38), moved to 010F/0110 history by af09 | confirmed |
| `010E` | `VSS_WINDOW_TOF_COUNT_010E` | Timer-overflow counter 0..4 defining the VSS counting window | confirmed |
| `0111` | `O2_SENSOR_1_8BIT_111` | ADC6 x4 (0..1.25 V), saturating / O2 sensor A voltage 8-bit (ADC_RESULT_BUF_6, 4.9 mV/count, sat 1.25 V) | strong |
| `0112` | `O2_SENSOR_2_8BIT_112` | ADC5 (or ADC6 if single sensor) x4 / O2 sensor B voltage 8-bit (ADC_RESULT_BUF_5 if 5D.40 else BUF_6) | strong |
| `0113` | `O2_B_DELAY_INTEGRATOR_0113` | Signed rich/lean delay integrator for O2 sensor B (LIB_STEP_LIMIT) | strong |
| `0114` | `O2_A_DELAY_INTEGRATOR_0114` | Signed rich/lean delay integrator for O2 sensor A (LIB_STEP_LIMIT) | strong |
| `0115` | `O2_B_WINDOW_TIMER_0115` | O2 B activity window timer (reload CAL 8051) | strong |
| `0116` | `O2_A_WINDOW_TIMER_0116` | O2 A activity window timer (reload CAL 8051) | strong |
| `0117` | `O2_B_ACTIVITY_COUNT_0117` | Windows left without rich+lean excursion for O2 B (reload CAL 8052); 0 -> 5F.20 not switching | strong |
| `0118` | `O2_A_ACTIVITY_COUNT_0118` | Windows left without rich+lean excursion for O2 A (reload CAL 8052); 0 -> 61.20 not switching | strong |
| `0119` | `O2_B_RICH_INTEGRAL_0119` | Sum of O2 B excess above 0x71 in current window | confirmed |
| `011B` | `O2_B_LEAN_INTEGRAL_011B` | Sum of O2 B deficit below 0x71 in current window | confirmed |
| `011D` | `O2_A_RICH_INTEGRAL_011D` | Sum of O2 A excess above 0x71 in current window | confirmed |
| `011F` | `O2_A_LEAN_INTEGRAL_011F` | Sum of O2 A deficit below 0x71 in current window | confirmed |
| `0121` | `O2_B_ACTIVATION_TIMER_0121` | Activation timer of O2 sensor B (AN5, flags 5F, bank B/D/F); expiry sets DTC 15 (82.0) | confirmed |
| `0122` | `O2_A_ACTIVATION_TIMER_0122` | Activation timer of O2 sensor A (AN6, flags 61, bank A/C/E); expiry sets DTC 23 (82.2) | confirmed |
| `0123` | `O2_TEST_ENABLE_DELAY_0123` | Delay (CAL 8053) until O2 response test conditions are considered stable | working |
| `0124` | `O2_B_RESPONSE_TIMER_0124` | O2 B response test window (CAL 8054); also read by ed8a | working |
| `0125` | `O2_A_RESPONSE_TIMER_0125` | O2 A response test window (CAL 8054); also read by ed8a | working |
| `0126` | `INJ_PW_CRANK_HALF_126` | Cranking pulse width / 2 (ticks): from TBL_CRANK_PW_BY_ECT_824E * f(CC)^2 (*0.59 after 018B expired); applied as 2*0126 + dead time. Was INJ_DELAY_BASE_126 | confirmed |
| `0128` | `INJ_DEAD_TIME_128` | Injector dead time (ticks) from battery voltage table 82A2, added to every pulse. Was INJ_DELAY_OFFSET_128 | confirmed |
| `012A` | `INJ_PW_FINAL_ACE_12A` | FINAL injector pulse width (ticks, incl. dead time) for channels A/C/E (HC11 TOC4/TOC3/TOC2, IC700) in sequential mode. Was INJ_DELAY_GROUP_EVEN_12A (it is a width, not a delay) | confirmed |
| `012C` | `INJ_PW_FINAL_BDF_12C` | FINAL injector pulse width (ticks, incl. dead time) for channels B/D/F (PTM T1/T2/T3, IC701) in sequential mode. Was INJ_DELAY_GROUP_ODD_12C | confirmed |
| `012E` | `INJ_PW_EFF_ACE_12E` | Effective pulse width A/C/E before dead time (INJ_PW_BASE_134*FUEL_CORR_TOTAL_ACE_138/4096) | confirmed |
| `0130` | `INJ_PW_EFF_BDF_130` | Effective pulse width B/D/F before dead time (INJ_PW_BASE_134*FUEL_CORR_TOTAL_BDF_136/4096) | confirmed |
| `0132` | `ENGINE_PERIOD_X3_MINUS_500_132` | 3 x E9 - CAL 81DF(500) = us per crank revolution minus 500 us / 3*ENGINE_PERIOD_CURRENT_E9 - CAL 81DF(500): upper limit of the final pulse width (max injection time) | confirmed |
| `0134` | `INJ_PW_BASE_134` | Base pulse width = BASE_LOAD_BD * variant factor * CAL 81DE factor | confirmed |
| `0136` | `FUEL_CORR_TOTAL_BDF_136` | Total multiplicative fuel correction bank B/D/F, 0x1000 = 1.0 (c143) | confirmed |
| `0138` | `FUEL_CORR_TOTAL_ACE_138` | Total multiplicative fuel correction bank A/C/E, 0x1000 = 1.0 (c143) | confirmed |
| `013A` | `WARMUP_ENRICH_13A` | Warm-up enrichment term (units 1/128) from load table x 013C, limited by 2*013D. Was OFSSET_BASE_013A | strong |
| `013C` | `WARMUP_ENRICH_013C` | 2D map 833C [ECT][start ECT] gain for warm-up enrichment / Output of 2D map 833C (coolant B1 x B4) from C203 (warm-up enrichment candidate); closed loop allowed when <= 8209 | strong |
| `013D` | `WARMUP_ENRICH_LIMIT_13D` | 2D map 837E [ECT][start ECT] limit for warm-up enrichment | strong |
| `013F` | `AFTERSTART_ENRICH_13F` | After-start enrichment (1/4096 units), set in start mode by ECT (or IAT), decays by start-ECT rate | strong |
| `0145` | `ACCEL_ENRICH_145` | Acceleration enrichment (1/128 units) from positive load rate C7. Was OFSSET_A_0145 | strong |
| `0146` | `ACCEL_ENRICH_COLD_GAIN_146` | Extra accel-enrichment gain set by ECT at start, decays by CAL 81FA | strong |
| `0148` | `DECEL_ENLEAN_148` | Deceleration enleanment (subtracted *32) from negative load rate C8. Was INDEX_TIMES_32_0148 | strong |
| `014B` | `RPM_ENRICH_14B` | RPM dependent enrichment (net of warm-up) in FUEL_MODE 0x20. Was OFFSET_B_014B | working |
| `014C` | `LOAD_SWITCH_ENRICH_14C` | Decaying enrichment step when 7A.7 or 53.5 switches on (likely electrical/A-C load) | working |
| `014E` | `LOAD_SWITCH_STATE_14E` | bit0=7A.7, bit1=53.5 snapshot for edge detection (c3d8) | confirmed |
| `014F` | `EVENT_ENRICH_14F` | Decaying enrichment started on rising edge of 58.6 (TBL 82E7 by ECT) | working |
| `0151` | `BANK_TRIM_ACE_151` | Bank A/C/E mixture trim, 0x20 neutral (open-loop RPM table 8314 or map 83C0) | strong |
| `0152` | `BANK_TRIM_BDF_152` | Bank B/D/F mixture trim, 0x20 neutral (open-loop RPM table 8322 or map 83C0). Was OFFSET_C_0152 | strong |
| `0154` | `O2_FB_CORR_BANK_BDF_154` | Closed-loop (O2) feedback correction for bank B/D/F, 0x400 = 1.0 (c52b) / Bank-1 O2 closed-loop integrator (0x400 neutral, 16 bit) added in injector pulse calc C143 and monitored at F6B1; written C52B/C9F2, init B45B | strong |
| `0156` | `O2_FB_SAVED_BANK_BDF_156` | Clamped stored copy of 0154 (c4e2), restart value in c52b / Bank-1 integrator snapshot clamped 8215..8213 taken off-idle by C4E2 | strong |
| `0158` | `O2_FB_CORR_BANK_ACE_158` | Closed-loop (O2) feedback correction for bank A/C/E, 0x400 = 1.0 (c630) / Bank-2 O2 closed-loop integrator (0x400 neutral) used in C1CD for second injector bank; written by UPDATE_O2_FEEDBACK_BANK2_158 and APPLY_O2_ADAPTIVE_BANK2_15D | strong |
| `015A` | `O2_FB_SAVED_BANK_ACE_15A` | Clamped stored copy of 0158 (c4e2) / Bank-2 integrator snapshot (clamp 8215..8213) restored after idle via 0x191 | strong |
| `015C` | `O2_LEARN_CORR_BANK_BDF_15C` | Learned correction bank B/D/F (0x80 neutral, x8 in 1/4096), written c9f2/INIT_03 / Bank-1 learned additive pulse correction (0x80 neutral) from KAM 0x07 scaled by airflow, added in C16B | strong |
| `015D` | `O2_LEARN_CORR_BANK_ACE_15D` | Learned correction bank A/C/E (0x80 neutral), written ca6e/INIT_03 / Bank-2 learned additive pulse correction (0x80 neutral), added in C1BD | strong |
| `015E` | `O2_LEARN_SUM_FB_BANK1_15E` | Learning sum of integrator 0x154>>3 (bank 1) | strong |
| `0160` | `O2_LEARN_SUM_FB_BANK2_160` | Learning sum of integrator 0x158>>3 (bank 2) | strong |
| `0162` | `O2_LEARN_SUM_AIRFLOW_BANK1_162` | Learning sum of airflow BB>>4 (bank 1) | strong |
| `0164` | `O2_LEARN_SUM_AIRFLOW_BANK2_164` | Learning sum of airflow BB>>4 (bank 2) | strong |
| `0166` | `O2_LEARN_DELTA_BANK1_166` | Signed change of learned value at last learn (bank 1), moved out of integrator by C9F2 | strong |
| `0167` | `O2_LEARN_DELTA_BANK2_167` | Signed change of learned value at last learn (bank 2) | strong |
| `0168` | `O2_LEARN_DELAY_COUNTER_168` | Learning start delay (reload 821B, init B472); learning samples only when 0 | strong |
| `0169` | `O2_LEARN_SAMPLE_COUNTER_BANK1_169` | Remaining samples (821C) in current bank-1 averaging window | strong |
| `016A` | `O2_LEARN_SAMPLE_COUNTER_BANK2_16A` | Remaining samples (821C) in current bank-2 averaging window | strong |
| `016B` | `INJ_START_EVENT_COUNT_16B` | Number of remaining start-mode injection events, loaded from TBL 825E by ECT while in START, decremented per dispatch. Was INJ_PHASE_COUNT_16B | confirmed |
| `016C` | `INJ_TIMING_PHASE_RUN_16C` | Running injection reference phase (0..11) chosen by ba72 | confirmed |
| `016D` | `INJ_TIMING_PHASE_START_16D` | Start/unsynchronised injection reference phase = CAL 824A | confirmed |
| `016E` | `INJ_REFERENCE_PHASE_16E` | Active reference phase; channel A fires at E0 == 016E, B two steps later ... F ten steps later | confirmed |
| `016F` | `INJ_CURRENT_REL_PHASE_16F` | Last dispatched relative phase (catch-up pointer) | confirmed |
| `0170` | `INJ_TARGET_REL_PHASE_170` | (ENGINE_PHASE_0_11_E0 - 016E) mod 12 | confirmed |
| `0171` | `INJ_SPLIT_DELAY_A_171` | Channel A crank-split RTI delay counter (also 0174 B, 0177 C, 017A D, 017D E, 0180 F) | confirmed |
| `0172` | `INJ_SPLIT_REMAIN_A_172` | Channel A crank-split remaining half-width word (also 0175 B, 0178 C, 017B D, 017E E, 0181 F) | confirmed |
| `0183` | `NEXT_TOC4_TIME_183` | Scheduled end time (TCNT) of channel A pulse | confirmed |
| `0185` | `NEXT_TOC3_TIME_185` | Scheduled end time (TCNT) of channel C pulse | confirmed |
| `0187` | `NEXT_TOC2_TIME_187` | Scheduled end time (TCNT) of channel E pulse | confirmed |
| `0189` | `POSTSTART_DELAY_189` | Post-start delay counter (CAL 8240) blocking decel fuel cut and some modes | strong |
| `018A` | `FUEL_STATE_DELAY_18A` | Delay counter (CAL 81EC) for FUEL_MODE 0x20/0x40 decision | working |
| `018B` | `CRANK_PW_FULL_COUNTER_18B` | Start-event counter (CAL 823E=12); while nonzero full cranking pulse, afterwards reduced by CAL 823F. Was INJ_TRANSIENT_MODE_COUNTER_18B | strong |
| `018C` | `INJ_ODD_GROUP_INHIBIT_18C` | Bank B/D/F injection-cut timer (CAL 8244) while 69 bit3 | confirmed |
| `018D` | `INJ_EVEN_GROUP_INHIBIT_18D` | Bank A/C/E injection-cut timer (CAL 8245) while 69 bit5 | confirmed |
| `0190` | `DECELCUT_DELAY_190` | Delay (CAL 81ED) blocking decel fuel cut after 58.6 rises at high rpm | working |
| `0191` | `O2_FB_RESTORE_TIMER_191` | Timer set by C7F4 (8211) at closed throttle, decremented BD72; while >0 after throttle opens integrators start from saved 0x156/0x15A+8212 | working |
| `0192` | `ASYNC_INJ_PW_FCUT_RECOVER_192` | Async all-injector pulse base (x32 ticks) used on 57.7 falling edge in decel fuel cut. Was TIMED_OUTPUT_DELAY_BASE_192 | strong |
| `0196` | `ASYNC_ACCEL_INJ_INTERVAL_196` | Holdoff reload for async accel injection (TBL 8294 by rpm) | strong |
| `0197` | `ASYNC_ACCEL_INJ_WINDOW_197` | Window counter (CAL 8232) during which async accel pulses are allowed | strong |
| `0198` | `ASYNC_ACCEL_INJ_HOLDOFF_198` | Holdoff counter between async accel injection windows | strong |
| `0199` | `START_PRIME_PW_199` | Start prime pulse base (x64 ticks) from TBL 8266 by ECT | strong |
| `019A` | `START_PRIME_DELAY_19A` | Delay counter (CAL 8238) after 55.0 rising edge before start prime pulse | strong |
| `019B` | `OUTPUT_INHIBIT_COUNTER_19B` | Timer reloaded with CAL 8235 on falling edge of 58.7; nonzero inhibits async pulses/accel enrichment (with 49 bits) | confirmed |
| `019C` | `FUEL_CUT_RPM_HI_19C` | Decel fuel-cut rpm threshold in (ENGINE_SPEED_DE>>5) units | strong |
| `019D` | `FUEL_CUT_RPM_LO_19D` | 019C minus hysteresis (CAL 8065..8067) | strong |
| `019E` | `AFTER_START_TIMER_019E` | Reloaded with CAL 8E1A while starter 55.01 active, then counts down (aea6) | strong |

## MCU registers

| Addr | Name | Meaning | Conf. |
|---|---|---|---|
| `1000` | `HC11_PORTA_1000` | PA0 = IC3 vehicle speed sensor, PA1 = IC2 cam (G) signal level, PA2 = IC1 crank (Ne) signal level, PA7 checked in TIC1 ISR | strong |
| `1001` | `MCU_DDRA_1001` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1002` | `MCU_PORT_1002` | Custom output port (DDR $1003): bit1 = set while rpm < 500 (fuel pump relay candidate), bit4 fan relay (DTC 67, high=on), bit5 fan relay (low=on), bit6 fan relay (high=on), bit7 = crank signal select NE1 (1) / NE2 (0), bits2/3 spare | strong |
| `1003` | `MCU_PORT_1002_DDR_1003` | Direction register for 1002 (0xFE: bit0 input) | working |
| `1004` | `MCU_PORTB_1004` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1005` | `MCU_PORTF_1005` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1006` | `MCU_PORTC_1006` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1007` | `MCU_DDRC_1007` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1008` | `MCU_PORTD_1008` | Port D; bit1 = MIL / check-engine lamp output (UPDATE_MIL_AND_MONITOR_F5BA); bit5 = knock IC SPI latch | strong |
| `1009` | `MCU_DDRD_1009` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `100A` | `MCU_PORTE_100A` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `100B` | `MCU_CFORC_100B` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `100C` | `MCU_OC1M_100C` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `100D` | `MCU_OC1D_100D` | Bit7 = level driven on PA7 at TOC1 match (0 = dwell on, 1 = spark/off) | strong |
| `100E` | `HC11_TCNT_100E` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1010` | `MCU_TIC1_1010` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1012` | `MCU_TIC2_1012` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1014` | `MCU_TIC3_1014` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1016` | `MCU_TOC1_1016` | Ignition: TOC1 schedules dwell start (OC1D7=0, PA7 low) and spark (OC1D7=1, PA7 rising edge) / TOC1 compare drives PA7 = ignition IGT output (rising = spark edge set by d7f6, falling = dwell start set by d888) | strong |
| `1018` | `HC11_TOC2_1018` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `101A` | `HC11_TOC3_101A` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `101C` | `HC11_TOC4_101C` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `101E` | `MCU_TI4O5_101E` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1020` | `HC11_TCTL1_1020` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1021` | `MCU_TCTL2_1021` | TCTL2 input capture edge control: bits5:4 IC1 (crank), 3:2 IC2 (cam), 1:0 IC3 (VSS) toggled after each capture to capture both edges | confirmed |
| `1022` | `MCU_TMSK1_1022` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1023` | `MCU_TFLG1_1023` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1024` | `MCU_TMSK2_1024` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1025` | `MCU_TFLG2_1025` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1026` | `MCU_PACTL_1026` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1027` | `MCU_PACNT_1027` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1028` | `MCU_SPCR_1028` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1029` | `MCU_SPSR_1029` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `102A` | `MCU_SPDR_102A` |  |  |
| `102C` | `MCU_PPAR_102C` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `102D` | `MCU_REG_2D_102D` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1030` | `MCU_ADCTL_1030` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1031` | `MCU_PORT_1031` | Custom data port (DDR at 1032=02): bit1 output used by ignition code, bit3 input (diagnostic TEST candidate) / Port register of custom MCU; bit3 input = TEN diagnosis terminal (0 = grounded -> $55.7) | strong |
| `1032` | `MCU_PORT_1031_DDR_1032` | Direction register for 1031 (0x02) | strong |
| `1033` | `MCU_PORT_1033_PWMPINS_MUXSEL` | Custom data port: bits7..5 = TC4051 IC13 select A/B/C, bits0-2 outputs, bit4 input; init 0x0F / GPIO port of custom MCU (not ADR3): bits0..3 = PWM1..4 pins / GPIO when PWM disabled (b0 EGR vent, b1 EGR vacuum, b2 purge soft-PWM, b3 PWM34 monitor output), bits5..7 = external analog multiplexer select | strong |
| `1034` | `MCU_PORT_1033_DDR_1034` | Direction register for 1033 (0xEF) | strong |
| `1038` | `MCU_OPT2_1038` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1039` | `MCU_OPTION_1039` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `103A` | `MCU_COPRST_103A` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `103B` | `MCU_PPROG_103B` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `103C` | `MCU_HPRIO_103C` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `103D` | `MCU_INIT_103D` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `103F` | `MCU_CONFIG_103F` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1040` | `MCU_ADC16_RES0_1040` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1042` | `MCU_ADC16_RES1_1042` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1044` | `MCU_ADC16_RES2_1044` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1046` | `MCU_ADC16_RES3_1046` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1048` | `MCU_ADC16_RES4_1048` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `104A` | `MCU_ADC16_RES5_104A` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `104C` | `MCU_ADC16_RES6_104C` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `104E` | `MCU_ADC16_RES_MUX_104E` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1050` | `MCU_CUSTOM_CAP_CTL_50_1050` | Custom compare/gate control: bit3 enable, bit2 gate level at $1054 compare (knock window open/close) | working |
| `1051` | `MCU_CUSTOM_CAP_51_1051` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1052` | `MCU_CUSTOM_CAPTURE_52_1052` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1054` | `MCU_CUSTOM_COMPARE_54_1054` | Loaded with spark time at every spark edge, $1050 bit2 cleared when $1031 bit1 set; second ignition-related compare (IGF/tach?) / Custom compare time opening/closing the knock measurement window | working |
| `1058` | `MCU_CUSTOM_CFG_58_1058` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1060` | `MCU_PWCLK_1060` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1061` | `MCU_PWPOL_1061` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1062` | `MCU_PWSCAL_1062` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1063` | `MCU_PWEN_1063` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1064` | `MCU_PWCNT1_1064` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1065` | `MCU_PWCNT2_1065` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1066` | `MCU_PWCNT3_1066` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1067` | `MCU_PWCNT4_1067` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1068` | `MCU_PWPER1_1068` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1069` | `MCU_PWPER2_1069` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `106A` | `MCU_PWPER34_16_106A` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `106C` | `MCU_PWDTY1_106C` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `106D` | `MCU_PWDTY2_106D` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `106E` | `MCU_PWDTY34_16_106E` | 16-bit PWM34 duty (period 0x4E20) driving the diagnosis monitor output ($1033 bit3): switch monitor / O2 monitor / lamp; NOT the IAC valve (IAC is OC5/PA3) | strong |
| `1070` | `MCU_SCBDH_1070` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1071` | `MCU_SCBDL_1071` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1072` | `MCU_SCCR1_1072` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1073` | `KNOCK_COUNTER_CTRL_1073` | P2-layout SCCR2 position; here bit1 read as knock pulse counter overflow and written 0x02 to re-arm (no SCI data use anywhere in firmware) | working |
| `1074` | `MCU_SCSR1_1074` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1075` | `KNOCK_PULSE_COUNT_1075` | P2-layout SCSR2 position; read as knock comparator pulse count of last window, cleared by writing 0 | working |
| `1076` | `MCU_SCDRH_1076` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1077` | `MCU_SCDRL_1077` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |
| `1079` | `MCU_REG_79_1079` | MCU register (P2/K-family layout, custom Denso SC402617FN; verify) | working |

## IC7 PTM / IC4 PIA / IC3 input

| Addr | Name | Meaning | Conf. |
|---|---|---|---|
| `2000` | `IC7_PTM_CTRL13` |  |  |
| `2001` | `IC7_PTM_STATUS_CTRL2` |  |  |
| `2002` | `IC7_PTM_T1_MSB` |  |  |
| `2003` | `IC7_PTM_T1_LSB` |  |  |
| `2004` | `IC7_PTM_T2_MSB` |  |  |
| `2005` | `IC7_PTM_T2_LSB` |  |  |
| `2006` | `IC7_PTM_T3_MSB` |  |  |
| `2007` | `IC7_PTM_T3_LSB` |  |  |
| `2400` | `PIA_PORTA_DDRA` | PIA port A inputs: PA0..PA3 switch inputs ($55), PA4 actuator-circuit monitor used by INIT_13 (0 with all tested outputs on, 1 when one is switched off), PA5..PA7 variant coding straps ($5E) | strong |
| `2401` | `PIA_PORTB_DDRB` | Bit4 (PB4 -> IC5 SE123) read here as PRC solenoid latch, active low (written in F344, also raises idle target at EA63) / PIA port B outputs (active low via SE123): PB0 A/C relay (L), PB1 spare, PB2 VRIS1 (3J), PB3 VRIS2 provision (3I), PB4 PRC solenoid (3M), PB5 unidentified (IC800:7), PB6 input A/C switch, PB7 watchdog strobe | strong |
| `2402` | `PIA_CONTROL_A` |  |  |
| `2403` | `PIA_CONTROL_B` |  |  |
| `2800` | `IC3_INPUT_PORT` | Switch inputs via IC500/IC6, XOR-normalised (bits2..7 inverted except variant cases) and debounced into MODE_FLAGS_53 | confirmed |

## External SRAM (IC10)

| Addr | Name | Meaning | Conf. |
|---|---|---|---|
| `2C00` | `SPARK_ADVANCE_TARGET_2C00` | Calculated spark advance (raw counts, larger = earlier, 0x49 = reference event B) from CALC_SPARK_ADVANCE_TARGET_2C00 | strong |
| `2C01` | `SPARK_ADVANCE_LIMITED_2C01` | 2C00 minus knock retard 2C05 (modes 2/8), limited to [8498, 2C0A] in D888 / Final spark advance after knock retard and min/max clamps (d888) | strong |
| `2C02` | `SPARK_ADVANCE_OUTPUT_2C02` | Final spark advance used by the scheduler: 1 count = 0.234 deg crank (120/512), 0x49 = spark at crank event B (~10 deg BTDC assumed); verified at D4C3-D4DB | strong |
| `2C04` | `SPARK_ADVANCE_BASE_2C04` | Base advance (mode table + corrections) smoothed (old+new)/2 | strong |
| `2C05` | `KNOCK_RETARD_2C05` | Knock retard counts subtracted from 2C00 (written D9E8 in g5, cleared by 71.4) / Current knock retard subtracted from advance 2C00 in d888 (0..2C4F) | strong |
| `2C06` | `KNOCK_RETARD_PREV_2C06` | Previous-cycle knock retard for increase detection (d9e8) | confirmed |
| `2C07` | `KNOCK_SEVERITY_SUM_2C07` | 16-bit sum of knock retard at significant knock events inside window 2C20; >= CAL 84A1 switches to low-octane map | strong |
| `2C09` | `SPARK_ADVANCE_MAX_CALC_2C09` | Upper advance limit computed by CCEA | strong |
| `2C0A` | `SPARK_ADVANCE_MAX_2C0A` | Copy of 2C09 used by D888 as upper clamp | strong |
| `2C0B` | `SPARK_CORR_COOLANT_2C0B` | Coolant-temperature advance correction (0x2B neutral) | strong |
| `2C0C` | `SPARK_CORR_EGR_2C0C` | Additive advance from maps 87EC/8872 when 2CC0-2CC3 > 8491 (EGR candidate) | working |
| `2C0D` | `SPARK_CORR_ALTREF_2C0D` | Rpm-dependent spark correction (0x80 neutral) active only while NE1 is selected (6E.0) | working |
| `2C0E` | `SPARK_RETARD_SHIFT_2C0E` | Retard during 58.4 window (torque reduction), decays 84A6 | working |
| `2C0F` | `SPARK_CORR_IDLE_SPEED_2C0F` | Idle speed feedback advance correction (0x80 neutral) | strong |
| `2C10` | `SPARK_RETARD_FUELCUT_RECOVERY_2C10` | Retard step after fuel cut ends, decays | working |
| `2C11` | `SPARK_RETARD_ACCEL_2C11` | Acceleration (tip-in) retard from tables 8500..851E | strong |
| `2C12` | `SPARK_IDLE_BASE_2C12` | Idle base advance from tables 84CC/84D9/84E6/84F3 vs rpm | strong |
| `2C13` | `SPARK_MAP_BASE_2C13` | Main base advance from map 8644/8718 | strong |
| `2C14` | `SPARK_CORR_AFTERSTART_2C14` | After-start advance (84A7/84A8) while 2C1F>0 | strong |
| `2C15` | `SPARK_RETARD_IAT_2C15` | Intake-air-temperature retard (table 8583) | working |
| `2C16` | `SPARK_STEP_ADV_SW1_2C16` | Advance step after switch 53.5 turned on | strong |
| `2C17` | `SPARK_STEP_RET_SW1_2C17` | Retard step after switch 53.5 turned off | strong |
| `2C18` | `SPARK_STEP_ADV_SW2_2C18` | Advance step after switch 53.4 on | strong |
| `2C19` | `SPARK_STEP_RET_SW2_2C19` | Retard step after switch 53.4 off | strong |
| `2C1A` | `SPARK_STEP_ADV_SW3_2C1A` | Advance step after switch 53.1 on | strong |
| `2C1B` | `SPARK_STEP_RET_SW3_2C1B` | Retard step after switch 53.1 off | strong |
| `2C1C` | `TIME_SINCE_IDLE_EXIT_2C1C` | Loaded 8487 while throttle closed (57.7), counts down after opening | strong |
| `2C1D` | `SURGE_RETARD_GAIN_2C1D` | Tip-in surge retard gain (8486 when triggered, decays) | working |
| `2C1E` | `ACCEL_RETARD_COUNTER_2C1E` | Event counter for acceleration retard (848A, decremented per event A) | strong |
| `2C1F` | `AFTERSTART_TIMER_2C1F` | After-start advance timer (84A9 during cranking) | strong |
| `2C20` | `KNOCK_SEVERITY_WINDOW_2C20` | Window counter (CAL 849F) restarted on each significant knock event, decremented by db22; 0 clears 2C07 | strong |
| `2C21` | `OCTANE_MAP_REVERT_TIMER_2C21` | Countdown (CAL 84A3) while $49.7 set; expiry reverts low-octane map flag $71.3 | strong |
| `2C22` | `IDLE_ENTRY_TIMER_2C22` | Timer since entering closed throttle (84BA) | strong |
| `2C23` | `SW1_STEP_COUNTER_2C23` | 0x80-centred step counter for switch 53.5 spark steps | strong |
| `2C24` | `SW2_STEP_COUNTER_2C24` | 0x80-centred step counter for switch 53.4 | strong |
| `2C25` | `SW3_STEP_COUNTER_2C25` | 0x80-centred step counter for switch 53.1 | strong |
| `2C29` | `SPARK_RETARD_SURGE_2C29` | Delayed tip-in surge retard selected from 2C2A..2C30 | working |
| `2C2A` | `SURGE_RETARD_DELAYLINE_2C2A` | 7-byte delay line 2C2A..2C30 of surge retard values | working |
| `2C31` | `SURGE_RETARD_MAX_2C31` | Limit from table 8544 vs rpm | strong |
| `2C32` | `ENGINE_ACCEL_AVG_2C32` | Average of last 3/6 period decreases (acceleration) | strong |
| `2C33` | `ENGINE_ACCEL_FILTERED_2C33` | Lag-filtered 2C32 (gain 8484) | strong |
| `2C34` | `ENGINE_PERIOD_DELTA_HISTORY_2C34` |  |  |
| `2C3A` | `IGN_STATE_2C3A` | Ignition state machine: FF fixed reference spark at event B, 0 dwell scheduled from A, 01/04/05/08 early-spark states, 12/13/14/16/17 late-spark (from event B) states | strong |
| `2C3B` | `SPARK_DELAY_FROM_A_2C3B` | Delay from crank event A (60 deg before B) to spark (us) = F9/2 + (0x49-2C02)*F9/512 - latency | confirmed |
| `2C3D` | `SPARK_DELAY_FROM_B_2C3D` | Delay from crank event B to spark (us) = ((0x49-2C02)*F9>>8)>>1 - latency 2C41*4 | confirmed |
| `2C3F` | `DWELL_TIME_2C3F` | Coil dwell time in timer ticks (dwell start = spark time - 2C3F) | strong |
| `2C41` | `SPARK_LATENCY_COMP_2C41` | Rpm-dependent time offset (table 8560) subtracted from spark delay | working |
| `2C42` | `DWELL_BASE_BATTERY_2C42` | Battery-voltage based dwell (table 8E53) | strong |
| `2C44` | `SPARK_TIME_ABS_2C44` | Absolute TCNT time of next spark (PA7 rising edge) | strong |
| `2C46` | `IGN_KNOCK_TIMER_2C46` | Reloaded 8E1E at each event A, counted down in slow task; 0 = engine stopped / Multiplier of F9 for knock window delay after spark; 0 disables the window (init CAL 8E1E, also written cc8e/d43d) | strong |
| `2C47` | `IGN_FIXED_SPARK_COUNT_2C47` | Remaining sparks at fixed reference timing after start/resync (8E1B) | strong |
| `2C48` | `SHIFT_RETARD_WINDOW_2C48` | Window timer (84A4) for 58.4 retard | working |
| `2C49` | `KNOCK_WINDOW_COUNT_2C49` | Knock pulse count read from $1075 at reference edge for the knock window (FF on overflow) | strong |
| `2C4A` | `KNOCK_NOISE_COUNT_2C4A` | Pulse count read from $1075 at spark for the noise window (FF on overflow) | strong |
| `2C4B` | `KNOCK_RETARD_HOLD_TIMER_2C4B` | 16-bit knock retard step-back timer, RTI decremented / 16-bit hold timer before retard recovery (reload CAL 8492*4, decremented in d40b) | strong |
| `2C4D` | `KNOCK_MAXRETARD_HOLD_TIMER_2C4D` | 16-bit knock timer (init 8492*4), RTI decremented / 16-bit timer reloaded while retard < max; when 0 at max retard further knock reduces retard | strong |
| `2C4F` | `KNOCK_RETARD_MAX_2C4F` | Max knock retard vs rpm (table 8528) / Max knock retard vs rpm = TBL 8528 (d3fe) | strong |
| `2C50` | `KNOCK_THRESHOLD_2C50` | Knock comparator level for knock window = TBL 856E[rpm]*2C51/4 + CAL 849E | strong |
| `2C51` | `KNOCK_NOISE_REF_2C51` | Background noise reference level tracked up/down by d9a1 (limits CAL 8496..8495) | strong |
| `2C52` | `SPI_LEVEL_OUT_2C52` | Byte sent by db9f over SPI (inverted level: ~2C50 or ~2C51, FF at init) | confirmed |
| `2C54` | `SPARK_EDGE_TIME_2C54` | TOC1 compare time of the PA7 rising (spark) edge, reference for dwell start and knock window | strong |
| `2C56` | `IAC_DUTY_ONTIME_2C56` | ISC valve on-time in TCNT ticks per 0x800-tick TOC5 period (eaf1, PA3/OC5 = 3Q candidate) / IAC valve on-time per 0x800-tick PWM period (written at e27e by idle control, consumed by OC5 ISR EAF1) | confirmed |
| `2C58` | `ISC_FLOW_REQUEST_2C58` | Final ISC air request before linearisation (<= CAL 8A72) | strong |
| `2C5A` | `ISC_AIR_OFFSET_2C5A` | Coolant-dependent air subtracted from ISC request (TBL 8AEE/8AFE), e.g. bypass/air-valve flow | working |
| `2C5C` | `ISC_IAT_FACTOR_2C5C` | IAT-dependent flow factor (TBL 8E3B), applied as (2C5C+0x80)/256 | strong |
| `2C5D` | `ISC_RPM_ADDER_2C5D` | Ramped additive ISC term (x16) limited by TBL 8B83[rpm] (e2d9) | working |
| `2C5E` | `ISC_FLOW_WITH_DASHPOT_2C5E` | ISC flow after transient compensation plus dashpot 2C91*8 | strong |
| `2C60` | `ISC_FLOW_SUM_2C60` | Sum of base flow 2C71, after-start 2C7A/2C7B, load adder 2C80, integrator 2C9A minus 0x400 and 2C96*8 | strong |
| `2C62` | `ISC_FLOW_PER_REV_COMP_2C62` | Per-rev ISC flow after transient (manifold filling) compensation | working |
| `2C64` | `ISC_FLOW_PER_REV_LATCH_2C64` | Copy of 2C66 latched per engine event (e346) | confirmed |
| `2C66` | `ISC_FLOW_PER_REV_2C66` | ISC flow 2C60 scaled by engine period E9 (x1.8) | working |
| `2C68` | `ISC_FLOW_PER_REV_FILT_2C68` | Filtered 2C66 (LIB_FILTER16, CAL 8A69) | working |
| `2C6A` | `ISC_FLOW_PER_REV_FILT_LATCH_2C6A` | Copy of 2C68 latched per engine event (e346) | confirmed |
| `2C6C` | `ISC_FLOW_TRANSIENT_2C6C` | 2C66 - 2C68 (positive part) | working |
| `2C6E` | `ISC_TRANSIENT_GAIN_2C6E` | Transient compensation gain (0..CAL 8A68) from 2C6F between CAL 8A66..8A67 | working |
| `2C6F` | `ISC_FLOW_TRANSIENT_RATE_2C6F` | 2C6C converted with rpm (x0x95) to per-time units | working |
| `2C71` | `ISC_BASE_FLOW_2C71` | Selected base ISC flow (dce7) | confirmed |
| `2C73` | `ISC_BASE_FLOW_A_2C73` | TBL 8B2E[coolant]*voltage factor (used when $58.7 and !$7A.7) | strong |
| `2C75` | `ISC_BASE_FLOW_B_2C75` | TBL 8B3E[coolant]*voltage factor (used when $58.6) | strong |
| `2C77` | `ISC_BASE_FLOW_C_2C77` | TBL 8B0E/8B1E[coolant]*factor; default base and fixed-mode flow | strong |
| `2C7A` | `ISC_AFTERSTART_ADDER_COOLANT_2C7A` | After-start ISC adder initialised from coolant, decayed by start-coolant table | strong |
| `2C7B` | `ISC_AFTERSTART_ADDER_IAT_2C7B` | After-start (hot restart) ISC adder initialised from IAT, decayed by start-IAT table | strong |
| `2C7C` | `ISC_LATCH_COPY_2C7C` | SEI-protected copy of 2C64 used by dd00 | confirmed |
| `2C7E` | `ISC_FILTER_STATE_2C7E` | SEI-protected copy of 2C6A, state for LIB_FILTER16 of 2C66 | confirmed |
| `2C80` | `ISC_LOAD_ADDER_TOTAL_2C80` | 2C81+2C85+2C83+2C84-2C87 saturated 0..FF | confirmed |
| `2C81` | `ISC_LOAD_ADDER_STEADY_2C81` | Steady load adder from MAP 88F6/89F6 indexed by load-input combination | confirmed |
| `2C82` | `ISC_LOAD_INDEX_PARTIAL_2C82` | Partial load-combination index (electrical-type bits) stored for debug/other use | confirmed |
| `2C83` | `ISC_ADDER_53_7_2C83` | Steady adder when $53.7 active (CAL 8A3E/8A3F/8A40) | confirmed |
| `2C84` | `ISC_ADDER_53_0_2C84` | Steady adder when $53.0 active (CAL 8A41..8A43, zero in this cal) | confirmed |
| `2C85` | `ISC_LOAD_KICK_SUM_2C85` | Saturated sum of transient load kicks 2C86,2C88..2C90 | confirmed |
| `2C86` | `ISC_KICK_7A7_ON_2C86` | Kick when $7A.7 turns on (CAL 8A16), decays CAL 8A34 | confirmed |
| `2C87` | `ISC_RAMPIN_7A7_ON_2C87` | Subtracted ramp-in when $7A.7 turns on (CAL 8A17..8A19), decays CAL 8A1D | confirmed |
| `2C88` | `ISC_KICK_7A7_OFF_2C88` | Kick when $7A.7 turns off (CAL 8A1A..8A1C), decays CAL 8A1E | confirmed |
| `2C89` | `ISC_KICK_53_5_ON_2C89` | Kick when $53.5 turns on (CAL 8A1F..8A24), decays CAL 8A35..8A37 | confirmed |
| `2C8A` | `ISC_KICK_53_5_OFF_2C8A` | Kick when $53.5 turns off (CAL 8A25..8A2A), decays CAL 8A2B..8A2D | confirmed |
| `2C8B` | `ISC_KICK_57_1_ON_2C8B` | Kick when $57.1 turns on (CAL 8A2E/8A2F), decays CAL 8A38 | confirmed |
| `2C8C` | `ISC_KICK_53_4_ON_2C8C` | Kick when $53.4 turns on (CAL 8A30), decays CAL 8A39 | confirmed |
| `2C8D` | `ISC_KICK_53_1_ON_2C8D` | Kick when $53.1 turns on (CAL 8A31), decays CAL 8A3A | confirmed |
| `2C8E` | `ISC_KICK_53_6_ON_2C8E` | Kick when $53.6 turns on (CAL 8A32), decays CAL 8A3B | confirmed |
| `2C8F` | `ISC_KICK_53_7_ON_2C8F` | Kick when $53.7 turns on (CAL 8A33), decays CAL 8A3C | confirmed |
| `2C90` | `ISC_KICK_58_6_ON_2C90` | Kick when $58.6 turns on = TBL 8A44[coolant $B1], decays CAL 8A3D | confirmed |
| `2C91` | `ISC_DASHPOT_2C91` | Dashpot (throttle-follower) ISC term, peak-held from 2C92 and decayed by e593; read also by bb8a/bcdf | strong |
| `2C92` | `ISC_DASHPOT_TARGET_2C92` | 2C95 * (TPS $D2 - learned closed $D6 - deadband 2C93)/(CAL 8A62-2C93), 0 at idle or TPS fault $7E.2 | strong |
| `2C93` | `ISC_DASHPOT_TPS_DEADBAND_2C93` | TBL 8B6E[rpm] TPS deadband for dashpot | strong |
| `2C94` | `ISC_DASHPOT_GAIN_RPM_2C94` | TBL 8B75[rpm] dashpot gain | confirmed |
| `2C95` | `ISC_DASHPOT_GAIN_2C95` | TBL 8AD4[coolant]*gain (2C94 or CAL 8A61)*2 | confirmed |
| `2C96` | `ISC_IDLE_ENTRY_REDUCTION_2C96` | Reduction (x8) preset CAL 8A6A/8A6B on idle entry, decayed by e5c6 | working |
| `2C97` | `ISC_OVERSPEED_REDUCTION_2C97` | Accumulated reduction (x8) when rpm above target in learn-ready idle (e5d7), folded into learning | working |
| `2C98` | `ISC_OVERSPEED_STEP_TIMER_2C98` | Interval counter for 2C97 steps (CAL 8A74) | confirmed |
| `2C99` | `ISC_OVERSPEED_STEP_2C99` | Step = TBL 8B91[rpm-target]*(2C5C+0x80)>>8 | confirmed |
| `2C9A` | `ISC_FB_INTEGRATOR_2C9A` | Idle-speed feedback integrator (neutral 0x400, max CAL 8A6F*8, floor 2C9E); relaxes to CAL 8A70 by 8A6D when feedback off | strong |
| `2C9E` | `ISC_FB_FLOOR_2C9E` | Integrator floor TBL 8AB4[coolant]>>5 | confirmed |
| `2CA0` | `ISC_LEARNED_FLOW_COPY_2CA0` | External-RAM copy of learned value $1C | confirmed |
| `2CA4` | `ISC_LEARN_SUM_2CA4` | Sum of integrator samples for adaptation | confirmed |
| `2CA6` | `ISC_MEAN_ABS_ERROR_2CA6` | Mean \|rpm - target\| over CAL 8A5E samples | confirmed |
| `2CA8` | `ISC_ABS_ERROR_SUM_2CA8` | Accumulated \|rpm - target\| | confirmed |
| `2CAA` | `IDLE_TARGET_RPM_2CAA` | 16-bit idle target engine speed in ENGINE_SPEED_DE units (written ea1f, read a8b5) / Idle target speed (filtered, written EAA7), compared with DE / Filtered target idle speed (rpm units, read also by a8bc/d04f) | strong |
| `2CAC` | `IDLE_TARGET_RPM_RAW_2CAC` | Unfiltered target = max(load minimum, coolant target)*8 / Selected coolant-dependent idle target (table value << 3, 1 rpm/bit assumed) | confirmed |
| `2CAE` | `ISC_TARGET_MIN_LOADS_2CAE` | Minimum target/8 from load inputs (ea1f) | confirmed |
| `2CAF` | `IDLE_TARGET_A_2CAF` | TBL 8B56[coolant] target/8 (used when $58.7 without $7A.7) / Idle target from TBL 8B56 | confirmed |
| `2CB0` | `IDLE_TARGET_B_2CB0` | TBL 8B5E[coolant] target/8 (used when $58.6) / Idle target from TBL 8B5E | confirmed |
| `2CB1` | `IDLE_TARGET_DEFAULT_2CB1` | TBL 8B4E[coolant] target/8 (default) / Idle target from TBL 8B4E | confirmed |
| `2CB2` | `IDLE_RPM_THRESHOLD_2CB2` | Idle target rpm (2CAA>>5) + coolant offset (TBL 8B66), 31.25 rpm/count; written e9fd; flags 43.01/42.01 / Target rpm/32 + TBL 8B66/4 (e9fd), used by a465/a8c4 | confirmed |
| `2CB4` | `ISC_LEARN_DELAY_2CB4` | Countdown (CAL 8A59) of consecutive learn-permitted calls; 0 enables learning | confirmed |
| `2CB5` | `IDLE_HOLD_TIMER_2CB5` | Counter reloaded CAL 8A6E when not off-idle (ead0); nonzero blocks feedback permit when rpm above target / Countdown reloaded while idle-state bit $74.4 set | working |
| `2CB6` | `ISC_LEARN_SAMPLE_CNT_2CB6` | Learning sample counter (CAL 8A60) | confirmed |
| `2CB7` | `ISC_ERROR_AVG_CNT_2CB7` | Error averaging counter (CAL 8A5E) | confirmed |
| `2CBA` | `ISC_NEAR_TARGET_TIMER_2CBA` | Countdown while $76.1 set (CAL 8A78); gates transient path when CAL 8A7D != 0 | confirmed |
| `2CBB` | `COOLANT_TEMP_FOR_CTRL_2CBB` | COOLANT_TEMP_B1, or CAL 8E11 (0x90) when coolant sensor faulty / Coolant temperature index (B1, or fail-safe CAL 8E11 on sensor fault $7F.0), axis of all ISC coolant tables / Copy of COOLANT_TEMP_B1 (or default CAL 8E11 on ECT fault) used by idle tables | strong |
| `2CBC` | `IAC_PWM_LAST_EDGE_2CBC` | TOC5 period reference time for the ISC PWM (eaf1) / TCNT time of last IAC PWM falling edge (period base) | confirmed |
| `2CBE` | `IAC_DITHER_INDEX_2CBE` | 0..7 index into TBL_IAC_DITHER_EAE1 | confirmed |
| `2CBF` | `EGR_TRANSIENT_HOLD_2CBF` | 0x80 neutral; set to 0x80+8C6A on tip-in / 0x80-8C6B on tip-out, decays by 1 per 4.1 ms | strong |
| `2CC0` | `EGR_POS_2CC0` | EGR valve position sensor (ADC_RESULT_BUF_3 high byte; 0x10 if variant $5E.1; 0xFF on range fault) | strong |
| `2CC1` | `EGR_ZERO_SUM_2CC1` | u16 accumulator for EGR zero-position learning | confirmed |
| `2CC3` | `EGR_ZERO_POS_2CC3` | Learned closed position of EGR valve (mean of 61 samples after start, default 0x24) | strong |
| `2CC4` | `EGR_ZERO_SAMPLE_CNT_2CC4` | Remaining samples of zero-position learning (0x3D at start) | confirmed |
| `2CC5` | `EGR_POS_SNAPSHOT_2CC5` | Position snapshot taken when stuck suspicion is raised | strong |
| `2CC6` | `EGR_TRANSIENT_FACTOR_2CC6` | EGR multiplier 0x80 normal / 0x40 tip-in / 0x00 tip-out | strong |
| `2CC7` | `EGR_COOLANT_FACTOR_2CC7` | EGR multiplier vs coolant (0..0x80) | strong |
| `2CC8` | `EGR_MAP_2CC8` | EGR target lift from map 8C6E/8CF4 (0 when outside enable conditions) | strong |
| `2CC9` | `EGR_TARGET_POS_2CC9` | EGR target position (zero + lift, saturated 0xFF) | strong |
| `2CCA` | `EGR_POS_ERROR_2CCA` | \|EGR_POS - EGR_TARGET_POS\| | confirmed |
| `2CCB` | `EGR_DUTY_2CCB` | EGR servo duty 0..25000 (=100%) before scaling to PWDTY1/2 | strong |
| `2CCD` | `EGR_STUCK_TIMER_2CCD` | Countdown (32.8 ms) for persistent position error | strong |
| `2CCE` | `PURGE_DUTY_RAW_2CCE` | Purge duty before clamp (0..FF) | strong |
| `2CCF` | `PURGE_DUTY_2CCF` | Final purge duty (0..FF = 0..100%) | strong |
| `2CD0` | `PURGE_ON_STEPS_2CD0` | Purge on-steps out of 25 for RTI soft PWM | strong |
| `2CD1` | `PURGE_PWM_STEP_2CD1` | Purge soft-PWM step counter 0..24 | confirmed |
| `2CD2` | `PURGE_BARO_FACTOR_2CD2` | Purge altitude factor (0x80 = x1.0) | strong |
| `2CD3` | `PURGE_RAMP_2CD3` | Purge ramp-in factor 0..FF (FF = not applied) | strong |
| `2CD4` | `PURGE_REDUCTION_2CD4` | Purge reduction when O2 correction is near its limits (0 = none) | strong |
| `2CD5` | `PURGE_START_DELAY_2CD5` | Purge start delay after leaving long idle (65 ms units) | strong |
| `2CD6` | `PURGE_RAMP_HOLD_2CD6` | Ramp hold counter after enable | working |
| `2CD7` | `PURGE_HOLDOFF_2CD7` | Purge hold-off (262 ms units) reloaded while idle state $74.4 clear | working |
| `2CD8` | `VRIS_OVERRIDE_TIMER_2CD8` | Window in which the VRIS low-nibble state is suppressed ($4F.1 and !$52.4) | working |
| `2CD9` | `VRIS_MAP_VALUE_2CD9` | Raw value from TBL 8D8D | strong |
| `2CDA` | `AC_TIPIN_CUT_2CDA` | A/C cut timer after tip-in in gear | strong |
| `2CDB` | `AC_LAUNCH_WINDOW_2CDB` | Window after leaving idle (32.8 ms units) | strong |
| `2CDC` | `AC_LAUNCH_CUT_2CDC` | A/C launch cut timer | strong |
| `2CDD` | `AC_OVERHEAT_CUT_2CDD` | A/C cut timer while fan temperature high | strong |
| `2CDE` | `AC_OVERHEAT_REARM_2CDE` | Re-arm delay after overheat cut | strong |
| `2CDF` | `AC_RELAY_ON_DELAY_2CDF` | Remaining on-delay before A/C relay closes | strong |
| `2CE0` | `AC_RELAY_OFF_DELAY_2CE0` | Remaining hold time of A/C relay after request ends (0 = relay off) | strong |
| `2CE1` | `AC_AFTERSTART_INHIBIT_2CE1` | A/C inhibit after cranking | strong |
| `2CE2` | `AC_LOAD_CUT_2CE2` | A/C cut while special switch condition ($53.5 + load switches) | working |
| `2CE3` | `PRC_TIMER_2CE3` | Fuel pressure regulator control timer after start (~2 s units) | strong |
| `2CE4` | `AC_ON_DELAY_SEL_2CE4` | Selected A/C on-delay calibration | strong |
| `2CE5` | `AC_OFF_DELAY_SEL_2CE5` | Selected A/C off-delay calibration | strong |
| `2CE9` | `FAN1_ON_DELAY_2CE9` | Fan1 on-delay counter | strong |
| `2CEA` | `FAN1_HOLD_2CEA` | Fan1 hold counter (nonzero = request active/holding) | strong |
| `2CEB` | `FAN2_ON_DELAY_2CEB` | Fan2 on-delay counter | strong |
| `2CEC` | `FAN2_HOLD_2CEC` | Fan2 hold counter | strong |
| `2CED` | `FAN3_ON_DELAY_2CED` | Fan3 on-delay counter | strong |
| `2CEE` | `FAN3_HOLD_2CEE` | Fan3 hold counter | strong |
| `2CEF` | `DTC_STORE_MASK_TIMER_2CEF` | Main-loop countdown (0x7A) after reset during which sensor DTCs are not stored | strong |
| `2CF0` | `DIAG_LAMP_TIMER_2CF0` | Lamp-check/pause timer (65 ms): >0x1E lamps on, 1..0x1E lamps off, 0 = normal | strong |
| `2CF1` | `CODE_FLASH_INDEX_2CF1` | Index 0..23 of the DTC currently being flashed | confirmed |
| `2CF2` | `CODE_FLASH_TENS_2CF2` | Remaining tens pulses of current code | confirmed |
| `2CF3` | `CODE_FLASH_ONES_2CF3` | Remaining ones pulses of current code | confirmed |
| `2CF4` | `CODE_FLASH_TIMER_2CF4` | Delay until next MIL edge (65 ms units) | confirmed |
| `2CF5` | `SELFTEST_RESET_MARKER_2CF5` | A5 if reset found AA55 pattern in 0x0000-0x001F (reset requested by self-test routine) / A5 when retained RAM $00-$1F passed the complement check at reset (written 8ECB) | strong |
| `2CF6` | `FACTORY_TEST_MODE_2CF6` | A5/5A special test mode set by f9bd; A5 disables PWM and several slot tasks, uses raw pots for ignition output / 0xA5 = special test mode (entered by f9bd) inhibits sequential injection; 0x5A other test mode / 0xA5 = factory/EOL test mode (ADC values replace spark advance, knock level, ISC duty), 0x5A = other test mode; written by f9bd / A5 = factory output test mode active, 5A = IAT-grounded sub-mode (BARO default), else normal | strong |
| `2CF7` | `ROM_RAM_TEST_REQ_2CF7` | A5 = ROM checksum / RAM test requested | strong |
| `2CF8` | `FACTORY_TEST_ENTRY_CNT_2CF8` | Debounce counter (8) for factory test entry | confirmed |
| `2CF9` | `VSS_PULSE_AGE_2CF9` | RTI-tick age since last VSS pulse (debounce reference) | strong |
| `2CFA` | `ENGINE_EVENT_A_AGE_COUNTER_2CFA` | RTI-tick age since last A event; >=24 (98 ms) => period FFFF | confirmed |
| `2CFB` | `ENGINE_EVENT_B_AGE_COUNTER_2CFB` | RTI-tick age since last B event | confirmed |
