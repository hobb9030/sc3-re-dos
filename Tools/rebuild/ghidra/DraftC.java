// Ghidra's decompilation of a range of SC3.EXE as a first draft for src/, with our names.
//
//   analyzeHeadless <project dir> <project name> -process SC3.EXE -noanalysis -readOnly \
//       -scriptPath Tools/rebuild/ghidra -postScript DraftC.java <names.csv> <out.c> <start> <end> \
//       <protos.tsv> <missed,...|-> <infer.tsv>
//
// Before decompiling, the names of src/names.csv are applied (functions, data labels), and a
// function is created at every address of the comma-separated hex list <missed> (functions
// Ghidra missed, from find_missed.py). Every function then gets Watcom's register convention
// as custom storage (arguments in EAX, EDX, EBX, ECX, the rest on the stack, result in EAX);
// the number and names of the arguments come from <protos.tsv> (name, 1 if void, argument names
// - the prototypes of src/), else from Ghidra, else from the registers the function reads before
// writing them:
// the project names it "watcomreg", a compiler spec that a stock Ghidra does not have, so
// without this the decompiler sees no arguments. A prototype model "__watcall" is added to the
// program as a specification extension (arguments EAX EDX EBX ECX then the stack, result EAX,
// every other register preserved by the callee - so no "extraout_ECX" after calls), and every
// function gets it with dynamic storage; the widths and signs of the arguments and the result
// come from the C prototype in src/ (<protos.tsv>: name, void, names, result class, argument
// classes) or else from the callers (<infer.tsv> of protos_infer.py: address, result class,
// classes of EAX EDX EBX ECX). Classes: s8 u8 8 s16 u16 16 32 p. If the extension cannot be
// added, the custom storage of before is used. The project is opened read-only, nothing is
// saved.
// <out.c> gets the functions whose entry is in [start, end), in address order.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.pcode.Varnode;
import ghidra.program.database.SpecExtension;
import java.io.*;
import java.util.*;

public class DraftC extends GhidraScript {
    private static List<String> csvLine(String line) {
        List<String> out = new ArrayList<>();
        StringBuilder cur = new StringBuilder();
        boolean q = false;
        for (int i = 0; i < line.length(); i++) {
            char c = line.charAt(i);
            if (q) {
                if (c == '"' && i + 1 < line.length() && line.charAt(i + 1) == '"') { cur.append('"'); i++; }
                else if (c == '"') q = false;
                else cur.append(c);
            } else if (c == '"') q = true;
            else if (c == ',') { out.add(cur.toString()); cur.setLength(0); }
            else cur.append(c);
        }
        out.add(cur.toString());
        return out;
    }

    private Address addr(long a) {
        return currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(a);
    }

    /** Arguments of every function in EAX, EDX, EBX, ECX and then on the stack; result in EAX. */
    /** How many of EAX, EDX, EBX, ECX the function reads before writing (Watcom assigns them in order). */
    private int regArgs(Function fn) {
        String[] names = {"EAX", "EDX", "EBX", "ECX"};
        Set<String> written = new HashSet<>(), pushed = new HashSet<>();
        int used = 0;
        Instruction ins = currentProgram.getListing().getInstructionAt(fn.getEntryPoint());
        for (int k = 0; ins != null && k < 60; k++) {
            String m = ins.getMnemonicString().toUpperCase();
            if (m.equals("PUSH") && ins.getNumOperands() == 1 && ins.getRegister(0) != null)
                pushed.add(ins.getRegister(0).getBaseRegister().getName());
            else if (!m.equals("POP")) {
                boolean selfClear = (m.equals("XOR") || m.equals("SUB")) && ins.getNumOperands() == 2
                    && ins.getRegister(0) != null && ins.getRegister(0).equals(ins.getRegister(1));
                if (!selfClear)
                    for (Object o : ins.getInputObjects())
                        if (o instanceof Register) {
                            String r = ((Register) o).getBaseRegister().getName();
                            for (int i = 0; i < 4; i++)
                                if (names[i].equals(r) && !written.contains(r) && !pushed.contains(r))
                                    used = Math.max(used, i + 1);
                        }
                for (Object o : ins.getResultObjects())
                    if (o instanceof Register)
                        written.add(((Register) o).getBaseRegister().getName());
            }
            if (m.startsWith("CALL") || m.startsWith("RET") || m.startsWith("J"))
                break;
            ins = ins.getNext();
        }
        return used;
    }

    private static final String WATCALL =
        "<prototype name=\"__watcall\" extrapop=\"unknown\" stackshift=\"4\">"
        + "<input>"
        + "<pentry minsize=\"1\" maxsize=\"4\"><register name=\"EAX\"/></pentry>"
        + "<pentry minsize=\"1\" maxsize=\"4\"><register name=\"EDX\"/></pentry>"
        + "<pentry minsize=\"1\" maxsize=\"4\"><register name=\"EBX\"/></pentry>"
        + "<pentry minsize=\"1\" maxsize=\"4\"><register name=\"ECX\"/></pentry>"
        + "<pentry minsize=\"1\" maxsize=\"500\" align=\"4\"><addr offset=\"4\" space=\"stack\"/></pentry>"
        + "</input>"
        + "<output><pentry minsize=\"1\" maxsize=\"4\"><register name=\"EAX\"/></pentry></output>"
        + "<unaffected><register name=\"EBX\"/><register name=\"ECX\"/><register name=\"EDX\"/>"
        + "<register name=\"ESI\"/><register name=\"EDI\"/><register name=\"EBP\"/>"
        + "<register name=\"ESP\"/></unaffected>"
        + "</prototype>";

    private boolean addWatcall() {
        try {
            new SpecExtension(currentProgram).addReplaceCompilerSpecExtension(WATCALL, monitor);
            return currentProgram.getCompilerSpec().getCallingConvention("__watcall") != null;
        } catch (Exception e) {
            println("watcall extension: " + e.getMessage());
            return false;
        }
    }

    private static DataType byClass(String c, DataType dflt) {
        if (c == null) return dflt;
        switch (c) {
            case "s8": return SignedCharDataType.dataType;
            case "u8": return UnsignedCharDataType.dataType;
            case "8": return Undefined1DataType.dataType;
            case "s16": return ShortDataType.dataType;
            case "u16": return UnsignedShortDataType.dataType;
            case "16": return Undefined2DataType.dataType;
            case "32": return Undefined4DataType.dataType;
            case "p": return PointerDataType.dataType;
            default: return dflt;
        }
    }

    private static String at(String[] a, int i) {
        return a != null && i < a.length && !a[i].isEmpty() ? a[i] : null;
    }

    private void watcomDynamic(FunctionManager fm, String protoFile, String inferFile) throws IOException {
        Program p = currentProgram;
        Map<String, String[]> protos = new HashMap<>();
        try (BufferedReader r = new BufferedReader(new FileReader(protoFile))) {
            String line;
            while ((line = r.readLine()) != null) {
                String[] f = line.split("\t", -1);
                protos.put(f[0], f);
            }
        }
        Map<Long, String[]> inf = new HashMap<>();
        if (inferFile != null)
            try (BufferedReader r = new BufferedReader(new FileReader(inferFile))) {
                String line;
                while ((line = r.readLine()) != null) {
                    String[] f = line.split("\t", -1);
                    inf.put(Long.parseLong(f[0], 16), f);
                }
            }
        int done = 0;
        for (Function fn : fm.getFunctions(true)) {
            if (fn.isThunk() || fn.isExternal())
                continue;
            String cc = fn.getCallingConventionName();
            if (cc != null && (cc.contains("cdecl") || cc.contains("stdcall")))
                continue;
            try {
                String[] pr = protos.get(fn.getName());
                String[] in = inf.get(fn.getEntryPoint().getOffset());
                String[] pnames = null, pcls = null, icls = null;
                if (pr != null) {
                    pnames = pr[2].isEmpty() ? new String[0] : pr[2].split(",");
                    if (pr.length > 4) pcls = pr[4].split(",", -1);
                }
                if (in != null) icls = in[2].split(",", -1);
                Parameter[] old = fn.getParameters();
                int n = pnames != null ? pnames.length : old.length > 0 ? old.length : regArgs(fn);
                List<Variable> ps = new ArrayList<>();
                for (int i = 0; i < n; i++) {
                    DataType dt = byClass(at(pcls, i), byClass(i < 4 ? at(icls, i) : null, Undefined4DataType.dataType));
                    String pn = pnames != null ? pnames[i] : i < old.length ? old[i].getName() : "param_" + (i + 1);
                    ps.add(new ParameterImpl(pn, dt, p));
                }
                ReturnParameterImpl ret;
                boolean isVoid = pr != null ? pr[1].equals("1") : in != null && "-".equals(in[1]);
                if (isVoid)
                    ret = new ReturnParameterImpl(VoidDataType.dataType, p);
                else {
                    String rc = pr != null && pr.length > 3 && !pr[3].isEmpty() ? pr[3] : in != null ? in[1] : null;
                    ret = new ReturnParameterImpl(byClass(rc, Undefined4DataType.dataType), p);
                }
                fn.updateFunction("__watcall", ret, ps, Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS,
                    true, SourceType.USER_DEFINED);
                done++;
            } catch (Exception e) {
                println("watcall " + fn.getName() + ": " + e.getMessage());
            }
        }
        println("watcall set on " + done + " functions");
    }

    private void watcom(FunctionManager fm, String protoFile) throws IOException {
        Program p = currentProgram;
        String[] names = {"EAX", "EDX", "EBX", "ECX"};
        Map<String, String[]> protos = new HashMap<>();
        try (BufferedReader r = new BufferedReader(new FileReader(protoFile))) {
            String line;
            while ((line = r.readLine()) != null) {
                String[] f = line.split("\t", -1);
                protos.put(f[0], f);
            }
        }
        for (Function fn : fm.getFunctions(true)) {
            if (fn.isThunk() || fn.isExternal())
                continue;
            String cc = fn.getCallingConventionName();
            if (cc != null && (cc.contains("cdecl") || cc.contains("stdcall")))
                continue;
            try {
                List<Variable> ps = new ArrayList<>();
                Parameter[] old = fn.getParameters();
                String[] pr = protos.get(fn.getName());
                String[] pnames = null;
                if (pr != null)
                    pnames = pr[2].isEmpty() ? new String[0] : pr[2].split(",");
                int n = pnames != null ? pnames.length : old.length > 0 ? old.length : regArgs(fn);
                for (int i = 0; i < n; i++) {
                    DataType dt = i < old.length ? old[i].getDataType() : Undefined4DataType.dataType;
                    if (dt.getLength() != 4)
                        dt = Undefined4DataType.dataType;
                    String pn = pnames != null ? pnames[i] : i < old.length ? old[i].getName() : "param_" + (i + 1);
                    VariableStorage vs = i < 4
                        ? new VariableStorage(p, p.getRegister(names[i]))
                        : new VariableStorage(p, 4 + 4 * (i - 4), 4);
                    ps.add(new ParameterImpl(pn, dt, vs, p));
                }
                DataType rt = fn.getReturnType();
                if (pr != null && pr[1].equals("0") && (rt instanceof VoidDataType || rt.getLength() <= 0))
                    rt = Undefined4DataType.dataType;
                ReturnParameterImpl ret;
                if ((pr != null && pr[1].equals("1")) || rt instanceof VoidDataType || rt.getLength() <= 0)
                    ret = new ReturnParameterImpl(VoidDataType.dataType, VariableStorage.VOID_STORAGE, p);
                else {
                    if (rt.getLength() != 4)
                        rt = Undefined4DataType.dataType;
                    ret = new ReturnParameterImpl(rt, new VariableStorage(p, p.getRegister("EAX")), p);
                }
                fn.updateFunction(null, ret, ps, Function.FunctionUpdateType.CUSTOM_STORAGE, true,
                    SourceType.USER_DEFINED);
            } catch (Exception e) {
                println("convention " + fn.getName() + ": " + e.getMessage());
            }
        }
    }

    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        String names = a[0], outPath = a[1];
        long start = Long.parseLong(a[2], 16), end = Long.parseLong(a[3], 16);
        FunctionManager fm = currentProgram.getFunctionManager();
        SymbolTable st = currentProgram.getSymbolTable();
        int tx = currentProgram.startTransaction("draft names");
        try {
            if (a.length > 5 && !a[5].isEmpty() && !a[5].equals("-"))
                for (String m : a[5].split(",")) {
                    Address ad = addr(Long.parseLong(m, 16));
                    if (fm.getFunctionAt(ad) == null) {
                        disassemble(ad);
                        createFunction(ad, null);
                    }
                }
            try (BufferedReader r = new BufferedReader(new FileReader(names))) {
                r.readLine();
                String line;
                while ((line = r.readLine()) != null) {
                    List<String> f = csvLine(line);
                    if (f.size() < 3) continue;
                    Address ad = addr(Long.parseLong(f.get(0), 16));
                    String name = f.get(1);
                    try {
                        if (f.get(2).equals("func")) {
                            Function fn = fm.getFunctionAt(ad);
                            if (fn == null) {
                                disassemble(ad);
                                fn = createFunction(ad, name);
                            }
                            if (fn != null) fn.setName(name, SourceType.USER_DEFINED);
                        } else {
                            st.createLabel(ad, name, SourceType.USER_DEFINED).setPrimary();
                        }
                    } catch (Exception e) {
                        println("name " + name + ": " + e.getMessage());
                    }
                }
            }
            if (addWatcall())
                watcomDynamic(fm, a[4], a.length > 6 ? a[6] : null);
            else
                watcom(fm, a[4]);
        } finally {
            currentProgram.endTransaction(tx, true);
        }
        DecompInterface dec = new DecompInterface();
        dec.openProgram(currentProgram);
        try (PrintWriter w = new PrintWriter(new FileWriter(outPath))) {
            w.printf("/* Ghidra's decompilation of SC3.EXE %x-%x with the names of src/names.csv.%n"
                + "   A draft to write src/ from, not source: do not commit it. */%n%n", start, end);
            for (Function fn : fm.getFunctions(addr(start), true)) {
                long e = fn.getEntryPoint().getOffset();
                if (e >= end) break;
                DecompileResults res = dec.decompileFunction(fn, 60, monitor);
                w.printf("/* %06x %s */%n", e, fn.getName());
                if (res != null && res.decompileCompleted())
                    w.println(res.getDecompiledFunction().getC());
                else
                    w.println("/* decompilation failed: " + (res == null ? "?" : res.getErrorMessage()) + " */\n");
            }
        }
        dec.dispose();
    }
}
