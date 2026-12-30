import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.nio.file.*;
public class AddTables extends GhidraScript {
  java.io.File here(String n) { return new java.io.File(getSourceFile().getParentFile().getFile(false), n); }
  // file lines: <tableaddr> <count> <stride> <ptroffset> <name> <func|code>
  public void run() throws Exception {
    Memory m = currentProgram.getMemory();
    FunctionManager fm = currentProgram.getFunctionManager();
    for (String line : Files.readAllLines(here("tables.txt").toPath())) {
      line = line.trim(); if (line.isEmpty() || line.startsWith("#")) continue;
      String[] p = line.split("\\s+");
      long base = Long.parseLong(p[0],16); int cnt = Integer.parseInt(p[1]); int stride = Integer.parseInt(p[2]); int off = Integer.parseInt(p[3]);
      String name = p[4]; boolean func = p[5].equals("func");
      Address ta = toAddr(base);
      if (getSymbolAt(ta) == null || getSymbolAt(ta).getSource() != SourceType.USER_DEFINED) createLabel(ta, name, true);
      for (int i = 0; i < cnt; i++) {
        Address pa = toAddr(base + (long)i*stride + off);
        clearListing(pa, pa.add(1));
        createWord(pa);
        int t = ((m.getByte(pa)&0xff)<<8)|(m.getByte(pa.add(1))&0xff);
        Address tgt = toAddr(t);
        currentProgram.getReferenceManager().addMemoryReference(pa, tgt, func ? RefType.COMPUTED_CALL : RefType.COMPUTED_JUMP, SourceType.USER_DEFINED, 0);
        if (getInstructionAt(tgt) == null) disassemble(tgt);
        if (func && fm.getFunctionAt(tgt) == null) createFunction(tgt, null);
        String c = name + "[" + i + "]";
        String pc = getPlateComment(tgt);
        if (pc == null) setPlateComment(tgt, "Target of " + c); else if (!pc.contains(c)) setPlateComment(tgt, pc + "\nTarget of " + c);
      }
    }
    analyzeChanges(currentProgram);
  }
}
