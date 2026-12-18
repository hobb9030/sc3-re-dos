/* GUI widget of kind 6 (the clock), draft: widget6_ptr (0x27C28). The bytes match, but it
   follows widget6_remove_last (widget63.c) without alignment: as a file of its own the full build
   comes out 16 bytes short (tried 23.11), appended to widget63.c it is aligned to 16 and
   widget6_remove_last stops matching.
   24.11: its only reference is `jl widget6_ptr` at 0x2506A in widget6_ptr_checked (0x25060, which
   widget6_ptr_group falls into) - a conditional tail call across 11 KB, so both sit in one object
   (the whole GUI module 0x234B0-0x27FE0 in one file, as for the setters in guiwip2.c). The missing
   alignment is not explained by `static` (a static callee in a snippet is still aligned to 16);
   prepended to a copy of widget62.c it starts the object (the following functions shift by 8). */
#pragma pack(1)
struct widget6 {                        /* 0x16 bytes */
    int x1, y1, x2, y2;                 /* +0x00 */
    unsigned short flags;               /* +0x10 */
    char pad12[4];
};
struct gui_group {                      /* 0x4C bytes */
    int x, y;                           /* +0x00 */
    char pad8[0x1C];
    int w6_base;                        /* +0x24 */
    char pad28[0x24];
};
#pragma pack()

extern struct widget6 dat_0e56f8[1];
extern int dat_0b3358;                  /* 0 or 1 */
extern char gui_draw_enabled;
extern int gui_group_depth;
extern signed char dat_0b3334;
extern int dat_0b3338, dat_0b333c;
extern struct gui_group gui_groups[];

void *memset(void *p, int c, unsigned n);
int get_ticks(void);
void draw_begin(void);
void draw_end(void);
void widget6_draw_one(int n);
int widget6_add_one(struct widget6 *w);

struct widget6 *widget6_ptr(int n)
{
    return &dat_0e56f8[n];
}
