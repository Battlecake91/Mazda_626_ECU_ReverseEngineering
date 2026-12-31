# 01 - Memory Map, Registers and I/O

> Working documentation. Static firmware analysis; connector assignments marked *candidate* still need a continuity check.

## CPU address map (as used by the firmware)

| Range | Content | Evidence |
|---|---|---|
| `0x0000-0x001F` | Keep-alive RAM (KAM), **not** cleared at reset. `$0000/01` = magic `0x5AA5`; pairs value/complement up to `$1C` | confirmed (reset clears from `$0020`, `CHECK_KEEP_ALIVE_RAM_96A4`) |
| `0x0020-0x01A0` | Internal RAM variables (cleared at reset up to `$01FF`). `$30-$35` = math library scratch | confirmed |
| `0x1000-0x107F` | MCU register block (`INIT = $01`) | confirmed |
| `0x2000-0x2007` | IC7 HD63B40 PTM (6840-type), selected by IC17 `/Y0` | confirmed |
| `0x2400-0x2403` | IC4 HD63B21 PIA, RS lines swapped: `2400` PRA/DDRA, `2401` PRB/DDRB, `2402` CRA, `2403` CRB | confirmed by init sequence |
| `0x2800` | IC3 74HC541 input buffer (read only) | confirmed |
| `0x2C00-0x2FFF` | IC10 SRAM window. Variables `0x2C00-0x2CFB`, stack top `0x2EFF` (`LDS #$2EFF`) | confirmed |
| `0x8000-0x8E5D` | Calibration data (scalars, tables, maps). Header: `0x8007-0x8009` build date `92 03 31` (BCD), `0x800A-0x800F` ASCII `KL05_C` | confirmed |
| `0x8E5E-0xFFBD` | Program code, gaps filled with `0x3F` (SWI) | confirmed |
| `0xFFBE-0xFFBF` | Unreferenced word `FA63` between code and vectors, most likely the checksum balance word (word sum `8000-FFFF` = `AA55`, confirmed) | strong |
| `0xFFC0-0xFFFF` | Interrupt vectors (see chapter 2) | confirmed |

Ghidra memory blocks used for the annotated project: `INT_RAM 0000-03FF`, `MCU_REGS 1000-107F` (volatile),
`IC7_PTM 2000-23FF` (volatile), `IC4_PIA 2400-27FF` (volatile), `IC3_INPUT 2800-2BFF` (read-only, volatile),
`RAM_EXT_IC10 2C00-2FFF`, `ROM_EXT_IC11 8000-FFFF` (R/X).

## MCU register block

The SC402617FN is a custom Denso/Motorola 68HC11 derivative. The standard HC11 timer, SPI, ADC control and
system registers sit at their usual offsets. `$1040-$107F` matches the MC68HC11P2/K4 family only partly.

| Register | Use in this firmware | Conf. |
|---|---|---|
| `$1000` PORTA | PA0 = IC3 (VSS), PA1 = IC2 (cam), PA2 = IC1 (crank), PA3 = OC5 (IAC), PA4/5/6 = OC4/3/2 (injectors A/C/E), PA7 = OC1 (IGT) | strong |
| `$1002`/`$1003` | Custom data port + DDR (`AE`/`FE`). Bits: 1 = "rpm < 500" output (fuel pump relay *candidate*), 4/5/6 = fan relays, 7 = crank signal select NE1 (1) / NE2 (0), 2/3 = spare (held off) | strong / working |
| `$1008`/`$1009` PORTD/DDRD | PD1 = MIL lamp, PD5 = latch strobe of the SPI knock-threshold device, PD3/PD4 = SPI | strong |
| `$100C`/`$100D` OC1M/OC1D | OC1 controls PA7 only; OC1D bit7 selects dwell start / spark edge | strong |
| `$100E` TCNT | Free-running timer, 2 us per tick | strong |
| `$1010-$1014` TIC1..3 | Crank, cam, vehicle-speed capture | confirmed |
| `$1016-$101E` TOC1..5 | IGT, injectors E/C/A, IAC | confirmed |
| `$1020`/`$1021` TCTL1/2 | OCx pin actions per pulse; capture edges toggled after each capture (both-edge capture) | confirmed |
| `$1022-$1025` TMSK1/TFLG1/TMSK2/TFLG2 | Interrupt enables. TMSK2 bits 1/2 enable the custom interrupts `FFD2`/`FFD4` | strong |
| `$1028-$102A` SPI | Master, E/2; sends one level byte to the knock threshold device | strong |
| `$1030` ADCTL | `0x50` = scan AN0-AN7, `0x07` = single conversion of AN7 (external mux output) | confirmed |
| `$1031`/`$1032` | Custom port + DDR: bit3 = TEN input (active low), bit1 = output used by the ignition / knock window logic | strong / working |
| `$1033`/`$1034` | Custom port + DDR: bit0 = EGR vent (PWM1 pin), bit1 = EGR vacuum (PWM2 pin), bit2 = purge (soft PWM), bit3 = monitor output (PWM3+4 pin), bits5-7 = IC13 TC4051 select | strong |
| `$1038`/`$1039`/`$103C`/`$103D`/`$103F` | OPT2=00, OPTION=A3 (ADC on, COP 1.05 s), HPRIO (TIC1 highest priority), INIT=01, CONFIG=04. Re-verified every loop, mismatch = deliberate hang -> COP reset | confirmed |
| `$103A` COPRST | Serviced every main-loop pass (`55`/`AA`) | confirmed |
| `$1040-$104E` | Custom 16-bit (10-bit left-justified) ADC results AN0..AN6 and mux result | strong |
| `$1050`/`$1051`/`$1052`/`$1054` | Custom capture/compare unit: `$1052` = TIC1 latency correction, `$1054` + `$1050` bits 2/3 = knock measurement window | working |
| `$1058` | Custom config, written `22`, verified every loop | open |
| `$1060-$106F` PWM | PWCLK=82 (ch3+4 concatenated 16 bit), PWPOL=39, PWSCAL=80. ch1/ch2 = 40 Hz EGR vent / vacuum solenoids, ch3+4 = 25 Hz diagnosis monitor output | strong |
| `$1070-$1079` | Written at init and verified every loop (`SCBDH/SCBDL` on P2). **No serial data is ever sent or received.** `$1073`/`$1075` are used by the knock code as pulse-counter control/count | strong |

## Complete I/O table

### Engine-position and speed inputs

| Signal | Pin / register | Firmware use | Conf. |
|---|---|---|---|
| Crank position (Ne) | PA2 / TIC1, both edges | One edge every 60 deg crank, 12 per cycle. ISR `0x9397` | strong |
| Cam / cylinder (G) | PA1 / TIC2, both edges | Level sampled on each crank edge, transitions define phase 0 / 6 | strong |
| Vehicle speed | PA0 / TIC3 | Rising edges counted, 1.5 ms glitch filter, summed over 3 TOF windows | strong |
| Second crank signal (NE2 candidate) | custom vector `FFD2` (TFLG2 bit1) | Counted while NE1 is selected; NE2 must deliver more than 15 pulses per 18 crank edges before `$1002.7` switches TIC1 to it | strong |

### Analog inputs (ADC AN0-AN6 direct, AN7 = IC13 TC4051 output X0-X7)

| Channel | RAM raw | Meaning | Conf. |
|---|---|---|---|
| AN0 | `92` | Airflow meter (connector 3D) | strong |
| AN1 | `94` | Throttle position sensor | strong |
| AN2 | `96` | Used only as a digital level (switch / coding input) | working |
| AN3 | `98` | EGR valve position sensor | strong |
| AN4 | `9A` | Read but never used | open |
| AN5 | `9C` | O2 sensor 2 | strong |
| AN6 | `9E` | O2 sensor 1 | strong |
| X0 | `A3` | Read but never used | open |
| X1 | `A5` | Window-checked 1.25..3.75 V, failure = DTC 05 (knock sensor / knock interface bias) | strong |
| X2 | `A7` | Barometric pressure (DTC 14) | strong |
| X3 / X7 | `A9` | Battery voltage (both select values land in the same buffer) | strong |
| X4 | `AB` | Coolant temperature (DTC 09) | strong |
| X5 | `AD` | Fan-control thermo sensor (DTC 69) | strong |
| X6 | `AF` | Intake air temperature (DTC 10) | strong |

### Digital inputs

| Input | Register / bit | Debounced into | Meaning | Conf. |
|---|---|---|---|---|
| TEN terminal | `$1031` bit3 (active low) | `55.7` | Self-test / diagnosis request | strong |
| Starter (STA) | PIA PA0 | `55.0` | Cranking | strong |
| Idle switch | PIA PA1 | `55.1` | Throttle closed | strong |
| 2-bit code | PIA PA2/PA3 | `58.3/.4/.5` | Transmission-related inputs (torque-reduction request *candidate*) | working |
| Actuator monitor | PIA PA4 | - | Read back during actuator circuit test | strong |
| Variant straps | PIA PA5/PA6/PA7 (pull-up/pull-down pairs) | `5E` | Assembly options (EGR/PRC fitted, fan logic ...) | strong |
| A/C switch | PIA PB6 (external B8) | `55.6`, `57.3` | A/C request | strong |
| 8 switch inputs | IC3 `$2800` | `MODE_FLAGS_53` | Load / range switches (P/N, PS, electrical loads, ...); individual bits open | working |

### Outputs

| Output | Register / bit | Polarity | Function | Connector | Conf. |
|---|---|---|---|---|---|
| Injector A / C / E | PA4 / PA5 / PA6 (OC4/3/2) | low = on | Sequential injection, IC700 SE074 | 3U/3W/3Y *candidate* | confirmed (firmware) |
| Injector B / D / F | IC7 PTM O1 / O2 / O3 | one-shot | Sequential injection, IC701 SE074 | 3V/3X/3Z *candidate* | confirmed (firmware) |
| IGT | PA7 (OC1) | low = dwell, rising edge = spark | Ignition | G or 3G | strong |
| IAC valve | PA3 (OC5) | low = on | Software PWM, 0x800-tick period | 3Q | strong (DTC 34) |
| MIL / code output | PORTD bit1 | high = on | Check-engine lamp, code flashing | F *candidate* | strong |
| Fuel pressure regulator solenoid | PIA PB4 | low = on | Hot-start vapour-lock prevention | 3M | strong (DTC 25) |
| Purge solenoid | `$1033` bit2 | low = on | 25-step soft PWM | 2O | strong (DTC 26) |
| EGR vacuum solenoid | `$1033` bit1 / PWM ch2 | duty | EGR position servo | 3O | strong (DTC 28) |
| EGR vent solenoid | `$1033` bit0 / PWM ch1 | duty | EGR position servo | 3P | strong (DTC 29) |
| VRIS 1 / VRIS 2 | PIA PB2 / PB3 | low = on | Variable intake | 3J / 3I (not fitted) | strong (DTC 41/46) |
| A/C relay | PIA PB0 | low = on | A/C compressor with cut timers | L | strong |
| Fan relay 1 / 2 / 3 | `$1002` bit5 / bit4 / bit6 | low / high / high = on | Cooling / condenser fans (bit4 = DTC 67) | 2P / 3L / 3N (assignment open) | strong |
| Fuel pump relay | `$1002` bit1 *candidate* | low when rpm >= 500 | ECU holds the relay once the engine runs (starter energises it while cranking) | 3T | working |
| Monitor output | `$1033` bit3 / PWM ch3+4 | duty | Diagnosis monitor (O2 / switch monitor) | diagnosis connector *candidate* | strong |
| PIA PB5 | `$2401` bit5 -> IC800:7 | low = on | Active during injection cut, cold engine or sensor faults (A/T signal *candidate*) | open | working |
| PIA PB1, `$1002` bits 2/3 | - | - | Held off (spare) | - | strong |
| External watchdog | PIA PB7 -> A20 | toggle | Strobed only while the main loop is alive | - | confirmed |
| Crank signal select | `$1002` bit7 | 1 = NE1, 0 = NE2 | NE1 while starting, below 500 rpm, on crank/sync faults or with TEN; NE2 once synchronised and verified (interpretation from PR #1) | - | strong |
| Knock threshold | SPI + PD5 latch | 8-bit level | Threshold / noise reference for knock interface | - | strong |
