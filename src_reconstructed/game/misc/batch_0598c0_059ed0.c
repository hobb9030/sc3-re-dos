/* ==================================================================
 * src_reconstructed/game/misc/batch_0598c0_059ed0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_000598c0@000598c0, FUN_000598d0@000598d0, FUN_00059900@00059900, FUN_00059920@00059920, FUN_00059940@00059940, FUN_00059950@00059950, FUN_00059960@00059960, FUN_00059970@00059970, FUN_00059980@00059980, FUN_000599a0@000599a0, FUN_000599b0@000599b0, FUN_000599c0@000599c0, FUN_000599e0@000599e0, FUN_00059b30@00059b30, FUN_00059d40@00059d40, FUN_00059d60@00059d60, FUN_00059db0@00059db0, FUN_00059dc0@00059dc0, FUN_00059dd0@00059dd0, FUN_00059e00@00059e00, FUN_00059e20@00059e20, FUN_00059e50@00059e50, FUN_00059e60@00059e60, FUN_00059ec0@00059ec0, FUN_00059ed0@00059ed0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_000598c0 @ 0x000598c0  size=8 ---- */
void FUN_000598c0(void)

{
  DAT_000b48cd = 1;
  return;
}

/* ---- FUN_000598d0 @ 0x000598d0  size=35 ---- */
void FUN_000598d0(ushort param_1,ushort param_2)

{
  if ((param_2 < 2) || ((2 < param_2 && (param_2 != 8)))) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_00059900 @ 0x00059900  size=17 ---- */
void FUN_00059900(void)

{
  DAT_000b48ca = 1;
  planet_mark_explored(0x5c);
  return;
}

/* ---- FUN_00059920 @ 0x00059920  size=32 ---- */
void FUN_00059920(ushort param_1,ushort param_2)

{
  if ((param_2 != 0) && (param_2 != 2)) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_00059940 @ 0x00059940  size=14 ---- */
void FUN_00059940(void)

{
  DAT_000b4856 = 0xb;
  dialog_end_game_over();
  return;
}

/* ---- FUN_00059950 @ 0x00059950  size=8 ---- */
void FUN_00059950(void)

{
  DAT_000b48c8 = 1;
  return;
}

/* ---- FUN_00059960 @ 0x00059960  size=8 ---- */
void FUN_00059960(void)

{
  DAT_000b48a1 = 1;
  return;
}

/* ---- FUN_00059970 @ 0x00059970  size=8 ---- */
void FUN_00059970(void)

{
  DAT_000b48cb = 1;
  return;
}

/* ---- FUN_00059980 @ 0x00059980  size=27 ---- */
void FUN_00059980(ushort param_1,short param_2)

{
  if (param_2 == 1) {
    choice_set_selected(param_1,1,'\0');
  }
  return;
}

/* ---- FUN_000599a0 @ 0x000599a0  size=15 ---- */
void FUN_000599a0(void)

{
  race_set_class('\x06','\0');
  return;
}

/* ---- FUN_000599b0 @ 0x000599b0  size=10 ---- */
void FUN_000599b0(void)

{
  race_set_met('\x06');
  return;
}

/* ---- FUN_000599c0 @ 0x000599c0  size=31 ---- */
undefined4 FUN_000599c0(void)

{
  bool bVar1;
  
  bVar1 = choice_is_asked(0x33c,0);
  if (bVar1) {
    return 0x33e;
  }
  return 0x33c;
}

/* ---- FUN_000599e0 @ 0x000599e0  size=8 ---- */
void FUN_000599e0(void)

{
  DAT_000b4881 = 1;
  return;
}

/* ---- FUN_00059b30 @ 0x00059b30  size=478 ---- */
void FUN_00059b30(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  uint uVar4;
  int iVar5;
  
  choice_set_selected(0x8206,5,DAT_000b48b0);
  if (DAT_000b48b0 == '\0') {
LAB_00059b69:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x8207,2);
    if (bVar1) goto LAB_00059b69;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8207,2,cVar2);
  if (DAT_000b48b0 == '\0') {
LAB_00059b9e:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x8207,2);
    if (!bVar1) goto LAB_00059b9e;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8207,3,cVar2);
  choice_set_selected(0x8207,4,DAT_000b48b0);
  uVar3 = object_is_absent('V');
  if ((char)uVar3 == '\0') {
LAB_00059bea:
    cVar2 = '\0';
  }
  else {
    uVar3 = object_is_absent('Q');
    if ((char)uVar3 != '\0') goto LAB_00059bea;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8207,5,cVar2);
  uVar3 = object_is_absent('Q');
  choice_set_selected(0x8207,6,(char)uVar3);
  uVar4 = race_test_flag('\x14',1);
  choice_set_selected(0x8224,0,(char)uVar4 == '\0');
  uVar3 = object_is_absent('^');
  if ((char)uVar3 == '\0') {
LAB_00059c60:
    cVar2 = '\0';
  }
  else {
    uVar3 = race_is_met('\b');
    if ((char)uVar3 != '\0') goto LAB_00059c60;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8240,0,cVar2);
  cVar2 = race_get_class('\b');
  if (cVar2 == '\0') {
    uVar4 = race_test_flag('\x12',1);
    if ((char)uVar4 != '\0') {
      cVar2 = '\x01';
      goto LAB_00059c99;
    }
  }
  cVar2 = '\0';
LAB_00059c99:
  choice_set_selected(0x8240,10,cVar2);
  iVar5 = FUN_00011fb0();
  choice_set_selected(0x8240,0xb,(char)iVar5);
  choice_set_selected(0x8240,0xc,DAT_000b488d);
  choice_set_selected(0x822b,0,DAT_000b48d0 == '\0');
  choice_set_selected(0x822b,1,DAT_000b48d0);
  return;
}

/* ---- FUN_00059d40 @ 0x00059d40  size=21 ---- */
char * FUN_00059d40(void)

{
  if (DAT_000b48cf != '\0') {
    return "Stay back, human! We do not trust you after your lies!";
  }
  return "Stay back, human! We do not trust you after you refused to help us once before!";
}

/* ---- FUN_00059d60 @ 0x00059d60  size=65 ---- */
void FUN_00059d60(void)

{
  int iVar1;
  
  iVar1 = race_get_dialog_node('\b');
  if ((short)iVar1 == 4) {
    iVar1 = 0xa6;
  }
  else {
    iVar1 = 0xa7;
  }
  dialog_clip_play(iVar1);
  iVar1 = race_get_dialog_node('\b');
  iVar1 = dialog_portrait_index('\b',(short)iVar1);
  dialog_draw_portrait((short)iVar1);
  return;
}

/* ---- FUN_00059db0 @ 0x00059db0  size=8 ---- */
void FUN_00059db0(void)

{
  DAT_000b48d1 = 1;
  return;
}

/* ---- FUN_00059dc0 @ 0x00059dc0  size=8 ---- */
void FUN_00059dc0(void)

{
  DAT_000b488d = 1;
  return;
}

/* ---- FUN_00059dd0 @ 0x00059dd0  size=34 ---- */
undefined4 FUN_00059dd0(void)

{
  bool bVar1;
  
  bVar1 = object_test_flag('R',4);
  if (bVar1) {
    return 0x3d5;
  }
  return 0x3d3;
}

/* ---- FUN_00059e00 @ 0x00059e00  size=28 ---- */
void FUN_00059e00(void)

{
  object_consume('R');
  queue_schedule_event(0x11f20,2);
  return;
}

/* ---- FUN_00059e20 @ 0x00059e20  size=48 ---- */
undefined4 FUN_00059e20(void)

{
  undefined4 uVar1;
  
  system_set_flag(0x52,1,'\0');
  system_mark_visited(0x52);
  uVar1 = planet_mark_explored(0x283);
  return uVar1;
}

/* ---- FUN_00059e50 @ 0x00059e50  size=1 ---- */
void FUN_00059e50(void)

{
  return;
}

/* ---- FUN_00059e60 @ 0x00059e60  size=96 ---- */
undefined4 FUN_00059e60(void)

{
  int iVar1;
  undefined4 uVar2;
  
  DAT_000b494b = 1;
  planet_set_flag(DAT_000b4852,0x800,'\0');
  iVar1 = FUN_00011fb0();
  race_set_class('\b',(char)iVar1 == '\0');
  colony_reset_priority(DAT_000b4852,0);
  uVar2 = queue_schedule_event(0x12360,1);
  return uVar2;
}

/* ---- FUN_00059ec0 @ 0x00059ec0  size=1 ---- */
void FUN_00059ec0(void)

{
  return;
}

/* ---- FUN_00059ed0 @ 0x00059ed0  size=39 ---- */
void FUN_00059ed0(void)

{
  planet_set_flag(DAT_000b4852,0x800,'\0');
  race_set_class('\b','\x01');
  return;
}
