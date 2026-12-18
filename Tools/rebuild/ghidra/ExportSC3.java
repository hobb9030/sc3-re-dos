// Export the analysis tables the rebuild needs from a Ghidra project of SC3.EXE.
//
//   analyzeHeadless <project dir> <project name> -process SC3.EXE -noanalysis -readOnly \
//       -scriptPath Tools/rebuild/ghidra -postScript ExportSC3.java <out dir>
//
// Writes (addresses and names only, no code or data bytes):
//   functions.csv  entry, name, calling convention, body ranges, thunk flag, prototype
//   flowrefs.csv   every call/jump reference: instruction address, target, type, instruction length
//   data.csv       data labels with a non-default name: address, name, source, type, length
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import java.io.*;

public class ExportSC3 extends GhidraScript {
    private static String q(String s) {
        if (s.contains(",") || s.contains("\"") || s.contains("\n"))
            return "\"" + s.replace("\"", "\"\"") + "\"";
        return s;
    }

    @Override
    public void run() throws Exception {
        String out = getScriptArgs().length > 0 ? getScriptArgs()[0] : ".";
        Listing lst = currentProgram.getListing();
        try (PrintWriter w = new PrintWriter(new FileWriter(out + "/functions.csv"))) {
            w.println("entry,name,cc,ranges,thunk,signature");
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                StringBuilder r = new StringBuilder();
                for (AddressRange ar : f.getBody()) {
                    if (r.length() > 0) r.append(' ');
                    r.append(String.format("%x-%x", ar.getMinAddress().getOffset(), ar.getMaxAddress().getOffset()));
                }
                w.println(String.format("%x", f.getEntryPoint().getOffset()) + "," + q(f.getName()) + ","
                    + q(f.getCallingConventionName()) + "," + r + "," + (f.isThunk() ? "1" : "0") + ","
                    + q(f.getSignature().getPrototypeString()));
            }
        }
        try (PrintWriter w = new PrintWriter(new FileWriter(out + "/flowrefs.csv"))) {
            w.println("from,to,type,len");
            InstructionIterator it = lst.getInstructions(true);
            while (it.hasNext()) {
                Instruction ins = it.next();
                for (Reference ref : ins.getReferencesFrom()) {
                    RefType t = ref.getReferenceType();
                    if (t.isFlow() && ref.getToAddress().isMemoryAddress())
                        w.printf("%x,%x,%s,%d%n", ins.getAddress().getOffset(), ref.getToAddress().getOffset(),
                            t.getName(), ins.getLength());
                }
            }
        }
        try (PrintWriter w = new PrintWriter(new FileWriter(out + "/data.csv"))) {
            w.println("addr,name,source,type,len");
            DataIterator di = lst.getDefinedData(true);
            while (di.hasNext()) {
                Data dt = di.next();
                Symbol s = dt.getPrimarySymbol();
                if (s == null || s.getSource() == SourceType.DEFAULT)
                    continue;
                w.println(String.format("%x", dt.getAddress().getOffset()) + "," + q(s.getName()) + ","
                    + s.getSource() + "," + q(dt.getDataType().getDisplayName()) + "," + dt.getLength());
            }
        }
        println("ExportSC3: done");
    }
}
