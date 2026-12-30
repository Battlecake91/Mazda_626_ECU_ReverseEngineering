import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.nio.file.*;
import java.io.*;
// Usage: ApplyNames.java [tsv-directory]  (default: ../symbols next to this script)
// TSV: addr \t kind(func|label) \t name \t comment(optional, plate for func / EOL for label) \t confidence(optional)
public class ApplyNames extends GhidraScript {
  public void run() throws Exception {
    String[] args = getScriptArgs();
    File dir = args.length > 0 ? new File(args[0]) : new File(getSourceFile().getParentFile().getParentFile().getFile(false), "symbols");
    File[] files = dir.listFiles((d, n) -> n.endsWith(".tsv"));
    java.util.Arrays.sort(files);
    int ok = 0, bad = 0;
    for (File f : files) for (String line : Files.readAllLines(f.toPath())) {
      if (line.isBlank() || line.startsWith("#")) continue;
      String[] p = line.split("\t", -1);
      try {
        Address a = toAddr(Long.parseLong(p[0].replace("0x","").trim(), 16));
        String kind = p[1].trim(), name = p[2].trim();
        String cmt = p.length > 3 ? p[3].trim() : "";
        String conf = p.length > 4 ? p[4].trim() : "";
        if (!conf.isEmpty()) cmt = cmt.isEmpty() ? "[" + conf + "]" : cmt + " [" + conf + "]";
        if (kind.equals("func")) {
          Function fn = getFunctionAt(a);
          if (fn == null) { if (getInstructionAt(a) == null) disassemble(a); fn = createFunction(a, null); }
          if (fn != null && !name.isEmpty()) fn.setName(name, SourceType.USER_DEFINED);
          if (!cmt.isEmpty()) setPlateComment(a, cmt);
        } else {
          if (!name.isEmpty()) {
            Symbol s = getSymbolAt(a);
            if (s != null && s.getSource() != SourceType.DEFAULT && !s.getName().equals(name)) {
              Symbol ns = createLabel(a, name, true);
            } else createLabel(a, name, true);
          }
          if (!cmt.isEmpty()) setEOLComment(a, cmt);
        }
        ok++;
      } catch (Exception e) { bad++; println("FAIL " + f.getName() + ": " + line + " : " + e); }
    }
    println("applied " + ok + " failed " + bad);
  }
}
