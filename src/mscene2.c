/* The battle scene, SC3.EXE 0x3F6F0-0x3F76F: forcing a frame when an object is due one, the
   "GAME PAUSED!" banner. */
#pragma pack(1)
struct mobj {
    char pad0[8];
    struct mobj *next;              /* +0x08 */
    char padc[0x10];
    unsigned short flags;           /* +0x1C */
    char pad1e[2];
    short wait;                     /* +0x20 */
    char pad22[0x29];
    char frame_due;                 /* +0x4B */
};
#pragma pack()

extern char dat_0a96c0[];           /* "GAME PAUSED!" */

struct mobj *melee_object_first(void);
char melee_frame_step(short n);
void melee_message_banner(unsigned short color, char *s);

char melee_force_frame_if_needed(void)
{
    struct mobj *o;

    for (o = melee_object_first(); o != 0; o = o ? o->next : 0)
        if (o->frame_due && (o->flags & 0x400) == 0x400 && o->wait == 0) {
            melee_frame_step(1);
            return 0;
        }
    return 1;
}

void melee_show_paused(void)
{
    melee_message_banner(4, dat_0a96c0);
}
