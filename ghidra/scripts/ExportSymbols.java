import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
// Writes TSV: addr, type, name, plate/eol comment — for docs generation and re-import
public class ExportSymbols extends GhidraScript {
  public void run() throws Exception {
    PrintWriter w = new PrintWriter(new FileWriter(getScriptArgs()[0]));
    Listing l = currentProgram.getListing();
    SymbolIterator it = currentProgram.getSymbolTable().getAllSymbols(true);
    while (it.hasNext()) {
      Symbol s = it.next();
      if (s.getSource() != SourceType.USER_DEFINED || !s.isPrimary()) continue;
      String t = s.getSymbolType() == SymbolType.FUNCTION ? "func" : "label";
      String c = t.equals("func") ? l.getComment(CommentType.PLATE, s.getAddress()) : l.getComment(CommentType.EOL, s.getAddress());
      w.println(s.getAddress() + "\t" + t + "\t" + s.getName() + "\t" + (c == null ? "" : c.replace("\n", " ").replace("\t", " ")));
    }
    w.close();
  }
}
