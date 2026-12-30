# Ghidra HC11 Firmware Setup

> Working documentation. Not an official Mazda or Denso document. Confidence varies; measured project data has priority over generic internet pinouts.


## Processor / Language Module

The firmware analysis is done in Ghidra (tested with 12.2) using the third-party SLEIGH module **`ghidra-hc11-lang`**
(ZIP `ghidra-hc11-lang-main`, based on the Ghidra HCS08/HCS12 specs and the M68HC11 Reference Manual Rev. 6.1).

- Language ID: `HC-11:BE:16:default`, version 2.0.
- Install: copy the module to `<ghidra>/Ghidra/Processors/HC11` so that `HC11/data/languages/HC11.slaspec` exists. Ghidra compiles the `.sla` on first use, or you can run `support/sleigh -l HC11.slaspec` in that folder.

The fully annotated program, symbol files and rebuild scripts are described in [`firmware/ghidra_project.md`](firmware/ghidra_project.md).

## Suggested Import Settings

| Setting | Value / Recommendation |
|---|---|
| CPU family | Motorola 68HC11 / HC11-compatible language module |
| ROM binary base | `0x8000` |
| ROM block size | 32 KiB for `27C256` |
| Reset vector check | Confirmed: dump offset `0x7FFE` = `8E 5E`, reset entry `0x8E5E` |
| Endianness | Big-endian for HC11-style vectors/opcodes |
| External peripherals | Mark as volatile, non-executable |
| External RAM | Mark read/write, non-executable, non-volatile |
| ROM | Mark read/execute, not writeable |

## Recommended Memory Blocks

| Block | Start | End | Access |
|---|---:|---:|---|
| `INT_RAM` (keep-alive `0000-001F`) | `0x0000` | `0x03FF` | R/W (firmware uses `0000-01A0`) |
| `MCU_REGS` | `0x1000` | `0x107F` | R/W, volatile (`INIT = $01`) |
| `IC7_TIMER_BASE` | `0x2000` | `0x23FF` | R/W, volatile |
| `IC4_PIA_BASE` | `0x2400` | `0x27FF` | R/W, volatile |
| `IC3_INPUT_PORT` | `0x2800` | `0x2BFF` | R, volatile |
| `RAM_EXT` | `0x2C00` | `0x2FFF` | R/W |
| `UNUSED_DECODER_SPACE` | `0x3000` | `0x3FFF` | unmapped / placeholder only |
| `ROM_EXT` | `0x8000` | `0xFFFF` | R/X |

## Labeling Practice

- Rename meaningful functions, but do not over-label everything too early.
- Keep generated `SUB_xxxx` names until call context or behavior is reasonably clear.
- For hardware register accesses, create labels before function names become too speculative.
- `0x2401 Bit7` should be annotated as IC4 Port B Bit7 / IC4 Pin17 / external A20 candidate, not CRA/CA1.

## Known Firmware Symbols / Candidates

| Symbol / Address | Current Interpretation |
|---|---|
| `DAT_0049` | Internal RAM/register flag byte seen in `BRCLR` context. |
| `MEAS_ENABLE_FLAGS_67` | Internal flag byte; bit `0x10` observed in measurement-enable logic. |
| `DAT_0192` | Internal RAM variable used near measurement/control logic. |
| `DAT_019B` | Internal RAM variable used near branch/condition logic. |
| `DAT_8249` | ROM constant / table byte observed as `0x1F`. |
| `0x2401 Bit7` | IC4 Port B Bit7 candidate, external A20 path. |

## Example Hardware Labels

```c
#define IC7_TIMER_BASE        0x2000
#define IC4_PIA_BASE          0x2400
#define IC3_INPUT_PORT        0x2800
#define RAM_EXT_BASE          0x2C00
#define ROM_EXT_BASE          0x8000
```
