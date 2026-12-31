# 02 - Startup, Scheduler and Interrupts

> Working documentation. Static firmware analysis.

## Time base

| Item | Value | Evidence | Conf. |
|---|---|---|---|
| E clock | 2 MHz (8 MHz crystal) | hardware | confirmed |
| RTI | 4.096 ms | PACTL RTR = 0; a "2 s" flag fires every 488 RTI ticks = 1.999 s | confirmed |
| TCNT | 2 us / tick | Same pulse value is written to HC11 output compares and to the IC7 PTM (clock E/4 = 2 us); `E9 = 2 x capture delta` gives rpm thresholds of exactly 2000..5500 rpm in 500 rpm steps, rev limit 7500 rpm, idle 670 rpm. The prescaler register itself was not identified on this custom chip (the standard TMSK2 PR write happens after the 64-cycle window) | strong |
| Main-loop slice | 8.192 ms | fixed task list runs when TCNT bits 15..12 change | strong |

## Reset sequence (`RESET_ENTRY 0x8E5E`)

1. `LDS #$2EFF` (stack in external SRAM), `INIT_1` (all register setup, see chapter 1), watchdog strobe.
2. Clear internal RAM `0x0020-0x01FF` and external SRAM `0x2C00-0x2FFF` (strobing the watchdog every 512 bytes).
3. If every word in `0x0000-0x001F` holds `AA55`, set `SELFTEST_RESET_MARKER_2CF5 = A5` (the factory self-test writes
   this pattern before it jumps to RESET).
4. `CHECK_KEEP_ALIVE_RAM_96A4`: each keep-alive value at an odd address `0x03..0x19` must have its complement at the
   even address below it, `$1C/$1A` is a 16-bit pair with limits, and `$0000` must be `0x5AA5`. Any failure
   re-initialises **all** learned values to their calibration defaults and rewrites the magic.
5. Init routines: ADC/mux scan, engine state, TPS, injection, ignition, idle, purge, EGR, A/C, actuator circuit test
   (only with TEN grounded). Then `MAIN_LOOP_START 0x8EFD`.

There is no separate warm-start path: a "warm" start is simply one where the keep-alive check passes.

### Keep-alive RAM layout

| Addr (value / complement) | Content |
|---|---|
| `0000/0001` | magic `5AA5` |
| `0003/0002` | learned closed-throttle TPS (`KAM_TPS_CLOSED_LEARNED_0003`) |
| `0005/0004` | TPS learning step state |
| `0007/0006`, `0009/0008` | O2 adaptive correction / airflow reference, bank B/D/F |
| `000B/000A`, `000D/000C` | O2 adaptive correction / airflow reference, bank A/C/E |
| `000F/000E` | persistent flags (bit0 = idle adaptation done once) |
| `0011/0010` | TPS learned flag |
| `0013/0012` | O2 learning valid flags (bit7 / bit6 per bank) |
| `0015/0014`, `0017/0016`, `0019/0018` | stored DTCs from `$7C`, `$7E`, `$82` |
| `001C/001A` (16 bit) | idle air adaptation (`KAM_ISC_LEARNED_FLOW_1C`, limits `0x1D2..0x28B`) |

## Watchdog and self-protection

- **External watchdog:** PIA PB7 is toggled by `KICK_WATCHDOG_IF_MAIN_LOOP_ALIVE_9983` from the ADC scan in the RTI
  ISR, but only if the main loop has cleared its alive counter `$8F` within the last 12 calls (~98 ms). A hung main
  loop therefore stops the strobe even though interrupts still run.
- **Internal COP:** `SERVICE_COP_AND_VERIFY_REGS_955A` runs every main-loop pass: writes `55/AA` to COPRST and
  re-checks OPTION, INIT, `$1058`, OPT2, CONFIG and the `$1070/$1071` bytes. A mismatch ends in `BNE *` until the COP
  (1.05 s) resets the chip. It also re-asserts TCTL1/TCTL2 safe values.
- **Unused vectors** point to `DEFAULT_ISR_TRAP 0x9724` (`BRA *`).

## Main loop (`0x8EFD`)

Every pass:

1. Reset SP, clear the alive counter, COP service and register check, keep-alive check.
2. **Engine-event tasks** (flags set by the crank ISR, cleared with interrupts masked):

| Flag | Released | Tasks |
|---|---|---|
| `TASK_FLAGS_39.2` | crank edge, falling type | ignition mode select, start dwell, surge retard, idle-speed spark feedback, shift retard, accel retard, fuel-cut recovery retard, advance limit, advance target (`cd2c`) |
| `TASK_FLAGS_39.1` | crank edge, rising type | running dwell |
| `TASK_FLAGS_39.7` | every 720 deg | decay of after-start enrichment, idle-entry reduction, cold accel gain, event enrichment |
| `TASK_FLAGS_39.6` | every 360 deg | rpm threshold flags 43-47 (only above 2500 rpm) |
| `TASK_FLAGS_39.5` | every 120 deg | engine speed `DE`, load flags, rpm flags 43-47 (below 2500 rpm) |
| `TASK_FLAGS_39.3` | every 120 deg | air charge `BF`, engine load `BD`, final pulse width `be1f` (not in test mode), accel/decel enrichment, total fuel correction `c143` |

3. `SYS_FLAGS_38` = rpm bands (bit0 >= 2000 ... bit7 >= 5500 rpm) from `E9`.
4. `DISPATCH_RTI_TIMED_TASKS_91EB` (called 6 times per pass, see below).
5. When TCNT[15:12] changed (every 8.192 ms): a fixed list of ~45 tasks (sensor processing, threshold flags, switch
   inputs, idle, injection schedulers, fuel state machine, purge, diagnosis storage ...), then one **slot** of the
   binary-weighted scheduler:

| Slot | Function | Period | Content (call list) |
|---|---|---|---|
| 0 | `90b3` | 16.4 ms | rpm/load/throttle flags, injection timing phase, spark latency, stall check, spark base map, idle spark base, surge limit, coolant/EGR/alt-ref spark corrections, idle air request + IAC duty (`dd00`), EGR target / stuck check / servo PWM, PIA PB5 output |
| 1 | `90fa` | 32.8 ms | rpm flags, load limit, load/TPS thresholds vs rpm, fuel-cut recovery pulse, async accel interval, warm-up and rpm enrichment, bank trims, PRC edge, O2 adaptive application (both banks), shift-retard window, knock retard limit, dashpot gain, VRIS, A/C relay, PRC solenoid, fan relays |
| 2 | `9141` | 65.5 ms | variant straps, idle rpm / airflow / load flags, idle mode and kick decay, dashpot decay, purge duty, factory test mode, spare outputs, MIL and monitor output |
| 3 | `916d` | 131 ms | engine-stop detection, fuel re-init on stall, crank-signal timeout, after-start enrichment init, EGR stuck timer |
| 4 | `917d` | 262 ms | temperature/baro/battery sensor processing + range checks, density correction, IAT/fan-temp/baro/speed flags, injector dead time, O2 learning gate, dwell vs battery, idle target / threshold, idle after-start adders, idle feedback + adaptation, overspeed reduction, purge ramp, A/C load cut |
| 5 | `91ba` | 524 ms | coolant flags, fuel-cut rpm vs coolant, rev limit, warm-up gains, start timing phase, cranking pulse width, start prime pulse, cold accel gain, IAT spark retard, idle IAT factor / base flow / target tables, EGR coolant factor |
| 6/7 | `91e2`/`91e3` | 1.05 / 2.1 s | empty (`RTS`) |
| 8 | `91e4` | 2.1 s | baro correction factor, purge baro factor |

Slot k is the number of trailing one-bits of the tick counter `SCHED_TICK_COUNTER_86`.

## RTI ISR (`0x9310`) and RTI-flag tasks

The RTI ISR masks itself, re-enables interrupts (nested), runs the ADC/mux scan, event-age counters, cranking
split-pulse service (`b792`), purge soft-PWM (`ed8a`) and knock timers (`d40b`), then sets task flags that
`DISPATCH_RTI_TIMED_TASKS_91EB` executes in the main loop:

| Flag | Period | Tasks |
|---|---|---|
| `3C.0` | 8.2 ms | O2 sensor read, rich/lean state, O2 switching activity |
| `3B.0` | 8.2 ms | idle timers, fuel delay counters, load-switch spark steps |
| `3B.1` | 16 ms | after-start spark correction, idle-entry timer |
| `3B.2` | 33 ms | A/C launch window |
| `3B.3` | 66 ms | after-start timer, purge start delay, diagnosis lamp timers |
| `3B.4` | 131 ms | O2 sensor diagnosis timers, knock severity window |
| `3B.5` | 262 ms | fuel / post-start delays, A/C cut timers, purge hold-off |
| `3B.6` | 524 ms | octane map revert, fuel-cut request |
| `3C.1` | 2 s | O2 response test, PRC timer, delay counters |

## Interrupt vectors

| Vector | Handler | Function | Conf. |
|---|---|---|---|
| `FFFE` RESET | `8E5E` | reset entry | confirmed |
| `FFEE` TIC1 | `9397` | crank edge: latency-corrected capture, sync/phase, period, ignition scheduling, injection dispatch, task flags. Highest priority (HPRIO) | confirmed |
| `FFEC` TIC2 | `9301` | cam edge: edge counting, crank-signal-missing detection | strong |
| `FFEA` TIC3 | `92F2` | vehicle speed pulse | strong |
| `FFE8` TOC1 | `92CE` | IGT: schedules spark (PA7 low) or next dwell + knock handling (PA7 high) | strong |
| `FFE0` TOC5 | `92BF` | IAC software PWM | strong |
| `FFDE` TOF | `9295` | vehicle-speed window (every 5 overflows) | strong |
| `FFF0` RTI | `9310` | see above | confirmed |
| `FFD2` custom | `92A1` | counts the second crank signal (NE2 candidate) while NE1 is selected | strong |
| `FFD4` custom | `92B0` | latches `$1031` bit1 into `$73.1` (knock window) | working |
| all others | `9724` | trap `BRA *` | confirmed |

TOC2/3/4 (injectors A/C/E) and the PTM have **no** interrupts: pulse ends are generated purely by hardware.
