/* Picture cache, SC3.EXE 0x6E430-0x6E6B0: 128 loaded pictures (sprite sequences) with the
   palette part each brought, reused oldest first; the memory manager may purge them
   (owner "PIC (CACHE)"). */
#include "sprite.h"

#pragma pack(1)
struct picture_cache_entry {        /* 0x28 bytes */
    unsigned short age;             /* +0x00 */
    struct sprite spr;              /* +0x02 */
    void *pal;                      /* +0x20: palette part saved with the picture */
    short pal_first, pal_count;     /* +0x24 */
};
#pragma pack()

extern struct picture_cache_entry picture_cache[128];
extern int picture_cache_owner;
extern int palette_dirty;
extern unsigned char palette_lut[768];
extern struct palette_range picture_palette;
extern struct picture_entry picture_header;
extern char dat_0acd50[];           /* "PIC (CACHE)" */

int  load_sprite_sequence(struct sprite *s, unsigned id, int count, int repeat);
int  mem_add_owner(int (*fn)(void *p), char *name);



void picture_cache_free_entry(struct picture_cache_entry *e)
{
    e->age = 0;
    sprite_free(&e->spr);
    if (e->pal) {
        free(e->pal);
        e->pal = 0;
    }
}

int picture_cache_purge(void *p)
{
    unsigned short age;
    int i;
    unsigned j;

    age = 0xFFFF;
    for (i = 0; 128 > i; i++)
        if (p == picture_cache[i].spr.surf.pixels) {
            age = picture_cache[i].age;
            break;
        }
    for (j = 0; j < 128; j++)
        if (age <= picture_cache[j].age)
            picture_cache_free_entry(&picture_cache[j]);
    return age < 0xFFFFu;
}

void init_picture_cache(void)
{
    unsigned i;

    for (i = 0; i < 128; i++) {
        picture_cache[i].spr = sprite_init();
        picture_cache[i].age = 0;
        picture_cache[i].pal = 0;
    }
    picture_cache_owner = mem_add_owner(picture_cache_purge, dat_0acd50);
}

struct sprite *get_cached_picture(unsigned id, unsigned count)
{
    struct picture_cache_entry *e, *best;
    unsigned i;
    int j, oldest;

    if (!picture_cache_owner)
        init_picture_cache();
    for (j = 0; j < 128; j++)
        picture_cache[j].age++;
    for (e = picture_cache, i = 0; i < 128; i++, e++) {
        best = e;
        if (id == e->spr.id && count == e->spr.used) {
            e->age = 0;
            if (e->pal) {
                memcpy(palette_lut + e->pal_first, e->pal, e->pal_count);
                palette_dirty = 1;
            }
            goto done;
        }
    }
    best = picture_cache;
    oldest = 0;
    for (e = picture_cache, i = 0; i < 128; i++, e++) {
        if (e->spr.used == 0) {
            best = e;
            break;
        }
        if (e->age > oldest) {
            oldest = e->age;
            best = e;
        }
    }
    picture_cache_free_entry(best);
    load_sprite_sequence(&best->spr, id, count, 1);
    if (best->spr.used == 1 && picture_header.has_palette) {
        best->pal = malloc(picture_palette.count);
        memcpy(best->pal, palette_lut + picture_palette.first, picture_palette.count);
        best->pal_first = picture_palette.first;
        best->pal_count = picture_palette.count;
    }
done:
    return &best->spr;
}

void picture_cache_flush(void)
{
    unsigned i;

    for (i = 0; i < 128; i++)
        picture_cache_free_entry(&picture_cache[i]);
}
