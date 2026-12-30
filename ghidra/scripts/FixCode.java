import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
public class FixCode extends GhidraScript {
  public void run() throws Exception {
    clearListing(toAddr(0xa0d6), toAddr(0xa0ee));
    disassemble(toAddr(0xa0d6));
    for (long a = 0xa0dd; a < 0xa0ef; a += 2) createWord(toAddr(a));
    analyzeChanges(currentProgram);
  }
}
