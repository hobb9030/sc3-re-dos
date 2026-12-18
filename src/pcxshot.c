/* SC3.EXE 0x64AB0-0x64C4F (see pcx.h): beep, screenshot, poll_event. */
#include "pcx.h"

void pc_speaker_beep(int divisor, int ticks)
{
    outp(0x61, inp(0x61) | 3);
    outp(0x43, 0xB6);
    outp(0x42, divisor);
    outp(0x42, divisor >> 8);
    delay_ticks(ticks);
    outp(0x61, inp(0x61) & 0xFC);
}

void save_screenshot_pcx(void)
{
    char name[0x90];
    struct sprite s;
    int i, ok;

    for (i = 0; i < 100; i++) {
        sprintf(name, dat_0abcfc, i);
        if (!file_exists(name))
            break;
    }
    s = sprite_init();
    push_draw_origin(0, 0);
    ok = capture_rect(&s, 0, 0, 0x27F, 0x1DF);
    if (ok) {
        mem_lock((unsigned *)s.surf.pixels);
        ok = write_pcx_file(name, *s.surf.pixels, (signed char *)palette_lut, 0x280, 0x1E0);
        mem_unlock((unsigned *)s.surf.pixels);
        sprite_free(&s);
    }
    pop_draw_origin();
    if (ok) {
        pc_speaker_beep(0x4A9, 0x4B);
        delay_ticks(0x19);
        pc_speaker_beep(0x297, 0x4B);
    } else
        pc_speaker_beep(0x2E9D, 0xFA);
}

int poll_event(void)
{
    int c;

    if (key_pressed()) {
        c = key_get();
        if (c != 0x1FF) {
            key_unget(c);
            return 1;
        }
        save_screenshot_pcx();
        return 0;
    }
    switch ((unsigned)mouse_buttons()) {
    case 1:
        key_unget(' ');
        return 1;
    case 2:
        key_unget(0x1B);
        return 1;
    }
    return 0;
}
