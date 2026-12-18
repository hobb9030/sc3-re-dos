/* WORK IN PROGRESS - not compiled. dialog_slot04_topic, SC3.EXE 0x58AE0-0x58B90.
 * Same size as the original. `return encounter_is_pending() ? 0x159 : 0x158;` fixes the tail (and eax,0xff); left: the
 * remembered node (original: node in edx, 0x14F in eax, two separate returns; wcc386 keeps the
 * node in eax and shares the epilogue). Tried: return/node/global types (short, int, unsigned),
 * return dat_0b48b2 = 0x14F, inverted conditions, ternaries, goto, block-local node, permute.py.
 * 24.11: returns go through one return variable (front end), split per path by SplitVars; the
 * register allocator takes conflicts by savings and gives each the register that saves most
 * moves (eax for a returned value), ties -> earlier conflict. Here node and the 0x14F value tie
 * and node wins eax; in the original the 0x14F value does. Separate `dat = 0x14F; return 0x14F;`,
 * `!=` first, goto, ternary on node, block-local/initialised node: all the same 8 lines (12
 * --exact) as this draft, node in eax; int/short node 9.
   Near round (24.11): no local (`if (dat == 0xFFFF) dat = 0x14F; return dat;` - the original
   is not value-propagated like that, 13), separate r for 0x14F, `r = node` copy, node = 0x14F
   then dat = node, if-assign-in-condition, else-return: all 12. */
#include "../dialog.h"

extern char dat_0b4880, dat_0b48ae, dat_0b48af, dat_0b48b4;
extern unsigned short dat_0b48b2;

unsigned short dialog_slot04_topic(void)
{
    unsigned short node;

    if (dat_0b48b4)
        return 0x26E;
    if (!dat_0b4880 && fleet_test_flag(encounter_get_fleet(), 0x200) && dat_0b48ae)
        return 0x158;
    if (!object_is_absent(0x3B))
        return 0x14E;
    if (dat_0b48af && !dat_0b48ae) {
        node = dat_0b48b2;
        if (node == (unsigned short)0xFFFF)
            node = dat_0b48b2 = 0x14F;
        return node;
    }
    if (!dat_0b48ae)
        return 0x14F;
    return encounter_is_pending() ? 0x159 : 0x158;
}

