import ghidra.app.script.GhidraScript;
import ghidra.program.model.mem.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.nio.file.*;
public class Setup extends GhidraScript {
  java.io.File here(String n) { return new java.io.File(getSourceFile().getParentFile().getFile(false), n); }
  Address a(long x){ return toAddr(x); }
  void blk(String n,long s,long len,boolean w,boolean vol) throws Exception {
    MemoryBlock b = currentProgram.getMemory().createUninitializedBlock(n, a(s), len, false);
    b.setRead(true); b.setWrite(w); b.setExecute(false); b.setVolatile(vol);
  }
  public void run() throws Exception {
    Memory m = currentProgram.getMemory();
    MemoryBlock rom = m.getBlock(a(0x8000));
    rom.setName("ROM_EXT_IC11"); rom.setWrite(false); rom.setExecute(true); rom.setRead(true);
    blk("INT_RAM", 0x0000, 0x400, true, false);
    blk("MCU_REGS", 0x1000, 0x80, true, true);
    blk("IC7_PTM", 0x2000, 0x400, true, true);
    blk("IC4_PIA", 0x2400, 0x400, true, true);
    blk("IC3_INPUT", 0x2800, 0x400, false, true);
    blk("RAM_EXT_IC10", 0x2C00, 0x400, true, false);
    SymbolTable st = currentProgram.getSymbolTable();
    Listing l = currentProgram.getListing();
    for (String line : Files.readAllLines(here("user_labels.txt").toPath())) {
      String[] p = line.split(" ", 4);
      try {
        if (p[0].equals("SYM")) { st.createLabel(a(Long.parseLong(p[1],16)), p[2], SourceType.USER_DEFINED); }
        else if (p[0].equals("CMT")) { String[] q=line.split(" ",4); l.setComment(a(Long.parseLong(q[2],16)), CommentType.valueOf(q[1]), q[3].replace(" | ","\n")); }
      } catch (Exception e) { println("skip " + line + " : " + e); }
    }
    for (long v = 0xFFC0; v <= 0xFFFE; v += 2) {
      Address va = a(v);
      createWord(va);
      int t = ((m.getByte(va)&0xff)<<8)|(m.getByte(va.add(1))&0xff);
      Address ta = a(t);
      currentProgram.getReferenceManager().addMemoryReference(va, ta, RefType.DATA, SourceType.USER_DEFINED, 0);
      addEntryPoint(ta);
    }
  }
}
