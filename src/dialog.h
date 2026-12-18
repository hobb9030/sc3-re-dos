/* Race dialogs: helpers shared by the per-race dialog modules (dlgNN.c). */
#ifndef DIALOG_H
#define DIALOG_H

void choice_set_selected(int list, int item, unsigned char on);
char race_test_flag(int race, int flag);
char race_get_class(int race);
void dialog_run_tree(unsigned short node);
void race_set_flag(int race, int flag, int on);
void race_set_met(int race);
void queue_schedule_event(void (*fn)(void), int delay);
void race_set_class(int race, int cls);
char planet_test_flag(int planet, unsigned flag);
void planet_set_flag(int planet, int flag, int on);
void planet_mark_explored(int planet);
char system_test_flag(int system, unsigned flag);
void system_set_flag(int system, int flag, int on);
void system_mark_visited(int system);
char object_is_absent(int object);
char encounter_is_none(void);
char encounter_get_flag(void);
char encounter_is_active(void);
void object_set_flag(int object, int flag, int on);
char race_is_met(int race);
char choice_is_asked(unsigned short list, unsigned short item);
int  choice_is_valid(unsigned short list, unsigned short item);
void object_mark_used(int object);
void digsite_special_reset(void);
void dialog_end(void);
void *encounter_get_fleet(void);
char encounter_is_pending(void);
char fleet_test_flag(void *fleet, unsigned flag);
void fleet_destroy(void *fleet);
char object_test_flag(int object, unsigned short flag);
void object_consume(int object);
void dialog_clip_play(int clip);
void set_viewport(short x, short y);
void show_message_by_id(int id);
char colony_test_flag(int colony, unsigned flag);
void colony_set_flag(int colony, int flag, int on);
char colony_get_side(int colony);
char colony_get_race(int colony);
char fleet_get_side(void *fleet);
char fleet_get_ship_race(void *fleet);
char can_afford(int colony);
int  cost_get(int colony);
void ru_spend(int race);
void dialog_end_and_fight(void);
void dialog_end_game_over(void);
void event_icom_gameover(void);
short race_get_dialog_node(int race);
short dialog_portrait_index(int race, int node);
void dialog_draw_portrait(int portrait);
void colony_reset_priority(int colony, int priority);
short digsite_find_by_planet(int planet);
void *system_get(int system);
char fleet_has_ship_of_race(int fleet, int race);
char queue_is_scheduled(void (*fn)(void));
void queue_cancel_event(void (*fn)(void));
void colony_adjust_rate_all_race(int race, int delta);
void fleet_set_flag(void *fleet, int flag, int on);
void digsite_set_flag(int digsite, int flag, int on);
int  sub_06171c(void);                  /* random number */

struct object_rec {         /* partial: the record of object_get() */
    char     pad[10];
    unsigned amount;        /* +0x0A */
};
struct object_rec *object_get(int object);

struct voice_map {          /* dialog node -> voice clip */
    unsigned short node;
    unsigned short voice;
};

#endif
