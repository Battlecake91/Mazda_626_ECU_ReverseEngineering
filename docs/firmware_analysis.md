# Firmware Analysis Notes

> Working documentation. Not an official Mazda or Denso document. Confidence varies; measured project data has priority over generic internet pinouts.

The complete firmware analysis now lives in [`firmware/`](firmware/README.md):

| Topic | File |
|---|---|
| Overview, coverage, corrections | [`firmware/README.md`](firmware/README.md) |
| Memory map, registers, I/O table | [`firmware/01_memory_map_and_io.md`](firmware/01_memory_map_and_io.md) |
| Reset, watchdog, scheduler, ISRs | [`firmware/02_startup_scheduler_interrupts.md`](firmware/02_startup_scheduler_interrupts.md) |
| Sensors, load, crank/cam sync | [`firmware/03_sensors_and_engine_position.md`](firmware/03_sensors_and_engine_position.md) |
| Fuel injection | [`firmware/04_fuel_injection.md`](firmware/04_fuel_injection.md) |
| Ignition and knock | [`firmware/05_ignition_and_knock.md`](firmware/05_ignition_and_knock.md) |
| Idle speed control | [`firmware/06_idle_speed_control.md`](firmware/06_idle_speed_control.md) |
| O2 loop, purge, EGR, A/C, fans, PRC, VRIS | [`firmware/07_closed_loop_and_aux_outputs.md`](firmware/07_closed_loop_and_aux_outputs.md) |
| Fault codes, MIL, test modes, checksum | [`firmware/08_diagnostics_and_test_modes.md`](firmware/08_diagnostics_and_test_modes.md) |
| Calibration maps and values | [`firmware/09_calibration_catalogue.md`](firmware/09_calibration_catalogue.md) |
| RAM / register map | [`firmware/10_ram_map.md`](firmware/10_ram_map.md) |
| Function index | [`firmware/11_function_index.md`](firmware/11_function_index.md) |

## Earlier labels and what they turned out to be

| Earlier label | Now | Meaning |
|---|---|---|
| `DAT_0049` | `STATE_FLAGS_49` | Coolant band flag bits from table `80D7` (internal RAM, not a register) |
| `MEAS_ENABLE_FLAGS_67` | `ENGINE_FUEL_STATE_67` | One-hot engine/fuel state: 01 start, 02/08 fuel cut, 10 decel cut, 20/40 open loop, 80 closed loop |
| `DAT_0192` | `ASYNC_INJ_PW_FCUT_RECOVER_192` | Fuel-cut recovery async pulse base (rpm x coolant tables), scaled x32 |
| `DAT_019B` | `OUTPUT_INHIBIT_COUNTER_19B` | Timer that inhibits async pulses / accel enrichment after `58.7` falls |
| `DAT_8249` | `CAL_TIPIN_ASYNC_PW_8249` | Tip-in async pulse width (`0x1F` x 32 ticks = 1.98 ms) |

The example disassembly from earlier notes (`bf6f-bf7f`) is part of `ASYNC_INJ_TIPIN_PULSE` (`0xBF2B`, formerly `MAYBE_SCHEDULE_ALL_TIMED_OUTPUTS_SCALED`): the
asynchronous all-injector pulse that is issued when the throttle opens from idle.
