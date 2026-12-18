/* SC3.EXE 0x27FE0-0x2809F: digsite_get, digsite_capacity, digsite_find_by_planet,
   digsite_rate_max, digsite_test_flag, digsite_set_flag. */
#include "digsite.h"

struct digsite *digsite_get(short n)
{
    if (n >= 0 && n < 28u)
        return &digsite_table[n];
    return 0;
}

int digsite_capacity(void)
{
    return 28;
}

int digsite_find_by_planet(short planet)
{
    int i;

    for (i = 0; 28 > i; i++)
        if (planet == digsite_table[i].planet)
            return i;
    return -1;
}

int digsite_rate_max(void)
{
    return 20;
}

char digsite_test_flag(short n, unsigned short flag)
{
    struct digsite *p;

    p = digsite_get(n);
    if (p && (p->flags.w & flag) == flag)
        return 1;
    return 0;
}

void digsite_set_flag(short n, unsigned short flag, char on)
{
    struct digsite *p;

    p = digsite_get(n);
    if (p) {
        if (on)
            p->flags.w |= flag;
        else
            p->flags.w &= ~flag;
    }
}
