/* Save and load dialogs, drafts: ui_confirm_yes_no (0x171B0: esi/edi swapped, the original
   keeps both parameters on the stack), enum_save_files (0x17430: the order of the 4-byte stack
   slots), ui_select_from_list (0x176A0: the original keeps the selection in ebp and the row
   index copy on the stack), ui_input_name_dialog (0x17A40: two stack slots - y2 and
   size - 1 swapped; key = 0 before maxlen = size - 1 fixed a third; declaration order,
   types and dropping maxlen do not move them). enum_save_files: len and num slots
   swapped; declaration order and the forms of num do not matter.
   Tried (rewrite round, 24.11): ui_input_name_dialog: `len < size - 1` in the loop (maxlen
   dropped) gives the original's hoisted slot for size - 1 at [esp+0x54], but then size and y2
   are swapped (still 6 lines, kept as the more faithful form); 800 random declaration orders
   with and without maxlen, maxlen computed early, short/unsigned types - no gain.
   enum_save_files: `atoi(f.name + len)` without num (hoisted by the compiler) moves the slots
   but leaves len highest; 240 random declaration orders (both forms), block-scoped num/len,
   unsigned/short len, permute.py 8 rounds - no gain. ui_confirm_yes_no: the original keeps
   title on the stack ([ebp-0x10], frame 0x44) and y in edi; 150 declaration orders, y = 0x78
   first, nested calls, permute.py 8 rounds - no gain.
   Tried (wave 4, 24.11): enum_save_files: `*num`/`num[0]` for f.name[len] (worse), num set in
   the loop, `num = f.name; num += len`, `&f.name[len]`, for(;;) instead of do/while, len/num
   swapped (rotates 5 slots: not a tie), num/n/h/e/i declared in inner blocks (480 combos) -
   no gain. ui_input_name_dialog: `size--; len < size` puts size and y2 right but drops the
   hoisted slot of size - 1 (4 lines, frame 0x60); maxlen = size - 1 / --size / size-- forms
   (8) - worse; list in an inner block (same 6), 720 declaration orders with it, every subset
   of the locals in an inner block (63), x/ev in the do-block - no gain; permute.py 8 rounds -
   no gain. ui_confirm_yes_no: with `key = 0; sel = -1;` at the top both parameters stay on
   the stack as in the original and with the order ev, depth, key, sel, save, y the slots
   match (21 lines, but the two stores moved; not kept); `y = 0x78` at the top gives the
   original registers (y edi, key esi; 3 lines by shape) but costs a `mov edi, 0x78` and swaps
   the text/title slots; 2160 declaration orders x 3 init placements - no gain over 27.
   ui_select_from_list: rewritten from the asm, 364 -> 232 lines (--exact): no j copy (the
   original keeps a copy of i on the stack, but with j the selection never gets ebp).
   equiv.py 200 runs: equivalent (41%: the event loop hits the limit). Left: sel in memory
   (orig ebp), list[i]/list[sel] are strength-reduced/hoisted here, not in the original.
   Tried: `for (i = top; i < top + rows; ...)` without the guard (225 lines, but the guard
   `rows > 0` is in the original), do/while with i/end set before (6 forms), j/end in inner
   blocks, `j == sel`, 500 random declaration orders - no gain.
   Tried (near round, 24.11): ui_input_name_dialog - an unused label before each statement (34
   places, no change); `maxlen = size - 1` after `key = 0` + all 120 orders of the ints joined in
   one declaration: key right, size/y2/maxlen rotate (7 lines); a copy `lim = size` at the top
   (copy-propagated: back to the y2/size swap, 6); search.py --decls 3000 samples - 6 lines.
   enum_save_files - unused label before each statement (30 places): no change; `path` reused as
   num (worse, 17); search.py --decls --split --climb (4 rounds) - no gain. */
#include "../savedlg.h"

char ui_confirm_yes_no(char *text, char *title)
{
    struct sprite save;
    struct ev ev;
    int sel;
    char depth;
    int y;
    int key;

    push_draw_origin(0, 0);
    load_font(1);
    depth = get_draw_depth();
    if (!depth)
        draw_begin();
    replace_color_rect(0x3C, 0x3C, 0x21A, 0x17D, 0xF, 8);
    save = sprite_init();
    capture_rect(&save, 0, 0x78, 0x27F, cursor_h * 3 + 0x78);
    y = ui_draw_centered_text(0x78, text);
    y = ui_draw_centered_text(y, title);
    ui_draw_centered_text(y, dat_0affb0);
    draw_end();
    mouse_warp(0x13F, cursor_half_h + y);
    sel = -1;
    key = 0;
    do {
        ui_get_event(0xF, (struct ui_event *)&ev);
        switch (ev.type) {
        case 2:
            draw_begin();
            replace_color_rect(0, y, 0x280, cursor_h, 0xE, 0xF);
            if (ev.pos.y >= y && ev.pos.y <= y + cursor_h) {
                sel = ev.pos.x >= 0x140;
                replace_color_rect(ev.pos.x < 0x140 ? 0x136 : 0x142, y, 7, cursor_h, 0xF, 0xE);
            } else
                sel = -1;
            draw_end();
            break;
        case 4:
            if (sel == 0)
                key = 'Y';
            else if (sel == 1)
                key = 'N';
            break;
        case 1:
            key = toupper(ev.key);
            break;
        }
    } while (key != 'Y' && key != 'N');
    play_sfx(0xF22, 1, 0);
    draw_sprite(&save);
    sprite_free(&save);
    pop_draw_origin();
    if (depth)
        draw_begin();
    return key == 'Y';
}

struct save_entry *enum_save_files(char with_new, int size)
{
    struct find_t f;
    int len;
    struct save_entry *list;
    struct save_entry *e;
    int h;
    int n;
    int i;
    unsigned k;
    int count;
    char *num;
    char *path;

    list = malloc(1001 * sizeof(struct save_entry));
    for (k = 0; k < 1001; k++) {
        list[k].n = -1;
        list[k].name = 0;
    }
    path = save_file_find_first();
    len = strlen(save_dir);
    if (with_new) {
        list[0].n = 1000;
        count = 1;
    } else
        count = 0;
    if (_dos_findfirst(path, 0, &f) == 0) {
        num = f.name + len;
        do {
            n = atoi(num);
            if ((signed char)f.name[len] >= '0' && (signed char)f.name[len] <= '9' && n <= 999) {
                for (i = 0; i < count; i++) {
                    if (n > list[i].n) {
                        memmove(&list[i] + 1, &list[i], (count - i) * sizeof(struct save_entry));
                        break;
                    }
                }
                h = open_handle(save_file_name(n), dat_0a5d24);
                if (h != 0) {
                    e = &list[i];
                    e->n = n;
                    e->name = malloc(size);
                    memset(e->name, 0, size);
                    read_handle(h, e->name, size);
                    e->name[size - 1] = 0;
                    count++;
                    close_handle(h);
                }
            }
        } while (_dos_findnext(&f) == 0);
    }
    if (with_new) {
        list[0].n = list[1].n + 1;
        list[0].name = dat_0a5d28;
    }
    return list;
}

int ui_select_from_list(struct save_entry *list)
{
    struct ev ev;
    int rows;
    int end;
    int bottom;
    int last;
    int page;
    int result;
    int top;
    int row_h;
    struct save_entry *p;
    int i;
    int y;
    int sel;

    i = 0;
    p = list;
    for (;;) {
        if (p->n < 0) {
            last = i - 1;
            break;
        }
        i++;
        p++;
        if (i >= 1001)
            break;
    }
    load_font(1);
    row_h = cursor_h + 2;
    rows = 0x17D / row_h;
    if (last < rows)
        bottom = (last + 1) * row_h + 0x3C;
    else
        bottom = 0x1B8;
    mouse_warp(cursor_w * 6 + 0x3C, cursor_half_h + 0x3C);
    top = 0;
    result = 0x3E9;
    page = rows - 1;
    sel = 0;
    do {
        draw_begin();
        y = 0x3C;
        draw_sprite(&ui_dialog_screen_save);
        if (rows > 0) {
            end = top + rows;
            for (i = top; i < end; i++) {
                if (i > last)
                    break;
                if (i == sel && sub_015ae0(ev.pos, 0x3C, 0x3C, 0x255, bottom)) {
                    draw_text_shadowed(0xE, 0x3C, y, list[sel].name);
                    ui_list_sel_y = y;
                } else
                    draw_text_shadowed(0xF, 0x3C, y, list[i].name);
                y += row_h;
            }
        }
        draw_end();
        ui_get_event(0xF, (struct ui_event *)&ev);
        switch (ev.type) {
        case 1:
            switch (ev.key) {
            case 0x1B:
                result = -1;
                break;
            case 0xD:
                if (sub_015ae0(ev.pos, 0x3C, 0x3C, 0x255, bottom))
                    result = sel;
                else
                    result = -1;
                break;
            case 0x148:
                if (--sel < 0)
                    sel = 0;
                break;
            case 0x150:
                if (++sel > last)
                    sel = last;
                break;
            case 0x149:
                sel -= page;
                if (sel < 0)
                    sel = 0;
                break;
            case 0x151:
                sel += page;
                if (sel > last)
                    sel = last;
                break;
            }
            break;
        case 4:
            if (ev.key == 1 && sub_015ae0(ev.pos, 0x3C, 0x3C, 0x255, bottom))
                result = sel;
            else
                result = -1;
            break;
        default:
            y = ev.pos.y;
            if (y < 0x3C) {
                if (--sel < 0)
                    sel = 0;
                delay_ticks(0x14);
            } else if (y > 0x1B8) {
                if (++sel > last)
                    sel = last;
                delay_ticks(0x14);
            } else {
                sel = top + (y - 0x3C) / row_h;
                if (sel > last)
                    sel = last;
            }
            break;
        }
        if (sel < top)
            top = sel;
        else if (sel > top + rows - 1)
            top = sel - rows + 1;
        if (ev.type == 1 && sub_015ae0(ev.pos, 0x3C, 0x3C, 0x255, bottom))
            mouse_warp(ev.pos.x, (sel - top) * row_h + 0x3C + cursor_half_h);
    } while (result == 0x3E9);
    play_sfx(0xF22, 1, 0);
    return result;
}

char ui_input_name_dialog(char *name, int size)
{
    struct sprite list;
    int y2;
    struct sprite line;
    int key;
    int x;
    struct ev ev;
    int len;

    load_font(1);
    y2 = ui_list_sel_y + cursor_h;
    draw_begin();
    replace_color_rect(0x3C, 0x3C, 0x21A, 0x17D, 0xF, 8);
    list = sprite_init();
    capture_rect(&list, 0x3C, 0x3C, 0x255, 0x1B8);
    draw_sprite(&ui_dialog_screen_save);
    line = sprite_init();
    capture_rect(&line, 0x3C, ui_list_sel_y, 0x255, y2);
    draw_sprite(&list);
    sprite_free(&list);
    draw_end();
    len = strlen(name);
    key = 0;
    do {
        draw_begin();
        draw_sprite(&line);
        x = text_width(name) + 0x3C;
        draw_text_shadowed(0xE, 0x3C, ui_list_sel_y, name);
        set_color(0xE);
        draw_line(x, y2, x + 8, y2);
        draw_end();
        ui_get_event(0xF, (struct ui_event *)&ev);
        switch (ev.type) {
        case 1:
            key = ev.key;
            if (key == 8 && len > 0)
                name[--len] = 0;
            else if (key >= 0x20 && key <= 0x7F && len < size - 1 && x < 0x255 - cursor_w * 4) {
                name[len++] = key;
                name[len] = 0;
            }
            break;
        case 4:
            if (ev.key == 2) {
                play_sfx(0xF22, 1, 0);
                key = 0x1B;
            }
            break;
        }
    } while (key != 0xD && key != 0x1B);
    sprite_free(&line);
    return key == 0xD;
}
