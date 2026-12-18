/* Battle sprites, SC3.EXE 0x3DD10-0x3DF9B: melee_rescale_sprite_set - every frame of sprite set
   n (dat_0c1994) and its second picture (the collision mask) redrawn at scale percent by
   sprite_scale_blit into a new picture, which replaces the old one; both are centred on (320,
   240) - the mask by the size of the frame, not its own (as in the original). */
#include "surface.h"

#pragma pack(1)
struct sprite {                     /* 0x1E bytes, see dlgeng.h */
    unsigned short magic;
    int f2;
    char used;                      /* +0x06 */
    char f7;
    struct surface *pics;           /* +0x08 */
    struct surface surf;            /* +0x0C */
    char f1d;
};
struct sprite_set {                 /* 0x17 bytes, see sprset.h */
    char *name;
    unsigned char frames;           /* +0x04 */
    unsigned char count;            /* +0x05 */
    unsigned pic1;                  /* +0x06 */
    unsigned pic2;                  /* +0x0A */
    struct sprite *sets1;           /* +0x0E */
    struct sprite *sets2;           /* +0x12 */
    char used;                      /* +0x16 */
};
#pragma pack()

extern struct sprite_set dat_0c1994[0x5D];

struct sprite sprite_init(void);
void sprite_free(struct sprite *s);
int capture_rect(struct sprite *s, int x1, int y1, int x2, int y2);
void clone_sprite(struct sprite *src, struct sprite *dst);
void sprite_scale_blit(struct surface *dst, struct surface *src, int pct);

void melee_rescale_sprite_set(int n, int scale)
{
    struct sprite a, b;
    int k, cnt;

    cnt = dat_0c1994[n].count;
    for (k = 0; k < cnt; k++) {
        {
            a = sprite_init();
            b = sprite_init();
            capture_rect(&a, 0, 0, dat_0c1994[n].sets1[k].pics->w * scale / 100,
                         dat_0c1994[n].sets1[k].pics->h * scale / 100);
            sprite_scale_blit(&a.surf, &dat_0c1994[n].sets1[k].surf, scale);
            sprite_free(&dat_0c1994[n].sets1[k]);
            clone_sprite(&a, &dat_0c1994[n].sets1[k]);
            dat_0c1994[n].sets1[k].surf.x = 0x140 - a.surf.w / 2;
            dat_0c1994[n].sets1[k].surf.y = 0xF0 - a.surf.h / 2;
            dat_0c1994[n].sets1[k].pics->x = 0x140 - a.surf.w / 2;
            dat_0c1994[n].sets1[k].pics->y = 0xF0 - a.surf.h / 2;
            sprite_free(&a);
            capture_rect(&b, 0, 0, dat_0c1994[n].sets2[k].pics->w * scale / 100,
                         dat_0c1994[n].sets2[k].pics->h * scale / 100);
            sprite_scale_blit(&b.surf, &dat_0c1994[n].sets2[k].surf, scale);
            sprite_free(&dat_0c1994[n].sets2[k]);
            clone_sprite(&b, &dat_0c1994[n].sets2[k]);
            dat_0c1994[n].sets2[k].surf.x = 0x140 - a.surf.w / 2;
            dat_0c1994[n].sets2[k].surf.y = 0xF0 - a.surf.h / 2;
            dat_0c1994[n].sets2[k].pics->x = 0x140 - a.surf.w / 2;
            dat_0c1994[n].sets2[k].pics->y = 0xF0 - a.surf.h / 2;
            sprite_free(&b);
        }
    }
}
