/* ==================================================================
 * src_reconstructed/game/misc/batch_058f60_059640.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00058f60@00058f60, FUN_00058f70@00058f70, FUN_00058f80@00058f80, FUN_00058fa0@00058fa0, FUN_00059120@00059120, FUN_00059320@00059320, FUN_00059340@00059340, FUN_00059350@00059350, FUN_00059390@00059390, FUN_000593b0@000593b0, FUN_000593c0@000593c0, FUN_00059410@00059410, FUN_00059430@00059430, FUN_00059440@00059440, FUN_00059470@00059470, FUN_00059480@00059480, FUN_000594a0@000594a0, FUN_000594b0@000594b0, FUN_000594c0@000594c0, FUN_000594e0@000594e0, FUN_00059510@00059510, FUN_00059520@00059520, FUN_00059530@00059530, FUN_00059560@00059560, FUN_00059640@00059640
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00058f60 @ 0x00058f60  size=8 ---- */
void FUN_00058f60(void)

{
  DAT_000b488d = 1;
  return;
}

/* ---- FUN_00058f70 @ 0x00058f70  size=8 ---- */
void FUN_00058f70(void)

{
  DAT_000b48b0 = 1;
  return;
}

/* ---- FUN_00058f80 @ 0x00058f80  size=27 ---- */
void FUN_00058f80(ushort param_1,ushort param_2)

{
  if (param_2 != 3) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_00058fa0 @ 0x00058fa0  size=8 ---- */
void FUN_00058fa0(void)

{
  DAT_000b4881 = 1;
  return;
}

/* ---- FUN_00059120 @ 0x00059120  size=398 ---- */
void FUN_00059120(void)

{
  char cVar1;
  bool bVar2;
  uint uVar3;
  undefined4 uVar4;
  
  choice_set_selected(0x811a,1,DAT_000b488b);
  choice_set_selected(0x8153,2,DAT_000b48c2);
  cVar1 = colony_get_race(DAT_000b4852);
  if (cVar1 == '\x05') {
    cVar1 = race_get_class('\x05');
    if (cVar1 != '\x02') goto LAB_00059172;
    cVar1 = '\x01';
  }
  else {
LAB_00059172:
    cVar1 = '\0';
  }
  choice_set_selected(0x816e,0,cVar1);
  bVar2 = can_afford();
  choice_set_selected(0x8171,1,bVar2);
  uVar3 = FUN_00029060();
  choice_set_selected(0x8173,4,(char)uVar3);
  cVar1 = colony_get_side(DAT_000b4852);
  if (cVar1 == '\0') {
    uVar4 = object_is_absent('^');
    if ((char)uVar4 != '\0') {
      uVar4 = race_is_met('\x05');
      if ((char)uVar4 == '\0') {
        cVar1 = '\x01';
        goto LAB_000591ed;
      }
    }
  }
  cVar1 = '\0';
LAB_000591ed:
  choice_set_selected(0x817e,0,cVar1);
  cVar1 = colony_get_side(DAT_000b4852);
  choice_set_selected(0x817f,8,cVar1 == '\0');
  cVar1 = colony_get_side(DAT_000b4852);
  choice_set_selected(0x817f,9,cVar1 != '\0');
  cVar1 = colony_get_side(DAT_000b4852);
  choice_set_selected(0x8180,6,cVar1 == '\0');
  cVar1 = colony_get_side(DAT_000b4852);
  choice_set_selected(0x8180,7,cVar1 != '\0');
  choice_set_selected(0x8143,3,DAT_000b4880 == '\0');
  return;
}

/* ---- FUN_00059320 @ 0x00059320  size=27 ---- */
void FUN_00059320(ushort param_1,short param_2)

{
  if (param_2 == 1) {
    choice_set_selected(param_1,1,'\0');
  }
  return;
}

/* ---- FUN_00059340 @ 0x00059340  size=8 ---- */
void FUN_00059340(void)

{
  DAT_000b488b = 1;
  return;
}

/* ---- FUN_00059350 @ 0x00059350  size=63 ---- */
void FUN_00059350(ushort param_1,ushort param_2)

{
  if (param_2 < 2) {
    if (param_2 != 0) goto LAB_0005937b;
  }
  else if ((2 < param_2) && (param_2 != 4)) goto LAB_0005937b;
  choice_set_selected(param_1,param_2,'\0');
LAB_0005937b:
  choice_set_selected(param_1,5,'\0');
  return;
}

/* ---- FUN_00059390 @ 0x00059390  size=21 ---- */
undefined4 FUN_00059390(void)

{
  if (DAT_000b48c1 != '\0') {
    return 0x814d;
  }
  return 0x8139;
}

/* ---- FUN_000593b0 @ 0x000593b0  size=8 ---- */
void FUN_000593b0(void)

{
  DAT_000b48c1 = 1;
  return;
}

/* ---- FUN_000593c0 @ 0x000593c0  size=77 ---- */
void FUN_000593c0(ushort param_1,ushort param_2)

{
  if (param_2 != 0) {
    if (param_2 < 2) {
      choice_set_selected(param_1,2,'\x01');
    }
    else if (param_2 != 2) {
      return;
    }
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_00059410 @ 0x00059410  size=27 ---- */
void FUN_00059410(ushort param_1,short param_2)

{
  if (param_2 == 2) {
    choice_set_selected(param_1,2,'\0');
  }
  return;
}

/* ---- FUN_00059430 @ 0x00059430  size=10 ---- */
void FUN_00059430(void)

{
  ru_spend(5);
  return;
}

/* ---- FUN_00059440 @ 0x00059440  size=41 ---- */
void FUN_00059440(void)

{
  DAT_000b48bc = DAT_000b48bc + 1;
  if (3 < DAT_000b48bc) {
    queue_schedule_event(0x10fc0,1);
  }
  dialog_end_and_fight();
  return;
}

/* ---- FUN_00059470 @ 0x00059470  size=15 ---- */
void FUN_00059470(void)

{
  queue_schedule_event(0x10fa0,0);
  return;
}

/* ---- FUN_00059480 @ 0x00059480  size=32 ---- */
undefined4 FUN_00059480(void)

{
  if (DAT_000b48c0 == '\0') {
    DAT_000b48c0 = 1;
    return 0x2f1;
  }
  return 0x2f6;
}

/* ---- FUN_000594a0 @ 0x000594a0  size=10 ---- */
void FUN_000594a0(void)

{
  object_consume('S');
  return;
}

/* ---- FUN_000594b0 @ 0x000594b0  size=8 ---- */
void FUN_000594b0(void)

{
  DAT_000b48c3 = 1;
  return;
}

/* ---- FUN_000594c0 @ 0x000594c0  size=21 ---- */
undefined4 FUN_000594c0(void)

{
  if (DAT_000b48c3 != '\0') {
    return 0x314;
  }
  return 0x316;
}

/* ---- FUN_000594e0 @ 0x000594e0  size=44 ---- */
void FUN_000594e0(ushort param_1,short param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,0,'\0');
    choice_set_selected(param_1,1,'\x01');
  }
  return;
}

/* ---- FUN_00059510 @ 0x00059510  size=10 ---- */
void FUN_00059510(void)

{
  planet_mark_explored(0x86);
  return;
}

/* ---- FUN_00059520 @ 0x00059520  size=12 ---- */
void FUN_00059520(void)

{
  cost_get();
  return;
}

/* ---- FUN_00059530 @ 0x00059530  size=36 ---- */
void FUN_00059530(void)

{
  uint uVar1;
  
  FUN_000290a0(DAT_000b4852);
  uVar1 = FUN_00029060();
  if ((char)uVar1 != '\0') {
    race_set_class('\x05','\0');
  }
  return;
}

/* ---- FUN_00059560 @ 0x00059560  size=10 ---- */
void FUN_00059560(void)

{
  race_set_met('\x05');
  return;
}

/* ---- FUN_00059640 @ 0x00059640  size=582 ---- */
void FUN_00059640(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  uint uVar4;
  
  choice_set_selected(0x8194,2,DAT_000b48cd);
  choice_set_selected(0x8194,3,DAT_000b48ca);
  choice_set_selected(0x8194,4,DAT_000b48cd);
  choice_set_selected(0x81a1,3,DAT_000b489c);
  choice_set_selected(0x81a1,4,DAT_000b488d);
  bVar1 = choice_is_asked(0x81a1,5);
  if ((bVar1) || (DAT_000b48c9 == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x81a1,5,cVar2);
  if (DAT_000b48ce == '\0') {
LAB_0005970a:
    cVar2 = '\0';
  }
  else {
    bVar1 = object_test_flag('L',4);
    if (bVar1) goto LAB_0005970a;
    cVar2 = '\x01';
  }
  choice_set_selected(0x81a1,6,cVar2);
  uVar3 = object_is_absent('L');
  choice_set_selected(0x81a1,7,(char)uVar3);
  bVar1 = choice_is_asked(0x33,0);
  choice_set_selected(0x81a1,2,bVar1);
  bVar1 = choice_is_asked(0x819d,2);
  choice_set_selected(0x819d,2,!bVar1);
  choice_set_selected(0x81d7,0,DAT_000b4901);
  choice_set_selected(0x81d7,1,DAT_000b4901 == '\0');
  uVar4 = race_test_flag('\x10',1);
  if ((char)uVar4 == '\0') {
LAB_000597dd:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x81f0,1);
    if (bVar1) goto LAB_000597dd;
    cVar2 = '\x01';
  }
  choice_set_selected(0x81f0,1,cVar2);
  uVar3 = object_is_absent('^');
  if ((char)uVar3 != '\0') {
    uVar3 = race_is_met('\x06');
    if ((char)uVar3 == '\0') {
      cVar2 = '\x01';
      goto LAB_00059814;
    }
  }
  cVar2 = '\0';
LAB_00059814:
  choice_set_selected(0x81f0,2,cVar2);
  choice_set_selected(0x81c5,2,DAT_000b48c9);
  choice_set_selected(0x81c6,2,DAT_000b48c9);
  choice_set_selected(0x81c7,1,DAT_000b48c9);
  choice_set_selected(0x81ca,2,DAT_000b48c9);
  return;
}
