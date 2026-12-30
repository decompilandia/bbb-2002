import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
public class DecompileAll extends GhidraScript {
  public void run() throws Exception {
    DecompInterface di = new DecompInterface(); di.openProgram(currentProgram);
    PrintWriter out = new PrintWriter(new FileWriter("/home/hatch/workspace/bbb-2002/ghidra-out/decompiled.c"));
    FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
    int n=0;
    while(it.hasNext()){
      Function f = it.next();
      DecompileResults r = di.decompileFunction(f, 60, monitor);
      out.println("// ==== " + f.getName() + " @ " + f.getEntryPoint() + " size=" + f.getBody().getNumAddresses());
      if(r != null && r.getDecompiledFunction() != null) out.println(r.getDecompiledFunction().getC());
      else out.println("// decompile failed");
      n++;
    }
    out.close(); println("functions: "+n);
  }
}
