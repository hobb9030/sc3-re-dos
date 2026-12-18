/* GUI widgets of kind 3, SC3.EXE 0x26310-0x2636F: widget3_remove_last. */

#pragma pack(1)
struct widget3 {                        /* 0x26 bytes */
    char pad[0x26];
};
#pragma pack()

extern struct widget3 dat_0e5400[20];
extern int dat_0b334c;
extern signed char dat_0b3334;
extern int dat_0b3338, dat_0b333c;

void *memset(void *p, int c, unsigned n);
int get_ticks(void);

void widget3_remove_last(void);
void widget3_set_flags(int n, unsigned short f, char on);
char widget3_test_flags(int n, unsigned short f);

void widget3_remove_last(void)
{
    int n;

    n = dat_0b334c - 1;
    if (dat_0b334c == 0)
        return;
    if (dat_0b3334 == (signed char)3 && n == dat_0b3338) {
        dat_0b3334 = -1;
        dat_0b3338 = -1;
        dat_0b333c = get_ticks();
    }
    memset(&dat_0e5400[n], 0, 0x26);
    dat_0b334c--;
}
