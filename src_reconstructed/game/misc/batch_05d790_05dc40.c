/* ==================================================================
 * src_reconstructed/game/misc/batch_05d790_05dc40.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005d790@0005d790, FUN_0005d7a0@0005d7a0, FUN_0005d7b0@0005d7b0, FUN_0005d7c0@0005d7c0, FUN_0005d7d0@0005d7d0, FUN_0005d7e0@0005d7e0, FUN_0005d800@0005d800, FUN_0005d810@0005d810, FUN_0005d870@0005d870, FUN_0005d890@0005d890, FUN_0005d8c0@0005d8c0, FUN_0005d8e0@0005d8e0, FUN_0005d8f0@0005d8f0, FUN_0005d900@0005d900, FUN_0005d910@0005d910, FUN_0005d920@0005d920, FUN_0005da40@0005da40, FUN_0005db80@0005db80, FUN_0005dbb0@0005dbb0, FUN_0005dbd0@0005dbd0, FUN_0005dbf0@0005dbf0, FUN_0005dc00@0005dc00, FUN_0005dc10@0005dc10, FUN_0005dc30@0005dc30, FUN_0005dc40@0005dc40
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005d790 @ 0x0005d790  size=13 ---- */
void FUN_0005d790(undefined4 param_1,short param_2)

{
  if (param_2 == 0) {
    DAT_000b48f9 = 1;
  }
  return;
}

/* ---- FUN_0005d7a0 @ 0x0005d7a0  size=14 ---- */
void FUN_0005d7a0(void)

{
  DAT_000b4856 = 0xe;
  dialog_end_game_over();
  return;
}

/* ---- FUN_0005d7b0 @ 0x0005d7b0  size=14 ---- */
void FUN_0005d7b0(void)

{
  DAT_000b4856 = 0xf;
  dialog_end_game_over();
  return;
}

/* ---- FUN_0005d7c0 @ 0x0005d7c0  size=14 ---- */
void FUN_0005d7c0(void)

{
  DAT_000b4856 = 0x10;
  dialog_end_game_over();
  return;
}

/* ---- FUN_0005d7d0 @ 0x0005d7d0  size=14 ---- */
void FUN_0005d7d0(void)

{
  DAT_000b4856 = 0x11;
  dialog_end_game_over();
  return;
}

/* ---- FUN_0005d7e0 @ 0x0005d7e0  size=17 ---- */
void FUN_0005d7e0(void)

{
  DAT_000b48fa = 1;
  object_consume('D');
  return;
}

/* ---- FUN_0005d800 @ 0x0005d800  size=10 ---- */
void FUN_0005d800(void)

{
  object_consume('E');
  return;
}

/* ---- FUN_0005d810 @ 0x0005d810  size=96 ---- */
void FUN_0005d810(ushort param_1,ushort param_2)

{
  if (2 < param_2) {
    if (param_2 < 4) {
      choice_set_selected(param_1,4,'\x01');
    }
    else if ((6 < param_2) && (param_2 < 9)) {
      return;
    }
  }
  choice_set_selected(param_1,7,'\x01');
  choice_set_selected(param_1,param_2,'\0');
  return;
}

/* ---- FUN_0005d870 @ 0x0005d870  size=27 ---- */
void FUN_0005d870(ushort param_1,ushort param_2)

{
  if (param_2 != 6) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005d890 @ 0x0005d890  size=34 ---- */
undefined4 FUN_0005d890(void)

{
  bool bVar1;
  
  bVar1 = choice_is_asked(0x8391,2);
  if (bVar1) {
    return 0x83e;
  }
  return 0x8393;
}

/* ---- FUN_0005d8c0 @ 0x0005d8c0  size=30 ---- */
undefined4 FUN_0005d8c0(void)

{
  uint uVar1;
  
  uVar1 = FUN_00028fc0();
  if (((char)uVar1 != '\0') && (DAT_000b48fa == '\0')) {
    return 0x852;
  }
  return 0x84a;
}

/* ---- FUN_0005d8e0 @ 0x0005d8e0  size=8 ---- */
void FUN_0005d8e0(void)

{
  DAT_000b48f8 = 1;
  return;
}

/* ---- FUN_0005d8f0 @ 0x0005d8f0  size=10 ---- */
void FUN_0005d8f0(void)

{
  race_set_met('\x12');
  return;
}

/* ---- FUN_0005d900 @ 0x0005d900  size=16 ---- */
undefined4 FUN_0005d900(undefined4 param_1)

{
  DAT_000b48fa = 1;
  return param_1;
}

/* ---- FUN_0005d910 @ 0x0005d910  size=1 ---- */
void FUN_0005d910(void)

{
  return;
}

/* ---- FUN_0005d920 @ 0x0005d920  size=8 ---- */
void FUN_0005d920(void)

{
  DAT_000b4881 = 1;
  return;
}

/* ---- FUN_0005da40 @ 0x0005da40  size=262 ---- */
void FUN_0005da40(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  uint uVar4;
  
  choice_set_selected(0x83b4,2,DAT_000b488d);
  if (DAT_000b4896 == '\0') {
LAB_0005da79:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x83b4,3);
    if (bVar1) goto LAB_0005da79;
    cVar2 = '\x01';
  }
  choice_set_selected(0x83b4,3,cVar2);
  uVar3 = object_is_absent('M');
  if ((char)uVar3 != '\0') {
    bVar1 = object_test_flag('M',(ushort)(DAT_000b4923 != '\0'));
    if (!bVar1) {
      cVar2 = '\x01';
      goto LAB_0005dac3;
    }
  }
  cVar2 = '\0';
LAB_0005dac3:
  choice_set_selected(0x83b4,4,cVar2);
  uVar4 = race_test_flag('\x06',1);
  choice_set_selected(0x83c5,1,(char)uVar4);
  choice_set_selected(0x83c7,1,DAT_000b488d);
  choice_set_selected(0x83c7,2,DAT_000b4903 == '\0');
  choice_set_selected(0x83c7,3,DAT_000b4903);
  return;
}

/* ---- FUN_0005db80 @ 0x0005db80  size=34 ---- */
undefined4 FUN_0005db80(void)

{
  uint uVar1;
  
  uVar1 = race_test_flag('\x13',1);
  if ((char)uVar1 != '\0') {
    return 0x89d;
  }
  return 0x89b;
}

/* ---- FUN_0005dbb0 @ 0x0005dbb0  size=30 ---- */
int FUN_0005dbb0(void)

{
  bool bVar1;
  
  bVar1 = choice_is_asked(0x895,0);
  return bVar1 + 0x895;
}

/* ---- FUN_0005dbd0 @ 0x0005dbd0  size=27 ---- */
void FUN_0005dbd0(ushort param_1,short param_2)

{
  if (param_2 == 1) {
    choice_set_selected(param_1,1,'\0');
  }
  return;
}

/* ---- FUN_0005dbf0 @ 0x0005dbf0  size=14 ---- */
void FUN_0005dbf0(void)

{
  if (DAT_000b4925 == '\0') {
    FUN_00011960();
    return;
  }
  return;
}

/* ---- FUN_0005dc00 @ 0x0005dc00  size=8 ---- */
void FUN_0005dc00(void)

{
  DAT_000b4901 = 1;
  return;
}

/* ---- FUN_0005dc10 @ 0x0005dc10  size=26 ---- */
void FUN_0005dc10(ushort param_1,short param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,0,'\0');
  }
  return;
}

/* ---- FUN_0005dc30 @ 0x0005dc30  size=8 ---- */
void FUN_0005dc30(void)

{
  DAT_000b4903 = 1;
  return;
}

/* ---- FUN_0005dc40 @ 0x0005dc40  size=10 ---- */
void FUN_0005dc40(void)

{
  race_set_met('\x13');
  return;
}
