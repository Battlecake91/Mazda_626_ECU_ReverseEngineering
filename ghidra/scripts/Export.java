import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.mem.*;
import java.io.*;
public class Export extends GhidraScript {
  public void run() throws Exception {
    String[] a = getScriptArgs(); String out = (a.length > 0 ? a[0] : System.getProperty("java.io.tmpdir")) + "/";
    Listing l = currentProgram.getListing();
    Memory m = currentProgram.getMemory();
    FunctionManager fm = currentProgram.getFunctionManager();
    // listing
    PrintWriter w = new PrintWriter(new FileWriter(out + "listing.txt"));
    long code=0, data=0, undef=0, fill=0;
    AddressSet rom = new AddressSet(toAddr(0x8000), toAddr(0xFFFF));
    CodeUnitIterator ci = l.getCodeUnits(rom, true);
    Address undefStart = null; int undefLen = 0; StringBuilder ub = new StringBuilder();
    while (ci.hasNext()) {
      CodeUnit cu = ci.next();
      Address ad = cu.getAddress();
      boolean isUndef = (cu instanceof Data) && !((Data)cu).isDefined();
      if (isUndef) {
        int b = m.getByte(ad) & 0xff;
        if (b == 0x3f) fill++; else undef++;
        if (undefStart == null) { undefStart = ad; undefLen = 0; ub.setLength(0);} 
        undefLen++; if (undefLen <= 32) ub.append(String.format("%02X ", b));
        continue;
      }
      if (undefStart != null) { w.println(String.format("%s  ?? undefined x%d : %s%s", undefStart, undefLen, ub, undefLen>32?"...":"")); undefStart = null; }
      Function f = fm.getFunctionAt(ad);
      if (f != null) {
        w.println(); w.println("; ================= FUNCTION " + f.getName() + " @" + ad);
        String pc = cu.getComment(CommentType.PLATE); if (pc != null) w.println("; " + pc.replace("\n","\n; "));
      }
      for (Symbol s : currentProgram.getSymbolTable().getSymbols(ad)) if (f == null || !s.getName().equals(f.getName())) w.println(s.getName() + ":");
      String pre = cu.getComment(CommentType.PRE); if (pre != null) w.println("    ; " + pre.replace("\n","\n    ; "));
      StringBuilder bytes = new StringBuilder();
      try { for (byte b : cu.getBytes()) bytes.append(String.format("%02X", b&0xff)); } catch (Exception e) {}
      String text = cu.toString();
      if (cu instanceof Instruction) {
        code += cu.getLength();
        Instruction ins = (Instruction) cu;
        StringBuilder refs = new StringBuilder();
        for (Reference r : ins.getReferencesFrom()) {
          Symbol s = currentProgram.getSymbolTable().getPrimarySymbol(r.getToAddress());
          if (s != null && !text.contains(s.getName())) refs.append(" ->").append(s.getName());
        }
        text = text + refs;
      } else data += cu.getLength();
      String eol = cu.getComment(CommentType.EOL);
      w.println(String.format("  %s  %-10s %-40s%s", ad, bytes.length()>10?bytes.substring(0,10)+"+":bytes, text, eol!=null?" ; "+eol.replace("\n"," | "):""));
    }
    if (undefStart != null) w.println(String.format("%s  ?? undefined x%d : %s", undefStart, undefLen, ub));
    w.close();
    PrintWriter s = new PrintWriter(new FileWriter(out + "stats.txt"));
    s.println("code " + code + " data " + data + " undefined_nonfill " + undef + " fill3F " + fill);
    s.println("functions " + fm.getFunctionCount());
    s.close();
    // functions + call graph
    PrintWriter fw = new PrintWriter(new FileWriter(out + "functions.txt"));
    for (Function f : fm.getFunctions(true)) {
      StringBuilder cr = new StringBuilder(), ce = new StringBuilder();
      for (Function c : f.getCallingFunctions(monitor)) cr.append(c.getName()).append(",");
      for (Function c : f.getCalledFunctions(monitor)) ce.append(c.getName()).append(",");
      fw.println(f.getEntryPoint() + "\t" + f.getName() + "\tsize=" + f.getBody().getNumAddresses() + "\tcallers=" + cr + "\tcallees=" + ce);
    }
    fw.close();
    // decompile
    DecompInterface di = new DecompInterface();
    di.openProgram(currentProgram);
    PrintWriter dw = new PrintWriter(new FileWriter(out + "decompiled.c"));
    for (Function f : fm.getFunctions(true)) {
      DecompileResults r = di.decompileFunction(f, 60, monitor);
      dw.println("// ===== " + f.getName() + " @ " + f.getEntryPoint());
      if (r.decompileCompleted()) dw.println(r.getDecompiledFunction().getC()); else dw.println("// decompile failed: " + r.getErrorMessage());
    }
    dw.close();
  }
}
