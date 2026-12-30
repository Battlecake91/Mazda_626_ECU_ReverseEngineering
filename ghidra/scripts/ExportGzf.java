import ghidra.app.script.GhidraScript;
import ghidra.app.util.exporter.GzfExporter;
import java.io.File;
public class ExportGzf extends GhidraScript {
  public void run() throws Exception {
    File f = new File(getScriptArgs()[0]);
    end(true);
    GzfExporter ex = new GzfExporter();
    boolean ok = ex.export(f, currentProgram, null, monitor);
    start();
    println("gzf export " + ok + " -> " + f + " log: " + ex.getMessageLog());
  }
}
