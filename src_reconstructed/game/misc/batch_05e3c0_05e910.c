/* ==================================================================
 * src_reconstructed/game/misc/batch_05e3c0_05e910.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005e3c0@0005e3c0, FUN_0005e3e0@0005e3e0, FUN_0005e400@0005e400, FUN_0005e440@0005e440, FUN_0005e480@0005e480, FUN_0005e490@0005e490, FUN_0005e4a0@0005e4a0, FUN_0005e4c0@0005e4c0, FUN_0005e4d0@0005e4d0, FUN_0005e500@0005e500, FUN_0005e510@0005e510, FUN_0005e520@0005e520, FUN_0005e530@0005e530, FUN_0005e540@0005e540, FUN_0005e5e0@0005e5e0, FUN_0005e5f0@0005e5f0, FUN_0005e600@0005e600, FUN_0005e720@0005e720, FUN_0005e870@0005e870, FUN_0005e880@0005e880, FUN_0005e8c0@0005e8c0, FUN_0005e8d0@0005e8d0, FUN_0005e8e0@0005e8e0, FUN_0005e8f0@0005e8f0, FUN_0005e910@0005e910
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005e3c0 @ 0x0005e3c0  size=18 ---- */
void FUN_0005e3c0(void)

{
  queue_schedule_event(0x116d0,10);
  return;
}

/* ---- FUN_0005e3e0 @ 0x0005e3e0  size=27 ---- */
void FUN_0005e3e0(ushort param_1,ushort param_2)

{
  if (param_2 < 5) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005e400 @ 0x0005e400  size=57 ---- */
void FUN_0005e400(void)

{
  char cVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    cVar1 = race_get_class((char)iVar2);
    if ((cVar1 == '\0') && (iVar2 != 0x11)) {
      colony_adjust_rate_all_race((char)iVar2,-10);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x1d);
  return;
}

/* ---- FUN_0005e440 @ 0x0005e440  size=59 ---- */
undefined2 FUN_0005e440(void)

{
  uint uVar1;
  
  if (DAT_000b4918 < 3) {
    DAT_000b4918 = DAT_000b4918 + 1;
    return *(undefined2 *)(&DAT_000dbbe6 + DAT_000b4918 * 2);
  }
  uVar1 = FUN_0006171c();
  return *(undefined2 *)(&DAT_000dbbe8 + ((int)uVar1 % 3) * 2);
}

/* ---- FUN_0005e480 @ 0x0005e480  size=8 ---- */
void FUN_0005e480(void)

{
  DAT_000b490c = 1;
  return;
}

/* ---- FUN_0005e490 @ 0x0005e490  size=7 ---- */
void FUN_0005e490(void)

{
  DAT_000b4914 = DAT_000b4914 + 1;
  return;
}

/* ---- FUN_0005e4a0 @ 0x0005e4a0  size=21 ---- */
int FUN_0005e4a0(void)

{
  return (0x14 < DAT_000b4914) + 0xa35;
}

/* ---- FUN_0005e4c0 @ 0x0005e4c0  size=8 ---- */
void FUN_0005e4c0(void)

{
  DAT_000b4911 = 1;
  return;
}

/* ---- FUN_0005e4d0 @ 0x0005e4d0  size=35 ---- */
void FUN_0005e4d0(void)

{
  DAT_000b4911 = 0;
  race_set_class('\x16','\0');
  queue_schedule_event(0x12920,0);
  return;
}

/* ---- FUN_0005e500 @ 0x0005e500  size=8 ---- */
void FUN_0005e500(void)

{
  DAT_000b48b0 = 1;
  return;
}

/* ---- FUN_0005e510 @ 0x0005e510  size=10 ---- */
void FUN_0005e510(void)

{
  race_set_met('\x16');
  return;
}

/* ---- FUN_0005e520 @ 0x0005e520  size=8 ---- */
void FUN_0005e520(void)

{
  DAT_000b4891 = 1;
  return;
}

/* ---- FUN_0005e530 @ 0x0005e530  size=8 ---- */
void FUN_0005e530(void)

{
  DAT_000b490f = 1;
  return;
}

/* ---- FUN_0005e540 @ 0x0005e540  size=148 ---- */
undefined4 FUN_0005e540(void)

{
  bool bVar1;
  
  bVar1 = choice_is_asked(0xa17,0);
  if (!bVar1) {
    return 0xa17;
  }
  if (DAT_000b4903 == '\0') {
    bVar1 = choice_is_asked(0x8d5,0);
    if (!bVar1) goto LAB_0005e59e;
  }
  bVar1 = object_test_flag('a',4);
  if (!bVar1) {
    bVar1 = choice_is_asked(0x8440,1);
    if (bVar1) {
      return 0xa18;
    }
  }
LAB_0005e59e:
  bVar1 = choice_is_asked(0xa19,0);
  if (!bVar1) {
    return 0xa19;
  }
  if (DAT_000b490b == '\0') {
    DAT_000b490b = 1;
    return 0xa20;
  }
  return 0xa26;
}

/* ---- FUN_0005e5e0 @ 0x0005e5e0  size=10 ---- */
void FUN_0005e5e0(void)

{
  object_consume('a');
  return;
}

/* ---- FUN_0005e5f0 @ 0x0005e5f0  size=8 ---- */
void FUN_0005e5f0(void)

{
  DAT_000b48c2 = 1;
  return;
}

/* ---- FUN_0005e600 @ 0x0005e600  size=8 ---- */
void FUN_0005e600(void)

{
  DAT_000b489c = 1;
  return;
}

/* ---- FUN_0005e720 @ 0x0005e720  size=279 ---- */
void FUN_0005e720(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  
  choice_set_selected(0x8450,3,DAT_000b488d);
  choice_set_selected(0x8450,4,DAT_000b48f3);
  choice_set_selected(0x8450,5,DAT_000b491d);
  choice_set_selected(0x8450,6,DAT_000b4892);
  if (((DAT_000b48ce == '\0') || (DAT_000b4902 == '\0')) || (DAT_000b488c != '\0')) {
LAB_0005e7b0:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x8450,7);
    if (bVar1) goto LAB_0005e7b0;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8450,7,cVar2);
  uVar3 = object_is_absent('^');
  if ((char)uVar3 == '\0') {
LAB_0005e7e5:
    cVar2 = '\0';
  }
  else {
    cVar2 = race_get_class('\x17');
    if (cVar2 != '\0') goto LAB_0005e7e5;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8450,9,cVar2);
  uVar3 = object_is_absent('I');
  if ((char)uVar3 != '\0') {
    bVar1 = choice_is_asked(0x8450,8);
    if (!bVar1) {
      cVar2 = '\x01';
      goto LAB_0005e821;
    }
  }
  cVar2 = '\0';
LAB_0005e821:
  choice_set_selected(0x8450,8,cVar2);
  return;
}

/* ---- FUN_0005e870 @ 0x0005e870  size=12 ---- */
void FUN_0005e870(void)

{
  DAT_000b4856 = 0;
  return;
}

/* ---- FUN_0005e880 @ 0x0005e880  size=50 ---- */
void FUN_0005e880(ushort param_1,short param_2)

{
  if (param_2 == 1) {
    choice_set_selected(param_1,2,'\x01');
    choice_set_selected(param_1,3,'\x01');
  }
  return;
}

/* ---- FUN_0005e8c0 @ 0x0005e8c0  size=8 ---- */
void FUN_0005e8c0(void)

{
  DAT_000b4892 = 1;
  return;
}

/* ---- FUN_0005e8d0 @ 0x0005e8d0  size=9 ---- */
void FUN_0005e8d0(void)

{
  DAT_000b4892 = 0;
  return;
}

/* ---- FUN_0005e8e0 @ 0x0005e8e0  size=10 ---- */
void FUN_0005e8e0(void)

{
  object_consume('L');
  return;
}

/* ---- FUN_0005e8f0 @ 0x0005e8f0  size=18 ---- */
void FUN_0005e8f0(void)

{
  race_set_class('\x17','\x01');
  return;
}

/* ---- FUN_0005e910 @ 0x0005e910  size=8 ---- */
void FUN_0005e910(void)

{
  DAT_000b48c9 = 1;
  return;
}
