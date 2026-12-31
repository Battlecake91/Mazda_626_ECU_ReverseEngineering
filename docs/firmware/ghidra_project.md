# Using the Annotated Ghidra Project

## Requirements

- Ghidra 12.2 or newer.
- The HC11 SLEIGH module `ghidra-hc11-lang` (language ID `HC-11:BE:16:default`, version 2.0). Install it by copying
  the module folder to `<ghidra>/Ghidra/Processors/HC11` so that `.../HC11/data/languages/HC11.slaspec` exists. Ghidra
  compiles the `.sla` on first use, or you can compile it manually with `support/sleigh -l HC11.slaspec` in that folder.

## Option A: import the annotated program

`ghidra/KL05_ECU_079753-1815_annotated.gzf` is a Ghidra archive of the fully annotated program:
- memory blocks as in chapter 1;
- all functions, labels and comments;
- computed jump tables resolved.

To load it: **File -> Import File** -> select the `.gzf` -> it opens as a normal program in your project.

## Option B: apply the symbols to your own project

`ghidra/symbols/*.tsv` are tab-separated files with these columns:

```text
address <TAB> func|label <TAB> name <TAB> comment <TAB> confidence
```

Apply them with the script `ghidra/scripts/ApplyNames.java`:
1. Put the script into a script directory.
2. Run it with the TSV directory as its argument.
3. It renames or creates functions (plate comment) and labels (EOL comment).

The files are applied in name order, so later files win:
- `00_lib.tsv`: library routines, watchdog, scheduler;
- `01_regs.tsv`: MCU register names;
- `10_merged.tsv`: all subsystem names;
- `20_manual.tsv`: manually verified overrides;
- `30_calibration.tsv`: calibration catalogue.

`ghidra/symbols/all_symbols.tsv` is the final export of every user-defined primary symbol (address, type, name, comment).

## Rebuilding from scratch (headless)

The scripts in `ghidra/scripts/` reproduce the annotated program from the raw binary. This was verified: a rebuild gives the same 285 functions and 1487 symbols as the shipped `.gzf`.

```sh
analyzeHeadless <projdir> KL05 -import firmware/ECU_079753-1815.bin \
  -loader BinaryLoader -loader-baseAddr 0x8000 -processor "HC-11:BE:16:default" \
  -scriptPath ghidra/scripts -preScript Setup.java -postScript Functions.java
analyzeHeadless <projdir> KL05 -process -scriptPath ghidra/scripts \
  -postScript AddTables.java -postScript DisasmAt.java -postScript FixCode.java \
  -postScript Functions.java -postScript ApplyNames.java ghidra/symbols \
  -postScript Export.java <outdir>
```

| Script | Purpose |
|---|---|
| `Setup.java` | Memory blocks, the original project labels and comments (`user_labels.txt`), vector entry points |
| `Functions.java` | Vector functions plus iterative call-target discovery |
| `AddTables.java` | Scheduler slot table `90A1` and jump table `F947` (`tables.txt`) |
| `DisasmAt.java` | Code reached only through computed returns (`code_entries.txt`) |
| `FixCode.java` | The `A0D6` shift chain and the `A0DD` reciprocal table |
| `ApplyNames.java` | Applies `ghidra/symbols/[0-3]*.tsv` (default: `../symbols` next to the script) |
| `Export.java` | Writes `listing.txt`, `decompiled.c`, `functions.txt` and `stats.txt` to `<outdir>` |
| `ExportSymbols.java` / `ExportGzf.java` | Write `all_symbols.tsv` / the `.gzf` archive |
| `gen_docs.py` | Regenerates `docs/firmware/10_ram_map.md` and `11_function_index.md` from `all_symbols.tsv` + `functions.txt` (plain Python) |

The input text files are read from the script directory. Do not run `ApplyNames.java` with `all_symbols.tsv` in the
same directory as the numbered files, or it is applied twice; that is harmless, but slower.

## Plain-text outputs (no Ghidra needed)

- `ghidra/KL05_annotated_listing.txt`: the complete annotated disassembly.
- `ghidra/KL05_decompiled.c`: Ghidra pseudo-C for all 285 functions. It is the decompiler's reconstruction, not original source. Verify details in the listing.
