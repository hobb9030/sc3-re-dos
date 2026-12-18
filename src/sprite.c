/* Pictures and sprites, SC3.EXE 0x63880-0x63ED2 (start of the module): graphics
   start-up and shutdown, picture packs (asset files with an index of pictures),
   the palette fade queue, the drawing origin, an empty sprite. The module goes
   on in wip/sprfree.c, sprload.c, wip/sprseq.c and sprdraw.c. */
#include "sprite.h"

void graphics_startup(void)
{
    init_graphics(ini_get_fallback(dat_0abce8, 1, 0, 0));
    init_mouse();
    if (ini_get_fallback(dat_0abcf0, 0, 0, 0) == 1)
        palette_fade_timer_start();
    init_text_system();
    text_contexts_reset();
}

void graphics_shutdown(int restore)
{
    text_contexts_close(0);
    font_cache_free_all();
    graphics_close(restore);
}

void init_graphics(short mode)
{
    int i;
    int m;

    m = mode;
    if (m < 3)
        m = 5;
    set_graphics_mode(m);
    for (i = 0; i < 3; i++) {
        picture_packs[i].age = 0;
        picture_packs[i].id = -1;
        picture_packs[i].file = 0;
        picture_packs[i].count = 0;
        picture_packs[i].index = 0;
    }
}

void graphics_close(int restore)
{
    int i;

    for (i = 0; i < 3; i++) {
        picture_packs[i].age = 0;
        picture_packs[i].id = -1;
        if (picture_packs[i].file != 0) {
            file_close(picture_packs[i].file);
            picture_packs[i].file = 0;
        }
        picture_packs[i].count = 0;
        mem_free(picture_packs[i].index);
        picture_packs[i].index = 0;
    }
    if (restore)
        restore_text_mode();
}

int open_picture_pack(int id)
{
    int i;
    int best;

    for (i = 0; i < 3; i++)
        picture_packs[i].age++;
    i = 0;
    while (i < 3) {
        if (id == picture_packs[i].id) {
            picture_file = picture_packs[i].file;
            picture_packs[i].age = 0;
            picture_pack = &picture_packs[i];
            return 1;
        }
        i++;
    }
    best = picture_packs[0].age;
    picture_pack = &picture_packs[0];
    for (i = 1; i < 3; i++) {
        if (picture_packs[i].age > best) {
            best = picture_packs[i].age;
            picture_pack = &picture_packs[i];
        }
    }
    if (picture_pack->file != 0) {
        file_close(picture_pack->file);
        picture_pack->file = 0;
        picture_pack->age = 0;
        picture_pack->id = -1;
        picture_pack->count = 0;
        mem_free(picture_pack->index);
        picture_pack->index = 0;
    }
    if ((picture_file = open_asset_file(0, id)) == 0)
        return 0;
    read_handle(picture_file, &picture_pack->count, 2);
    picture_pack->index = mem_alloc(picture_pack->count * sizeof(struct picture_entry));
    mem_set_owner(picture_pack->index, 7);
    if (picture_pack->index == 0) {
        file_close(picture_file);
        picture_pack->count = 0;
        return 0;
    }
    file_read(picture_file, *picture_pack->index, picture_pack->count * sizeof(struct picture_entry));
    picture_pack->id = id;
    picture_pack->age = 0;
    picture_pack->file = picture_file;
    return 1;
}

int read_picture_header(int id)
{
    if (!open_picture_pack((unsigned short)(id >> 16)))
        return 0;
    if ((unsigned short)id >= picture_pack->count)
        return 0;
    picture_header = (*picture_pack->index)[(unsigned short)id];
    seek_asset(picture_file, picture_header.offset);
    if (picture_header.has_palette) {
        file_read(picture_file, &picture_palette, 4);
        if (picture_palette.count) {
            file_read(picture_file, palette_lut + picture_palette.first, picture_palette.count);
            palette_dirty = 1;
        }
    }
    return 1;
}

void palette_fade_queue_set(char from, char to, int fn, int slot)
{
    if (slot >= 0 && slot < 4) {
        palette_fade_queue[slot].next = fn;
        palette_fade_queue[slot].next_from = from;
        palette_fade_queue[slot].next_to = to;
    }
}

void reset_palette_fade_queue(void)
{
    int i;

    palette_fade_step = 0;
    for (i = 0; i < 4; i++) {
        palette_fade_queue[i].fn = 0;
        palette_fade_queue[i].next = 0;
    }
}

void palette_set_defaults(void)
{
    int i;

    for (i = 0; i < 0x30; i++)
        palette_lut[i] = i / 3 * 63 / 15;
    palette_lut[0x2E8] = 0x3F;
    palette_lut[0x2E9] = 0x3C;
    palette_lut[0x2EA] = 0;
    palette_lut[0x2FA] = 0x10;
    palette_lut[0x2FB] = 0x10;
    palette_lut[0x2FC] = 0x10;
    palette_lut[0x2FD] = 0x3F;
    palette_lut[0x2FE] = 0x3F;
    palette_lut[0x2FF] = 0x3F;
    palette_dirty = 1;
}

void commit_palette(void)
{
    int i;
    int active;

    palette_fade_step = 0;
    if (palette_dirty) {
        palette_dirty = 0;
        if (palette_black)
            fade_in_palette(palette_lut, 4);
        else
            set_palette(palette_lut);
        memcpy(palette_shown, palette_lut, 768);
    }
    active = 0;
    for (i = 0; i < 4; i++) {
        palette_fade_queue[i].f0 = 0;
        palette_fade_queue[i].fn = palette_fade_queue[i].next;
        palette_fade_queue[i].from = palette_fade_queue[i].next_from;
        palette_fade_queue[i].to = palette_fade_queue[i].next_to;
        palette_fade_queue[i].next = 0;
        if (palette_fade_queue[i].fn)
            active = 1;
    }
    palette_fade_step = active;
}

void push_draw_origin(short x, short y)
{
    draw_saved_x = draw_x;
    draw_saved_y = draw_y;
    draw_x = x;
    draw_y = y;
}

void pop_draw_origin(void)
{
    draw_x = draw_saved_x;
    draw_y = draw_saved_y;
}

void set_draw_origin(short x, short y)
{
    draw_x = x;
    draw_y = y;
}

void set_draw_origin_ctx(int ctx)
{
    int x, y;

    if (ctx < 0) {
        draw_x = 0;
        draw_y = 0;
    } else {
        text_context_get_origin(ctx, &x, &y);
        draw_x = x;
        draw_y = y;
    }
}

struct sprite sprite_init(void)
{
    struct sprite s;

    s.magic = SPRITE_MAGIC;
    s.id = 0;
    s.used = 0;
    s.cur = 0;
    s.frames = 0;
    memset(&s.surf, 0, sizeof(s.surf));
    s.mode = 0;
    return s;
}
