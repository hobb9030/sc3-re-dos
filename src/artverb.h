/* Verbs of the artifacts and devices, SC3.EXE 0x29C30-0x2B52F.

   A verb handler takes a mode: 0 asks whether the verb is available and returns the text of
   its menu entry (or 0), 1 performs it (returns 0). "examine" verbs print a description. */

#ifndef ARTVERB_H
#define ARTVERB_H

#pragma pack(1)
struct ship {
    unsigned char type;             /* +0x00 */
    unsigned char state;            /* +0x01 */
    char pad2;
    unsigned char kind;             /* +0x03 */
    struct ship *next;              /* +0x04 */
};

struct fleet {
    short system;                   /* +0x00 */
    char pad2[0x2A];
    struct ship *ships;             /* +0x2C */
};

struct colony {
    short planet;                   /* +0x00 */
    char pad2[7];
    char side;                      /* +0x09 */
    char padA[6];
    short pop;                      /* +0x10 */
};

struct object_amount {
    char pad[0x0A];
    int amount;                     /* +0x0A */
};

struct effect {                     /* 6 bytes */
    signed char object;
    signed char race;
    int value;
};
#pragma pack()

extern short current_system, orbit_planet;
extern char dat_0b4883, dat_0b4884, dat_0b4886, dat_0b4899, dat_0b489a, dat_0b489b, dat_0b48ad, dat_0b48b4,
    dat_0b48c8, dat_0b48d0, dat_0b48e1, dat_0b490a;
extern signed char menu_object;              /* the object being examined */
extern struct effect dat_0b5a18[20];
extern char *dat_0b35cc[];                  /* race names */
extern char dat_0e5750[];                   /* text buffer */
/* texts */
extern char dat_0a7118[], dat_0a7120[], dat_0a713c[], dat_0a7144[], dat_0a7250[], dat_0a728c[],
    dat_0a7298[], dat_0a72a4[], dat_0a72e8[], dat_0a7344[], dat_0a73a8[], dat_0a73b4[],
    dat_0a73c0[], dat_0a7410[], dat_0a74f4[], dat_0a7540[], dat_0a7548[], dat_0a7558[],
    dat_0a756c[], dat_0a75bc[], dat_0a7604[], dat_0a763c[], dat_0a7660[], dat_0a76c4[],
    dat_0a76c8[], dat_0a76d0[], dat_0a76d8[], dat_0a7740[], dat_0a778c[], dat_0a77d4[],
    dat_0a77f4[], dat_0a7988[], dat_0a7a04[], dat_0a7a50[], dat_0a7a80[], dat_0a7a8c[],
    dat_0a7a98[], dat_0a7ad4[], dat_0a7b8c[], dat_0a7bd8[], dat_0a7bec[], dat_0a7cf4[],
    dat_0a7d10[], dat_0a7d2c[], dat_0a7d88[], dat_0a7ebc[], dat_0a7ed8[], dat_0a7f0c[],
    dat_0a7f10[], dat_0a7f18[], dat_0a7ffc[], dat_0a80ac[], dat_0a8100[], dat_0a8120[],
    dat_0a8174[], dat_0a818c[], dat_0a81f8[], dat_0a8248[], dat_0a8254[], dat_0a8260[],
    dat_0a826c[], dat_0a8274[], dat_0a82c8[], dat_0a82d0[], dat_0a82d8[], dat_0a83c8[],
    dat_0a842c[], dat_0a8444[], dat_0a8458[], dat_0a846c[], dat_0a8478[], dat_0a84d8[],
    dat_0a84f0[], dat_0a85c8[], dat_0a85dc[], dat_0a85e8[], dat_0a863c[], dat_0a8670[],
    dat_0a869c[], dat_0a86e4[], dat_0a86f0[], dat_0a86fc[];

void text_printf(char *fmt, ...);
int sprintf(char *buf, char *fmt, ...);
void race_dialog_start(signed char race, unsigned short node);
void dialog_run_nested(signed char race, unsigned short node);
int  sub_015fd0(int ticks);                 /* waits for the ticks or, with 0, for an event */
void game_over_screen(char *text);
char race_test_flag(signed char r, unsigned short flag);
void race_set_flag(signed char r, unsigned short flag, char on);
void race_set_class(signed char r, signed char cls);
char race_met_enough(void);
struct object_amount *object_get(signed char o);
void object_set_flag(signed char o, unsigned short flag, char on);
char object_test_flag(signed char o, unsigned short flag);
char object_is_absent(signed char o);
void object_consume(signed char o);
void object_mark_used(signed char o);
void object_assign_to_planet(short planet, signed char o);
char res_dispatch(unsigned char k, unsigned char arg);
void planet_set_flag(int planet, int flag, int on);
char planet_test_flag(int planet, int flag);
short planet_get_system(int planet);
struct ship *fleet_ship_next(int fleet, struct ship *prev);
int  fleet_count(void);
struct fleet *fleet_get(int n);
signed char fleet_get_ship_race(int n);
void fleet_set_side(int n, signed char side);
int  fleet_get_or_create(short planet, signed char side);
void fleet_add_ship(int fleet, char type, int n);
struct colony *colony_find(int n);
void colony_set_race(int planet, int race);
void colony_reset_priority(int colony, int priority);
void colony_set_rate_all_race(int race, int a, int b);
char colony_can_host_object(int planet);
char sub_011fb0(void);
void interface_push(void);
void interface_pop(void);
char interface_is_running(void);
void encounter_start_dialog(int n);
void sub_013cb0(void);
void sub_013cf0(void);
void set_viewport(int x, int y);
void show_message_by_id(int id);
void queue_schedule_event(void (*fn)(void), int delay);
void queue_cancel_event(void (*fn)(void));
void sub_012960(void);
void sub_012360(void);
void sub_0122d0(void);
void sub_012cd0(void);

char fleet_has_ship_type_14(void);
char *obj_verb_icom_examine(unsigned char mode);
char *obj_verb_icom_talk(unsigned char mode);
void assemble_sentience_collector(void);
char *obj_verb_ebon_hinge_examine(unsigned char mode);
char *obj_verb_ebon_hinge_assemble(unsigned char mode);
char *obj_verb_thresher_examine(unsigned char mode);
char *obj_verb_thresher_assemble(unsigned char mode);
char *obj_verb_collator_examine(unsigned char mode);
char *sub_029e70(unsigned char mode);
char *sub_029ed0(unsigned char mode);
char *sub_029f00(unsigned char mode);
char *sub_029f60(unsigned char mode);
char *sub_029f90(unsigned char mode);
void repair_ultron(void);
char *obj_verb_sheath_examine(unsigned char mode);
char *obj_verb_ultron_fix(unsigned char mode);
char *obj_verb_flange_examine(unsigned char mode);
char *sub_02a1d0(unsigned char mode);
char *obj_verb_crystal_examine(unsigned char mode);
char *sub_02a260(unsigned char mode);
char *sub_02a2c0(unsigned char mode);
char *sub_02a2f0(unsigned char mode);
char *sub_02a320(unsigned char mode);
char *sub_02a350(unsigned char mode);
char *sub_02a3c0(unsigned char mode);
char *artifact_revive(unsigned char mode);
char *sub_02a480(unsigned char mode);
char *sub_02a4b0(unsigned char mode);
char *sub_02a4e0(unsigned char mode);
char *sub_02a510(unsigned char mode);
char *sub_02a530(unsigned char mode);
char *sub_02a570(unsigned char mode);
char *sub_02a5e0(unsigned char mode);
char *sub_02a620(unsigned char mode);
char *sub_02a650(unsigned char mode);
char *sub_02a6c0(unsigned char mode);
char *sub_02a6f0(unsigned char mode);
void artifact_skim_rainbow_world(void);
char *sub_02a770(unsigned char mode);
char *sub_02a7a0(unsigned char mode);
char *sub_02a820(unsigned char mode);
char *sub_02a850(unsigned char mode);
char *sub_02a8d0(unsigned char mode);
char *sub_02a910(unsigned char mode);
char *artifact_activate_mmrnmhrm_device(unsigned char mode);
char *sub_02aa60(unsigned char mode);
char *ultron_repair(unsigned char mode);
char *sub_02abd0(unsigned char mode);
void sub_02ac00(void);
char *sub_02ac30(unsigned char mode);
char *sub_02ac70(unsigned char mode);
char *sub_02aca0(unsigned char mode);
char *sub_02ace0(unsigned char mode);
char *sub_02ad10(unsigned char mode);
char *sub_02ad40(unsigned char mode);
char *sub_02ae20(unsigned char mode);
char *sub_02ae50(unsigned char mode);
char *artifact_jettison(unsigned char mode);
char *sub_02af20(unsigned char mode);
char *artifact_power_toggle(unsigned char mode);
char *sub_02b030(unsigned char mode);
char *artifact_launch_larvacide(unsigned char mode);
char *sub_02b0c0(unsigned char mode);
char *artifact_use_serum(unsigned char mode);
char *sub_02b190(unsigned char mode);
char *sub_02b1e0(unsigned char mode);
char *artifact_transport_ortog(unsigned char mode);
char *sub_02b290(unsigned char mode);
char *sub_02b2e0(unsigned char mode);
char *artifact_transport_to_surface(unsigned char mode);
char *sub_02b360(unsigned char mode);
char *artifact_discharge_sentience(unsigned char mode);
char *artifact_examine_effects(unsigned char mode);
char *artifact_research_at_colony(unsigned char mode);

#endif
