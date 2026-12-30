import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
public class Functions extends GhidraScript {
  String[] vn = {"RSV_FFC0","RSV_FFC2","RSV_FFC4","RSV_FFC6","RSV_FFC8","RSV_FFCA","RSV_FFCC","RSV_FFCE","RSV_FFD0","VEC_FFD2","VEC_FFD4","SCI","SPI","PAI_EDGE","PA_OVF","TOF","TOC5","TOC4","TOC3","TOC2","TOC1","TIC3","TIC2","TIC1","RTI","IRQ","XIRQ","SWI","ILLOP","COP","CMF","RESET"};
  public void run() throws Exception {
    Memory m = currentProgram.getMemory();
    FunctionManager fm = currentProgram.getFunctionManager();
    for (int i = 0; i < 32; i++) {
      Address va = toAddr(0xFFC0 + 2*i);
      int t = ((m.getByte(va)&0xff)<<8)|(m.getByte(va.add(1))&0xff);
      Address ta = toAddr(t);
      disassemble(ta);
      Function f = fm.getFunctionAt(ta);
      if (f == null) f = createFunction(ta, null);
      String pc = getPlateComment(ta);
      String add = "Vector " + vn[i] + " @" + va;
      if (pc == null) setPlateComment(ta, add); else if (!pc.contains(add)) setPlateComment(ta, pc + "\n" + add);
    }
    for (int round = 0; round < 20; round++) {
      int created = 0;
      InstructionIterator it = currentProgram.getListing().getInstructions(true);
      java.util.Set<Address> targets = new java.util.TreeSet<>();
      while (it.hasNext()) {
        Instruction ins = it.next();
        if (ins.getFlowType().isCall()) for (Address t : ins.getFlows()) targets.add(t);
      }
      for (Address t : targets) {
        if (!m.getBlock(t).isExecute()) continue;
        if (getInstructionAt(t) == null) disassemble(t);
        if (fm.getFunctionAt(t) == null && fm.getFunctionContaining(t) == null || fm.getFunctionAt(t)==null && getInstructionAt(t)!=null && fm.getFunctionContaining(t)!=null && !fm.getFunctionContaining(t).getEntryPoint().equals(t)) {
          if (createFunction(t, null) != null) created++;
        }
      }
      println("round " + round + " created " + created);
      if (created == 0) break;
    }
    analyzeChanges(currentProgram);
  }
}
