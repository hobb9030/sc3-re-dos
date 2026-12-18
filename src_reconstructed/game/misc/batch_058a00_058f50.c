/* ==================================================================
 * src_reconstructed/game/misc/batch_058a00_058f50.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00058a00@00058a00, FUN_00058a20@00058a20, FUN_00058a30@00058a30, FUN_00058a40@00058a40, FUN_00058a50@00058a50, FUN_00058a70@00058a70, FUN_00058a90@00058a90, FUN_00058ab0@00058ab0, FUN_00058ad0@00058ad0, FUN_00058bd0@00058bd0, FUN_00058d50@00058d50, FUN_00058dd0@00058dd0, FUN_00058de0@00058de0, FUN_00058e10@00058e10, FUN_00058e30@00058e30, FUN_00058e40@00058e40, FUN_00058e50@00058e50, FUN_00058e70@00058e70, FUN_00058ea0@00058ea0, FUN_00058eb0@00058eb0, FUN_00058ed0@00058ed0, FUN_00058ef0@00058ef0, FUN_00058f30@00058f30, FUN_00058f40@00058f40, FUN_00058f50@00058f50
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00058a00 @ 0x00058a00  size=32 ---- */
int FUN_00058a00(void)

{
  return (DAT_000b489f != '\0') + 0x11d;
}

/* ---- FUN_00058a20 @ 0x00058a20  size=1 ---- */
void FUN_00058a20(void)

{
  return;
}

/* ---- FUN_00058a30 @ 0x00058a30  size=8 ---- */
void FUN_00058a30(void)

{
  DAT_000b489e = 1;
  return;
}

/* ---- FUN_00058a40 @ 0x00058a40  size=8 ---- */
void FUN_00058a40(void)

{
  DAT_000b489f = 1;
  return;
}

/* ---- FUN_00058a50 @ 0x00058a50  size=20 ---- */
void FUN_00058a50(void)

{
  planet_mark_explored(0x159);
  planet_mark_explored(0x156);
  return;
}

/* ---- FUN_00058a70 @ 0x00058a70  size=22 ---- */
void FUN_00058a70(void)

{
  object_mark_used('A');
  digsite_special_reset();
  DAT_000b48a4 = DAT_000b48a4 + 1;
  return;
}

/* ---- FUN_00058a90 @ 0x00058a90  size=17 ---- */
void FUN_00058a90(void)

{
  FUN_00012630();
  DAT_000b48a8 = 1;
  dialog_end();
  return;
}

/* ---- FUN_00058ab0 @ 0x00058ab0  size=25 ---- */
void FUN_00058ab0(void)

{
  race_set_class('\x02','\0');
  object_mark_used('A');
  return;
}

/* ---- FUN_00058ad0 @ 0x00058ad0  size=10 ---- */
void FUN_00058ad0(void)

{
  race_set_met('\x02');
  return;
}

/* ---- FUN_00058bd0 @ 0x00058bd0  size=377 ---- */
void FUN_00058bd0(void)

{
  bool bVar1;
  char cVar2;
  
  choice_set_selected(0x80e6,4,DAT_000b48dd);
  bVar1 = choice_is_asked(0x80e6,5);
  if ((bVar1) || (DAT_000b4885 == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x80e6,5,cVar2);
  bVar1 = choice_is_asked(0x80e6,6);
  if ((bVar1) || (DAT_000b48d1 == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x80e6,6,cVar2);
  bVar1 = choice_is_asked(0x80e6,7);
  if ((bVar1) || (DAT_000b48b0 == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x80e6,7,cVar2);
  bVar1 = choice_is_asked(0x80e6,8);
  if ((bVar1) || (DAT_000b4883 == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x80e6,8,cVar2);
  choice_set_selected(0x80e6,10,DAT_000b48aa);
  bVar1 = choice_is_asked(0x80e6,9);
  if ((((bVar1) || (DAT_000b4883 == '\0')) || (DAT_000b488c == '\0')) ||
     ((DAT_000b48b1 == '\0' || (DAT_000b48aa != '\0')))) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x80e6,9,cVar2);
  bVar1 = object_test_flag('c',0x10);
  choice_set_selected(0x810d,9,bVar1);
  return;
}

/* ---- FUN_00058d50 @ 0x00058d50  size=78 ---- */
void FUN_00058d50(void)

{
  int iVar1;
  
  if (DAT_000b48af != 0) {
    iVar1 = 0;
    do {
      if (DAT_000b48b2 == *(short *)((int)&DAT_000dba20 + iVar1)) {
        if (DAT_000b48b2 == 0x157) {
          DAT_000b48af = (byte)*(short *)((int)&DAT_000dba20 + iVar1) ^ 0x57;
        }
        else {
          DAT_000b48b2 = *(short *)((int)&DAT_000dba22 + iVar1);
        }
      }
      iVar1 = iVar1 + 2;
    } while (iVar1 != 0xe);
  }
  return;
}

/* ---- FUN_00058dd0 @ 0x00058dd0  size=8 ---- */
void FUN_00058dd0(void)

{
  DAT_000b48ae = 1;
  return;
}

/* ---- FUN_00058de0 @ 0x00058de0  size=38 ---- */
void FUN_00058de0(void)

{
  int iVar1;
  
  object_consume('T');
  queue_schedule_event(0x11d40,0x14);
  iVar1 = encounter_get_fleet();
  fleet_destroy(iVar1);
  return;
}

/* ---- FUN_00058e10 @ 0x00058e10  size=28 ---- */
void FUN_00058e10(void)

{
  int iVar1;
  
  queue_schedule_event(0x11d40,10);
  iVar1 = encounter_get_fleet();
  fleet_destroy(iVar1);
  return;
}

/* ---- FUN_00058e30 @ 0x00058e30  size=8 ---- */
void FUN_00058e30(void)

{
  DAT_000b48b1 = 1;
  return;
}

/* ---- FUN_00058e40 @ 0x00058e40  size=8 ---- */
void FUN_00058e40(void)

{
  DAT_000b48aa = 1;
  return;
}

/* ---- FUN_00058e50 @ 0x00058e50  size=28 ---- */
void FUN_00058e50(void)

{
  object_consume('8');
  queue_schedule_event(0x11010,0x14);
  return;
}

/* ---- FUN_00058e70 @ 0x00058e70  size=48 ---- */
void FUN_00058e70(ushort param_1,short param_2)

{
  if (param_2 == 9) {
    choice_set_selected(param_1,9,'\0');
    choice_set_selected(param_1,10,'\x01');
  }
  return;
}

/* ---- FUN_00058ea0 @ 0x00058ea0  size=10 ---- */
void FUN_00058ea0(void)

{
  object_consume('U');
  return;
}

/* ---- FUN_00058eb0 @ 0x00058eb0  size=23 ---- */
int FUN_00058eb0(void)

{
  return (DAT_000b4854 == 0x17c) + 0x80c9;
}

/* ---- FUN_00058ed0 @ 0x00058ed0  size=26 ---- */
int FUN_00058ed0(void)

{
  undefined4 uVar1;
  
  uVar1 = object_is_absent('c');
  return ((char)uVar1 == '\0') + 0x263;
}

/* ---- FUN_00058ef0 @ 0x00058ef0  size=59 ---- */
void FUN_00058ef0(void)

{
  int iVar1;
  
  dialog_clip_play(0x262);
  FUN_00013cb0();
  set_viewport(0,0);
  show_message_by_id(0x392);
  FUN_00013cf0();
  iVar1 = encounter_get_fleet();
  fleet_destroy(iVar1);
  DAT_000b48aa = 1;
  return;
}

/* ---- FUN_00058f30 @ 0x00058f30  size=8 ---- */
void FUN_00058f30(void)

{
  DAT_000b48ac = 1;
  return;
}

/* ---- FUN_00058f40 @ 0x00058f40  size=8 ---- */
void FUN_00058f40(void)

{
  DAT_000b48ab = 1;
  return;
}

/* ---- FUN_00058f50 @ 0x00058f50  size=8 ---- */
void FUN_00058f50(void)

{
  DAT_000b4891 = 1;
  return;
}
