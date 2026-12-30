import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import java.nio.file.*;
public class DisasmAt extends GhidraScript {
  java.io.File here(String n) { return new java.io.File(getSourceFile().getParentFile().getFile(false), n); }
  public void run() throws Exception {
    for (String line : Files.readAllLines(here("code_entries.txt").toPath())) {
      line=line.trim(); if (line.isEmpty()||line.startsWith("#")) continue;
      String[] p=line.split("\\s+",3);
      Address a=toAddr(Long.parseLong(p[0],16));
      if (getInstructionAt(a)==null) disassemble(a);
      if (p[1].equals("func") && getFunctionAt(a)==null) createFunction(a,null);
      if (p.length>2 && getPlateComment(a)==null) setPlateComment(a,p[2]);
    }
    analyzeChanges(currentProgram);
  }
}
