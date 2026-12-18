/* GUI widgets of kind 3, SC3.EXE 0x26F00-0x26F5F: widget4_remove_last. */

#pragma pack(1)
struct widget4 {                        /* 0x2A bytes */
    char pad[0x2A];
};
#pragma pack()

extern struct widget4 dat_0e3748[100];
extern int dat_0b3350;
extern signed char dat_0b3334;
extern int dat_0b3338, dat_0b333c;

void *memset(void *p, int c, unsigned n);
int get_ticks(void);

void widget4_remove_last(void);
void widget4_set_flags(int n, unsigned short f, char on);
char widget4_test_flags(int n, unsigned short f);

void widget4_remove_last(void)
{
    int n;

    n = dat_0b3350 - 1;
    if (dat_0b3350 == 0)
        return;
    if (dat_0b3334 == (signed char)4 && n == dat_0b3338) {
        dat_0b3334 = -1;
        dat_0b3338 = -1;
        dat_0b333c = get_ticks();
    }
    memset(&dat_0e3748[n], 0, 0x2A);
    dat_0b3350--;
}
