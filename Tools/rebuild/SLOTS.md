# Stack slots and registers in wcc386 10.0a (-otxn -s -4r): a working model

Source: Open Watcom v2 cg (bld/cg/c/temps.c, dataflo.c, regalloc.c, cgsrtlst.c, namelist.c,
splitvar.c, regsave.c; intel/c/x86temps.c; bld/cc/c/cgen.c). Every rule below was checked on
wcc386 10.0a with small test files (throwaway test files, not kept).
No difference from the OW sources was found.

## How slots are given (Generate -> AssignTemps -> AssignOtherLocals)

1. All temps of the function are on one list, Names[N_TEMP]; a new temp is put at the FRONT.
   User locals are created at the start of their block (CDoAutoDecl), in reverse declaration
   order, so the list starts as: expression temps (newest first) ... inner-block locals ...
   outer locals in declaration order ... parameters. Locals that are never used (or only
   assigned a dead value) do not reach the list - they change nothing (tested).
2. MakeConflicts (run 2-4 times: start, after SplitVars, after BlockTrim, in RegAlloc) sorts the
   list with RoughSortTemps/AllocBefore: temps used in more than one basic block ("conflict"
   temps) first, by savings descending; then all others (address-taken, single-block) by id
   descending (= newest first = declaration order for one block).
   savings = number of references (operands and results in the IL), each weighted by the loop
   depth of its block: Save.loop_weight[d] = 20^d with -ot (LOOP_FACTOR 20).
3. AssignOtherLocals sorts the list again with TempAllocBefore: by size only, smaller first
   (char < short < int/pointer < structs). Then it walks the list and gives every temp that
   needs memory the next slot downwards: the first one gets the HIGHEST address. Each slot is
   rounded up to 4 bytes. Single-block temps can share a slot when their ranges do not overlap.
4. Both sorts are SortList = Shell sort (gap = n/2, then alternately /2+1, /2 ... down to 1)
   - NOT stable. The temps in registers and the compiler's expression temps are on the list
   too, so they move the in-memory ones around.
5. Register parameters spilled by the first instructions (`mov [esp+N], eax` at entry) are
   push-locals (PushLocals) and take the top slots.

## Consequences you can use

- R1 (exact) Swap rule: the Shell sort only compares keys, so its permutation depends only on
  the key pattern. Two locals with EQUAL keys (same size, and either both non-conflict, or both
  conflict temps with equal savings) swap their slots when you swap their declarations, and
  nothing else moves. Tested: 4 equal-use ints (exp a/b), 12-var loop test (ver8: v0<->v8 and
  v1<->v11 swapped exactly; v0<->v3 with different use counts: no change).
- R2 Address-taken and single-block locals (&x passed to a call, values used only in the block
  that sets them) of one block come out in declaration order, first declared highest, if no
  smaller temps interleave (exp4 a/b/c: reference order irrelevant; n1: locals of inner blocks
  are newer -> higher than the outer ones; n2: arrays/structs lower than ints).
- R3 Multi-block locals that end up in memory are ordered by weighted use count: the most used
  gets the higher slot (exp8: 8/8 cases, ties aside). Declaration order only breaks ties.
  To move such a local you must change its uses (count, loop depth), not its declaration.
- R4 Conflict temps precede non-conflict ones (exp9: spilled multi-block ints always above
  address-taken ints), but only within one size; the size sort can interleave them.
- R5 Declaration order also changes which variables get registers (ConfList order breaks ties in
  savings), so a declaration swap can move a variable between register and memory (exp6).
- R6 Sizes: char/unsigned char temps above short above 4-byte above bigger (exp5, 24/24 random
  layouts reproduced exactly by the simulator with: locals in declaration order + one 4-byte
  temp per `&v` expression, newest first, one Shell sort by size).
- R7 Moving a local that lives in a REGISTER also moves memory locals: it still occupies a
  place in the sorted list (dlglist: moving `y2`, kept in ebp, fixed `clicked`).

## Registers (regalloc.c, GiveBestReg)

Conflicts are taken in savings order (same unstable sort, ties by list order). Each gets, from
the register list of its type, the register that removes the most moves (`mov eax, x` before a
call/return -> eax; argument registers for call arguments); ties go to a register already given
(already pushed in the prolog), else to the first in the list. So a register swap between two
variables usually means their savings order or their tie order differs; for ties, the
declaration order (R1) is the lever.

## What the model can and cannot do

- It turns "slot cycle between same-size variables with equal keys" into one computed edit of
  the declarations (no search): the variable that should be at slot S takes the declaration
  position of the variable now at S.
- It cannot predict the absolute layout from source: the expression temps (call results, CSE,
  induction variables, conversions, split variables) are invisible, and through the unstable
  sort they decide how conflict and non-conflict temps of different sizes interleave. A
  simulator fitted on test files (model.py) gets 5/8 tie orders in loop tests; good enough
  to reason, not to predict.
- If a draft's variable is above/below another one with a clearly different use count, no
  declaration order can fix it: look for a different shape (another variable reused, an extra
  or missing use, a loop placement, a split variable).

## Applied (24.11)

- dlglist.c ui_choice_list_screen: 132 -> 98 lines (--exact) by declaration order only (R2+R7);
  left: multi-block shorts and ints (R3/R4 - counts/interleave differ).
- chmmrwip.c sub_04a720: one variable (s) out of place among four multi-block ints: R3 says
  declarations cannot move it; 5 declaration orders confirmed (no change).
- draw_glyph.c: bits/row are multi-block with different counts -> declaration swap does nothing
  (confirmed). Needs a different shape (maybe `bits` split into separate variables per loop).
- dlg04tp.c: register tie between node and the 0x14F return value; all forms tried give node eax.
- mcollwip.c: the 3-cycle (sa, x0, bx1) is among multi-block temps with different counts
  (greedy over declarations already failed, as R3 predicts); not attempted further.

## Open questions

- Exact list of expression temps per C construct (needed for a real predictor).
- Whether savings are taken from the IL before or after RegAlloc's SplitConflicts in practice.
- -d2 changes the code, so debug info cannot be used to read the slots of our own variables.
