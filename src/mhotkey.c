/* SC3.EXE 0x3F770-0x3FBDF: melee_hotkey_handler. */
#include "mship.h"

extern char melee_quit, melee_abort, melee_lockstep_off;
extern short link_active;
extern struct mship *melee_fleet[2];
extern struct mship *melee_ship_defs[];
extern char dat_0a96d0[];           /* "Lightning Mode Engaged!" */
extern char dat_0a96e8[];           /* "Lightning Mode Disengaged!" */
extern char dat_0c1978;             /* the radar is drawn */
extern char dat_0c1979;
extern short dat_0c197a;
extern short dat_0c197c;            /* the 3D view is on */
extern short dat_0c197e;
extern short dat_0c1980;            /* the grid of the 3D view */
extern short dat_0c198e;
extern int graphics_mode;

unsigned key_last_code(void);
void key_flush(void);
void melee_redraw_scene(void);
void save_screenshot_pcx(void);
void melee_show_paused(void);
void melee_end(unsigned char reason);
void net_send_abort(void);
void net_send_ready(void);
short net_wait_ready(char master);
char net_exchange_player_device(char send_first, char one_way);
void melee_message_banner(int kind, char *s);
void delay_ticks(int n);
void melee_grid_init(void);
void melee_grid_clear(void);
struct mobj *melee_object_first(void);
void melee_object_free(void *o);
void vec_zero(struct mvec *v);
void melee_spawn_ship(struct mship *s, unsigned short player);

void melee_hotkey_handler(struct mobj *a, struct mobj *b)
{
    void *o;
    char *msg;
    unsigned short side;
    void *input;
    char f;
    char f2;

    switch (key_last_code()) {
    case 0x1B:
        melee_quit = 1;
        melee_redraw_scene();
        key_flush();
        return;
    case 0x1FF:
        save_screenshot_pcx();
        key_flush();
        return;
    case 0x1FE:
        melee_show_paused();
        if (link_active)
            net_send_abort();
        while (key_last_code() == 0x1FE)
            if (!net_wait_ready(1)) {
                melee_end(1);
                melee_abort = 1;
                break;
            }
        if (link_active) {
            net_send_ready();
            net_exchange_player_device(1, 1);
            melee_redraw_scene();
            key_flush();
            return;
        }
        break;
    case 0x5C:
        if (link_active)
            return;
        if (a)
            vec_zero(&a->vel);
        if (b)
            vec_zero(&b->vel);
        return;
    case 0x13E:
        if (link_active)
            goto flush;
        if (!melee_lockstep_off) {
            melee_lockstep_off = 1;
            melee_message_banner(1, dat_0a96d0);
        } else {
            melee_lockstep_off = 0;
            melee_message_banner(1, dat_0a96e8);
        }
        delay_ticks(600);
        key_flush();
        return;
    case 0x13F:
        if (dat_0c197c == 0) {
            dat_0c197a = 0;
            dat_0c197c = 1;
            melee_redraw_scene();
            key_flush();
            return;
        }
        dat_0c197c = 0;
        melee_redraw_scene();
        key_flush();
        return;
    case 0x140:
        dat_0c1980 = dat_0c1980 == 0;
        if (dat_0c197c) {
            if (dat_0c1980)
                melee_grid_init();
            else
                melee_grid_clear();
            melee_redraw_scene();
        }
        key_flush();
        return;
    case 0x141:
        if (dat_0c197c)
            goto flush;
        dat_0c197e = dat_0c197e == 0;
        melee_redraw_scene();
        key_flush();
        return;
    case 0x142:
        dat_0c1979 = dat_0c1979 == 0;
        key_flush();
        return;
    case 0x168:
        dat_0c1978 = dat_0c1978 == 0;
        if (!dat_0c1978)
            goto flush;
        dat_0c198e = 0;
        key_flush();
        return;
    case 0x169:
        if (graphics_mode != 5)
            goto flush;
        dat_0c198e = dat_0c198e == 0;
        melee_redraw_scene();
        key_flush();
        return;
    case 0x170:
        if (link_active)
            goto flush;
        while ((o = melee_object_first()) != 0)
            melee_object_free(o);
        if (melee_fleet[0] && melee_fleet[0]->cls > 0) {
            f = melee_fleet[0]->f1c == 0;
            side = melee_fleet[0]->side;
            input = melee_fleet[0]->input;
            *melee_fleet[0] = *melee_ship_defs[melee_fleet[0]->cls - 1];
            melee_fleet[0]->f1c = f;
            melee_fleet[0]->input = input;
            melee_fleet[0]->side = side;
            melee_spawn_ship(melee_fleet[0], 0);
        }
        melee_spawn_ship(melee_fleet[1], 1);
        break;
    case 0x171:
        if (link_active)
            goto flush;
        while ((o = melee_object_first()) != 0)
            melee_object_free(o);
        melee_spawn_ship(melee_fleet[0], 0);
        if (melee_fleet[1] && melee_fleet[1]->cls > 0) {
            f2 = melee_fleet[1]->f1c == 0;
            input = melee_fleet[1]->input;
            side = melee_fleet[1]->side;
            *melee_fleet[1] = *melee_ship_defs[melee_fleet[1]->cls - 1];
            melee_fleet[1]->f1c = f2;
            melee_fleet[1]->input = input;
            melee_fleet[1]->side = side;
            melee_spawn_ship(melee_fleet[1], 1);
        }
        melee_redraw_scene();
        key_flush();
        return;
    default:
        return;
    }
    melee_redraw_scene();
flush:
    key_flush();
}
