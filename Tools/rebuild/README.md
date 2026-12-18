# Tools/rebuild — build SC3.EXE from C sources

The goal is the original C source of the game, verified byte for byte. These tools make a
**byte-identical rebuild** of `SC3.EXE` possible with the original toolchain, so every
decompiled function can be checked automatically, and the parts that are not decompiled yet
keep working.

How it works:

1. `delink.py` cuts your own `SC3.EXE` into ~2 900 OMF object modules — one per function
   (boundaries from `data/rebuild/functions.csv`) plus one for the data. Every address in the
   code becomes a relocation to a symbol, so any module can be replaced.
2. `build.py` compiles `src/*.c` with **Watcom C/C++ 10.0a** (`wcc386 -otxn -s -4r`, the
   compiler and flags the game was built with; no `-oe`: small functions are not inlined in
   the original, no `-oa`: pointers are reloaded after stores through `char *`), compares every
   function with the original and the targets of its relocations,
   replaces the original ranges with the compiled modules, links with `wlink` 10.0a, compares
   the result and binds the original DOS/4GW loader → `build/SC3.EXE`.
3. `permute.py` searches for a source of one function that compiles to the original bytes
   (rewrites that keep the meaning: operand order, split assignments, types, declarations),
   scored by the distance between instruction sequences.
4. `disasm.py` shows a function with names instead of addresses — the view to write C from.
5. `equiv.py` checks a function that does not match byte for byte by behaviour: the original
   and the compiled function run in unicorn from the same random states (arguments from the
   C prototype, surfaces and sprites with pixel buffers, sane screen globals) and must leave
   the same memory, return value and `int`/`in`/`out` sequence; it reports the share of the
   original instructions the runs executed. A test, not a proof — but it finds real bugs in
   drafts (a wrong case of a switch, a signed comparison written unsigned).
6. `permute_wip.py` and `equiv_wip.py` run the permuter and the behaviour check over every
   function in `src/wip`.
7. `module_brief.py ADDRESS` — everything to start a module with: its functions (known ones and
   the ones Ghidra missed) with state and callers, the functions it calls with their
   prototypes from `src/`, the data it uses with names, declarations and strings, its jump
   tables. `find_missed.py` lists the functions Ghidra missed in all code (code after Watcom's
   filler at a 16-byte boundary that no jump targets).
8. `ghidra_draft.py ADDRESS` — Ghidra's decompilation of a module as the first draft of its C,
   into `build/draft/` (never commit it): Ghidra headless, read-only, with the names of
   `src/names.csv`, the functions it missed created, and Watcom's register convention set on
   every function (the project's "watcomreg" compiler spec is not in a stock Ghidra, so without
   it the decompiler sees no arguments): a prototype model `__watcall` is added as a
   specification extension (arguments EAX EDX EBX ECX then the stack, result EAX, every other
   register preserved by the callee - without that, every call left `extraout_ECX`/`EDX` in the
   draft: 354 in the menu module before, 6 after), with argument names and types from the
   prototypes in `src/` or else the widths `protos_infer.py` reads off the callers; counts for
   unknown functions from the registers they read first. Struct fields still show as offsets
   (`s + 0xe`) - `structs.py` gives the struct.
9. `hints.py NAME|ADDRESS` (or `--module ADDRESS`) — what the original code says about the C
   before writing it: arguments (registers read first, `ret N`), whether EAX is set before
   every `ret` and whether callers use it (a status like `free`'s -1/0 is easy to miss),
   signed or unsigned compares per field and global (`jl` vs `jb`), `movsx`/`movzx` loads
   (`signed char`, `unsigned short`), `idiv`/`div`, compare chains on one register (a
   `switch`), calls through tables, jumps into another function (shared epilogue).
10. `try.py src/FILE.c [FUNC] [--diff | --variants V.txt [--apply NAME]]` — the edit loop of one
   file: compiles only that file (seconds), prints the status of its functions, a side-by-side
   diff with the original, or compiles whole variants of a function (sections `=== name` in a
   text file) in one DOSBox run and ranks them.
11. `progress.py` — functions and bytes of the game's own code (0x10003-0x6E6B1) that match,
   in total and per 64 KB.
12. `split.py src/FILE.c [--write a.c b.c --header x.h --wip wip/w.c]` — the files a source can
   be split into: runs of functions that follow each other in the executable and match by
   `try.py --exact` rules (one function that does not match shifts the near calls of all after
   it, which hides matches), keeping together functions tied by a shared epilogue; `--write`
   creates them (never over an existing file of `src/`), the rest becomes a draft; declarations
   between functions go to every new file after them and to the draft.
13. `why.py [src/wip/FILE.c ...] [--func NAME]` — what kind of difference a draft has: lines
   that differ only by registers (with the renaming, when one explains them all), only by stack
   slots, by order, or by other instructions; and the hints that disagree between the original
   and the draft (signed/unsigned compares, movsx/movzx, idiv/div, number of `ret`s).
14. `protos.py [NAME ...]` — prototypes that disagree between files of `src/` (the form of a
   matching definition is the reference) or with the original (fewer arguments than it reads,
   `void` while it returns a value its callers read).
15. `protos_infer.py NAME|ADDRESS | --check src/F.c ... | --all` — prototypes read off every call
   site of the original: the width and sign of the result (the first use of EAX after the
   call: `test al`, `cwde`, `movsx edx, al`..., and how the callee sets EAX before `ret`) and of
   the arguments (`movsx`/`movzx`/`and 0xFF` before the call). `--check` lists the declarations
   of the given files that disagree with a clear majority. A wrong callee prototype changes the
   code of every caller (`serial_getc_nowait` returns a byte, `digsite_capacity` a short):
   run it before fitting a function.
16. `structs.py ADDRESS|NAME [SIZE] | --via FUNC | --arg FUNC N` — a struct draft from the
   accesses of the original: a global struct or array (element size from the index multipliers),
   the pointer a function returns (`--via fleet_get`: every call site, the register holding EAX
   followed), or a pointer argument of a function; per offset the widths, signed/unsigned loads
   and compares, bit tests, then a C `struct` with padding.
17. `variants.py src/FILE.c FUNC [--rounds N] [--apply]` — fitting by edits around the first
   difference: FILE is compiled with `-d1` (line numbers, same code), the first differing
   instructions are mapped to source lines, and typical edits there are compiled in one batch -
   comparison operands swapped, casts on constants, `x op= y` forms, `?:` and if/else exchanged,
   neighbouring statements swapped, local types and declaration order, and callee prototypes
   set to what `protos_infer.py` reads; the best improvement is kept, round after round. It
   repairs order/type/cast/prototype differences in seconds; register allocation that depends
   on the whole function stays for `permute.py` and hand work.
18. `finalize.py src/FILE.c [NAME.c ...] [--wip wip/W.c] [--readme]` — the end of a module in one
   step: `split.py`'s plan, the files written, every file and the draft given the prototypes of
   the module functions it calls that moved to another file (an undeclared call silently changes
   the caller's code), header comments, the full build, `equiv.py` on every draft function, and
   the rows of `src/README.md` (added with `--readme`). A definition of FILE that lands in no file
   is reported (old-style `f(a) int a; {` definitions are recognised by split/try too).
19. `search.py src/FILE.c FUNC --decls [--split] | --lines A-B ... [--equiv RUNS] [--apply]` —
   every order (or --max random ones) of the declarations and/or of groups of lines of one
   function, compiled in batches of 150 per DOSBox run (720 orders in about a minute) and scored
   by `try.measure`: exact differing lines (stack offsets, immediates), wrong relocation targets
   (stores to two globals in another order - "0 bytes differ, N wrong relocations" in `try.py`
   means this, and the full build does not match), then lines by shape. A variant that does not
   compile is never scored as a match. `--equiv` keeps only the best that behave like the
   original (`equiv.py`); line orders are not checked for meaning otherwise.
20. `todo.py [LO HI] [--all] | --summary` — what is left: per module the functions not in `src/`,
   drafts and written ones with sizes; `asm` marks hand-written code (encodings `wcc386` never
   emits: `33/2B/8B` reg,reg, `pushad`, the `2E 8B C0` filler) that stays as it is.
21. `cstruct.py STRUCT [OFFSET]` — the layout of a struct of `src/` (`#pragma pack` honoured) or
   the field at an offset; the reader of structs, prototypes and typed globals behind
   `typeflow.py` and `disasm.py`.
22. `disasm.py` names the struct fields a function touches (`; mship.crew`, `; ai.threat.dist`):
   `typeflow.py` follows the pointer types from the prototype in `src/` (or `--reg edx='struct ai *'`
   for a function not declared yet) through moves, pointer fields, `lea` of nested structs, stack
   slots, typed globals and call results; `--no-types` turns it off.
23. `skeleton.py LO HI [-o src/FILE.c] [--title T]` — the start of a file for a range: header
   comment, the headers that define the structs used, a prototype for every callee (the
   definition in `src/`, else the declaration most files agree on, nothing for what the included
   headers declare; Ghidra's signature as a TODO for unknown ones), `extern`s for the globals
   (strings shown) and an empty definition per function with its address, size and signature.
24. `permute.py` checks a better-scoring variant that does not match with `equiv.py` before it
   leads the beam (`--equiv RUNS`, default 40, 0 = off): rewrites of constants could change a mask
   and leave a wrong "best" source. Multi-line `#define`s are tokenised.
25. `regions.py src/FILE.c FUNC [--show A-B] [--slots]` — where a large function differs, by lines
   of its C source (`-d1` line numbers). The stack slots are mapped one to one (compiled ↔
   original, by votes of aligned instructions) and renamed before comparing, so one missing local
   no longer makes every slot access differ; jumps inside the function compare by the
   instruction their target pairs with; code that the alignment leaves on both sides is paired
   again anywhere in the function (a block in another order). Every instruction gets a kind -
   ok, slot, const, target, reg, struct, moved, missing (original only), extra (compiled only) -
   and the C line of its compiled side; the summary lists the frame sizes, slots only in the
   original or only in the compiled code (with the C variable most often on the lines that use
   them), and the moved blocks ("lines 225-227: in the original after line 301"). `--show A-B`
   prints the paired instructions of those lines only - the zoom of `try.py --diff` for one
   region of a function of several kilobytes. `reloc` marks the same instruction with a
   relocation to another symbol (stores to two globals swapped). `--variants V.txt [--apply N]`
   ranks whole definitions (sections `=== name`, as `try.py`) by the number of instructions
   that are not ok - unlike `try.py`'s counts it is not ruled by a shifted frame;
   `search.py --regions` scores orders the same way. On `ui_choice_list_screen` (24.11) this
   loop - variants of one line ranked by `regions`, then `search.py --decls --climb --regions`
   - went from 26 to 9 differing instructions where `try.py`'s numbers pointed the wrong way.
26. Every tool that compiles (`try`, `search`, `permute`, `equiv`, `variants`, `regions`) works in
   its own directory `build/tmp/PID/` (removed at exit; `SC3_KEEP_TMP=1` keeps it): any number of
   them run in parallel in one checkout, no per-agent mirror of the repository is needed.
   `build.py` still uses the shared `build/cc` and `build/obj` - one full build at a time.
27. `search.py ... --decls [--split] --climb [ROUNDS] [--sideways N]` — hill climbing over the
   declaration order when the exhaustive search is out of reach (more than 6-7 locals): every
   round compiles every move of one declaration to another place (n·(n-1), sampled down to
   `--max`), keeps the best, steps sideways over plateaus at most N times. Test: two swaps in the
   19 locals of `melee_draw_starfield` (30 bytes differ) matched again in one round, ~1 min.
   `try.measure` (the score of `search.py`) said "not matching" for a function that matched
   while some lines still differed by shape (alignment filler) - now it takes the status.
28. `lint.py [src/FILE.c ...] [--wip | --src] [--all]` — every source compiled once more with
   `-w4` (one DOSBox run, ~1 min for all), warnings as FILE:LINE: W301 no prototype (an undeclared
   function - its result is taken as int, its arguments are not converted: the `fixsq` and
   `pit_read_us` bugs of drafts), W107 missing return value, W111 meaningless expression, errors.
   In a matching file of `src/` a W301 is the original's own call without a prototype (the bytes
   prove it) - in a draft it is to be checked. W202 (unused) and W118 (unused label, sometimes a
   deliberate block boundary) are only counted unless `--all`.
29. `equiv.stubs` — the hook for per-function behaviour generators (scripts that import `equiv`,
   override `setup_world`/`arg_value` and call `equiv.main()`, as `build/v/eqorb.py`): a dict
   {callee name or address: fn(w, call) -> eax or None}, empty by default (then nothing
   changes). Both versions entering that original function run fn instead: `call.arg(i)` reads
   the i-th argument (eax, edx, ebx, ecx, then the stack; `arg(i, True)` for cdecl), the stub
   returns to the caller and pops what the original's `ret N` pops. A stub may append to
   `w.trace` - the sequence compared between the versions - so recording the call with its
   arguments makes the calls part of the behaviour. `Tools/rebuild/eqmelee.py` (one `conf()` entry per screen; `--uncovered`, `--log RUN`) uses it for the
   event-driven HyperMelee screens (`ui_get_event` fed scripted random events, `get_ticks`
   advancing, every direct callee stubbed and recorded with its arguments masked by the
   prototype): 93-98% of the original instructions instead of 0-5%.
30. `eqmelee.py src/wip/F.c FUNC [--runs N] [--fuzz] [--uncovered] [--log RUN]` is the general
   behaviour check for any draft (not only the HyperMelee screens): every direct callee of the
   original is stubbed and recorded (callees that get a char buffer and a size write a short
   word into it); pointer arguments point into a pool of blocks whose dwords are partly
   pointers into the pool; data pages reached through made-up pointers are mapped on demand
   (`equiv.LAZY`, contents from the seed and the address) and compared at the end, so packed
   structures with pointers at odd offsets no longer stop a run; a recursive call runs the
   version itself. `--fuzz`: in half of the runs the globals the original reads (from its
   memory operands) get random values or pool pointers, and integer arguments take the
   constants the original compares with (+-1). A `conf()` entry adds per-function arguments
   and globals (text_get: text ids 0xF0ffnnnn and a text cache). equiv.py itself now passes
   structs by value (4 bytes in a register, larger on the stack), knows `IF@DATAN2` (0x6E847 in
   the CRT) and skips `...` in prototypes. On 30.11 this took the drafts from 33 to 151 of
   187 functions checked at >= 70% of the original instructions (src/wip/equiv.csv) and found
   two behaviour bugs (sub_04a220, load_player_configs) that the port had copied. Also: void
   callees leave the same eax in both versions, callees defined in the draft's own file are
   stubbed too, a call into data returns at once (a jump into data stops the run), and a run
   where both versions fault is not compared. Batch runner: build/v/vd/run_all.py.

State: without any C the rebuilt executable loads to the same memory image with the same 19 219
relocations as the original (the file differs only in the order of relocation records inside a
page, which follows the original module order). `src/font.c` and `src/fontcur.c` — 20 of the 21
functions of the text module — match byte for byte.
The rebuilt game was run in DOSBox up to the main menu; screenshots are identical.

## Requirements

* your own `SC3.EXE` (English release, MD5 `33C3EED1C80033C75EDEBF759366A7C2`) in
  `$SC3_ROOT/sc3_game/` (default `SC3_ROOT` = repository root);
* Watcom C/C++ 10.0a: `WATCOM_ROOT` = the directory that contains `WATCOM\BINB\WCC386.EXE`
  (the DOS-hosted compiler from the 10.0a CD; it runs in DOSBox-X);
* for `ghidra_draft.py`: Ghidra (`GHIDRA_HOME`) and the project (`GHIDRA_PROJECT=dir:name`).
  Ghidra 12.1 ships no native decompiler for macOS on Apple silicon; build it from the
  sources that come with Ghidra: copy `Ghidra/Features/Decompiler/src/decompile`, in
  `cpp/Makefile` set `ARCH_TYPE=-arch arm64` for Darwin, `make ghidra_opt`, and put the
  binary as `Ghidra/Features/Decompiler/os/mac_arm_64/decompile`;
* DOSBox-X (`DOSBOX`, or `dosbox-x` in `PATH`); Python 3.11+, no packages for the build (`capstone` for permute.py and
  `le.py dis`, `unicorn` for equiv.py).

```bash
export WATCOM_ROOT=/path/to/watcom10a      # contains WATCOM/
python Tools/rebuild/build.py              # all of src/, report + build/SC3.EXE
python Tools/rebuild/build.py --only-matching   # replace only modules that match exactly
python Tools/rebuild/build.py --compile-only -v # just the per-function report
python Tools/rebuild/permute.py src/font.c char_width --rounds 8
python Tools/rebuild/permute_wip.py --rounds 30         # all drafts -> build/permute/wip_report.txt
python Tools/rebuild/equiv.py src/wip/vidwip.c blit_engine --runs 500   # needs unicorn
python Tools/rebuild/equiv_wip.py --runs 500
python Tools/rebuild/module_brief.py 6aa6f -o build/brief.txt    # before writing a module
python Tools/rebuild/find_missed.py [--csv]              # functions Ghidra missed
python Tools/rebuild/ghidra_draft.py 6aa6f               # -> build/draft/06aa6f.c (Ghidra's draft)
python Tools/rebuild/hints.py --module 6aa6f             # types, results and shapes from the code
python Tools/rebuild/try.py src/mem.c                    # compile one file, status of its functions
python Tools/rebuild/try.py src/wip/memwip.c copy_skip --diff
python Tools/rebuild/try.py src/pcx.c poll_event --variants build/v.txt [--apply B]
python Tools/rebuild/progress.py                         # share of the game's code that matches
python Tools/rebuild/split.py src/wip/dlgmain.c          # which files a draft can be split into
python Tools/rebuild/why.py                              # kinds of differences of every draft
python Tools/rebuild/protos.py                           # prototypes that disagree
python Tools/rebuild/protos_infer.py --check src/net.c   # declarations against the original's call sites
python Tools/rebuild/structs.py --via fleet_get          # the struct a function returns a pointer to
python Tools/rebuild/variants.py src/wip/colwip.c colony_find --rounds 5
python Tools/rebuild/finalize.py src/netmsg.c netmsg.c netfcnt.c netready.c --readme
python Tools/rebuild/modules.py sc3_game/SC3.EXE "$WATCOM_ROOT"   # -> data/rebuild/modules.csv
```

## Files

| file | role |
|---|---|
| `build.py` | the pipeline above |
| `delink.py` | executable → OMF modules + `SC3.LNK` |
| `omf.py` | OMF reader (objects, libraries) and a minimal writer |
| `le.py` | LE loader: objects with relocations applied |
| `lecmp.py` | compare two LE executables, bind the DOS/4GW loader of the original |
| `permute.py` | source permuter for one function: token-level rewrites (operand order, statement order by data dependency, chained assignments, constant types and `~mask` forms, if/else and for/while forms, local types, case order, `(int)` casts); scored by instruction shape and by stack offsets/immediates |
| `permute_wip.py` | the permuter over all drafts in `src/wip` |
| `equiv.py` | behaviour check of a compiled function against the original in unicorn |
| `equiv_wip.py` | the behaviour check over all drafts |
| `module_brief.py` | functions, callers, prototypes of callees, data, strings and jump tables of a module |
| `find_missed.py` | functions Ghidra missed (after Watcom's filler at a 16-byte boundary) |
| `ghidra_draft.py`, `ghidra/DraftC.java` | Ghidra's decompilation of a module with our names and Watcom's convention, as a draft |
| `disasm.py` | symbolic disassembly of functions or a whole module |
| `hints.py` | argument, result, signedness and shape hints from the original code |
| `try.py` | compile one file: status, side-by-side diff, variants of a function |
| `lint.py` | compiler warnings (-w4) of all sources: undeclared functions, missing return values |
| `regions.py` | differences of a large function by C lines: slot mapping, moved blocks, zoom on lines |
| `progress.py` | matching functions and bytes of the game's code |
| `split.py` | split a source into files of matching runs and a draft |
| `why.py` | kinds of differences of drafts, hints that disagree |
| `protos.py` | prototypes that disagree across `src/` or with the original |
| `protos_infer.py` | result and argument widths/signs of every function from its call sites; `--check` |
| `structs.py` | struct drafts from the memory accesses of the original |
| `variants.py` | edits around the first difference (mapped through `-d1` line numbers), compiled in batches |
| `finalize.py` | split + prototypes + headers + build + `equiv.py` + README rows |
| `modules.py` | recover the source modules (object files) of the executable |
| `ghidra/ExportSC3.java` | export `data/rebuild/*.csv` from a Ghidra project |

`data/rebuild/` holds only addresses and names (functions, call/jump references, named data,
modules) — no code or data of the game. Everything made from `SC3.EXE` goes to `build/`
(ignored by git).

## Facts the tools rely on

* `SC3.EXE`: DOS/4GW Professional loader (0..0x352A4), inner MZ stub (0x2998 bytes), LE header
  at 0x37C3C; data pages are relative to the inner stub, 512-aligned. Object 1 (code) at
  0x10000, 0x81935 bytes; object 2 (data) at 0xA0000, 0x7DAB0 bytes: `_DATA` up to `_edata`
  0xDF930, `_BSS` up to `_end` 0x11CAA8, stack 0x1000. Entry 0x66A8C (Watcom `cstart`); LE
  module name `sc3_`.
* Watcom 10.0a C library: 107 modules of `CLIB3R.LIB`/`MATH387R.LIB` are found byte for byte
  (`scnf`, `grownear`, `timeutil` are of a later patch level). Other libraries: Miles Sound
  System 3.5, Crusher! 3.0. The game's own code is partly in libraries too: its modules sit
  among the C library modules after 0x616D3.
* `wcc386` aligns every module's `_TEXT` to 16 and fills between functions of a module with
  NOP-like instructions; `wlink` fills between modules with zeros. Watcom shares epilogues
  between functions of one module (jumps into another function) — decompile whole modules.
* `wlink` adds the target to the value stored in a relocated field, so `delink.py` clears
  the fields; `wcc386` of 1994 page-faults with 64 MB of DOS memory (16 MB is used),
  `wlink` needs more (64 MB).

## Stack slots and registers

How wcc386 orders the stack slots of locals and picks registers (read off the Open Watcom code
generator and checked on 10.0a): [SLOTS.md](SLOTS.md). In short: locals used in one block (or
whose address is taken) are placed in declaration order; locals live in several blocks are
placed by their weighted use count (a use inside a loop counts 20 times), so declaration order
only breaks ties for them; then everything is sorted by size, smaller types higher.
Source forms that moved slots/registers in matched functions (24.11): a `short` call result
stored into an `int` local; a field read into a local first; `c ? 0 : -1` versus
`(c != 0) - 1`; an unused label as a basic-block boundary (stops hoisting across a call); an
empty function right after an aligned `ret` (its ret is shared); `#pragma aux f parm caller []`
for a stack-argument callee that preserves ecx/edx.
