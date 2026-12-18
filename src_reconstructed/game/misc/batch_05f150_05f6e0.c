/* ==================================================================
 * src_reconstructed/game/misc/batch_05f150_05f6e0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005f150@0005f150, FUN_0005f170@0005f170, FUN_0005f180@0005f180, FUN_0005f1a0@0005f1a0, FUN_0005f1c0@0005f1c0, FUN_0005f1e0@0005f1e0, FUN_0005f200@0005f200, FUN_0005f220@0005f220, FUN_0005f240@0005f240, FUN_0005f250@0005f250, FUN_0005f260@0005f260, FUN_0005f270@0005f270, FUN_0005f280@0005f280, FUN_0005f3e0@0005f3e0, FUN_0005f5a0@0005f5a0, FUN_0005f5d0@0005f5d0, FUN_0005f5e0@0005f5e0, FUN_0005f5f0@0005f5f0, FUN_0005f600@0005f600, FUN_0005f630@0005f630, FUN_0005f650@0005f650, FUN_0005f660@0005f660, FUN_0005f670@0005f670, FUN_0005f6b0@0005f6b0, FUN_0005f6e0@0005f6e0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005f150 @ 0x0005f150  size=18 ---- */
void FUN_0005f150(void)

{
  colony_adjust_rate_all_race('\x19',-10);
  return;
}

/* ---- FUN_0005f170 @ 0x0005f170  size=8 ---- */
void FUN_0005f170(void)

{
  DAT_000b4922 = 1;
  return;
}

/* ---- FUN_0005f180 @ 0x0005f180  size=18 ---- */
void FUN_0005f180(void)

{
  race_set_class('\x19','\x01');
  return;
}

/* ---- FUN_0005f1a0 @ 0x0005f1a0  size=18 ---- */
void FUN_0005f1a0(void)

{
  colony_adjust_rate_all_race('\x19',-10);
  return;
}

/* ---- FUN_0005f1c0 @ 0x0005f1c0  size=21 ---- */
void FUN_0005f1c0(ushort param_1,ushort param_2)

{
  choice_set_selected(param_1,param_2,'\0');
  return;
}

/* ---- FUN_0005f1e0 @ 0x0005f1e0  size=18 ---- */
void FUN_0005f1e0(void)

{
  colony_adjust_rate_all_race('\x19','\n');
  return;
}

/* ---- FUN_0005f200 @ 0x0005f200  size=18 ---- */
void FUN_0005f200(void)

{
  colony_adjust_rate_all_race('\x19','\x0f');
  return;
}

/* ---- FUN_0005f220 @ 0x0005f220  size=32 ---- */
void FUN_0005f220(void)

{
  system_set_flag(0x83,1,'\0');
  system_mark_visited(0x83);
  return;
}

/* ---- FUN_0005f240 @ 0x0005f240  size=10 ---- */
void FUN_0005f240(void)

{
  race_set_met('\x19');
  return;
}

/* ---- FUN_0005f250 @ 0x0005f250  size=8 ---- */
void FUN_0005f250(void)

{
  DAT_000b4891 = 1;
  return;
}

/* ---- FUN_0005f260 @ 0x0005f260  size=8 ---- */
void FUN_0005f260(void)

{
  DAT_000b4923 = 1;
  return;
}

/* ---- FUN_0005f270 @ 0x0005f270  size=8 ---- */
void FUN_0005f270(void)

{
  DAT_000b4887 = 1;
  return;
}

/* ---- FUN_0005f280 @ 0x0005f280  size=16 ---- */
undefined4 FUN_0005f280(char *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  
  *param_1 = *param_1;
  *param_1 = *param_1 + (char)param_1;
  bVar1 = encounter_is_none();
  uVar4 = 0xffff;
  if (!bVar1) {
    if (DAT_000b4852 == 0x166) {
      planet_mark_explored(0x166);
      return 0xc02;
    }
    if (DAT_000b492b != '\0') {
      return 0xc1e;
    }
    cVar2 = race_get_class('\x1a');
    if (cVar2 == '\x02') {
      uVar4 = FUN_0005f760();
    }
    return uVar4;
  }
  cVar2 = race_get_class('\x1a');
  if (cVar2 != '\0') {
    return 0xbe9;
  }
  if (DAT_000b492b != '\0') {
    if (DAT_000b4929 != '\0') {
      return 0xbf0;
    }
    return 0xbfd;
  }
  uVar3 = race_test_flag('\x1a',8);
  if ((char)uVar3 == '\0') {
    race_set_flag('\x1a',8,'\x01');
    planet_mark_explored(0x324);
    return 0xba0;
  }
  if ((DAT_000b4927 != '\0') && (DAT_000b48c0 != '\0')) {
    return 0xbaf;
  }
  if (DAT_000b4928 != '\0') {
    cVar2 = race_get_class('\b');
    if (cVar2 == '\0') {
      return 0xbb1;
    }
  }
  if (DAT_000b4926 != '\0') {
    cVar2 = race_get_class('\x02');
    if (cVar2 == '\0') {
      return 2999;
    }
  }
  uVar4 = FUN_0005f5a0();
  return uVar4;
}

/* ---- FUN_0005f3e0 @ 0x0005f3e0  size=387 ---- */
void FUN_0005f3e0(void)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  
  choice_set_selected(0x84cb,4,DAT_000b488d);
  if (DAT_000b48e8 == '\0') {
LAB_0005f419:
    cVar2 = '\0';
  }
  else {
    uVar3 = race_test_flag('\x1a',4);
    if ((char)uVar3 != '\0') goto LAB_0005f419;
    cVar2 = '\x01';
  }
  choice_set_selected(0x84cb,5,cVar2);
  if (DAT_000b4934 == 0) {
LAB_0005f44e:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x84cb,6);
    if (bVar1) goto LAB_0005f44e;
    cVar2 = '\x01';
  }
  choice_set_selected(0x84cb,6,cVar2);
  choice_set_selected(0x84cb,7,DAT_000b4921);
  if (DAT_000b4888 == '\0') {
LAB_0005f4ad:
    cVar2 = '\0';
  }
  else {
    bVar1 = object_test_flag('M',4);
    if (bVar1) goto LAB_0005f4ad;
    bVar1 = choice_is_asked(0x84cb,8);
    if (bVar1) goto LAB_0005f4ad;
    cVar2 = '\x01';
  }
  choice_set_selected(0x84cb,8,cVar2);
  bVar1 = object_test_flag('M',4);
  if (bVar1) {
    bVar1 = choice_is_asked(0x84cb,9);
    if (!bVar1) {
      cVar2 = '\x01';
      goto LAB_0005f4ee;
    }
  }
  cVar2 = '\0';
LAB_0005f4ee:
  choice_set_selected(0x84cb,9,cVar2);
  uVar4 = object_is_absent(':');
  choice_set_selected(0x84cb,10,(char)uVar4);
  uVar4 = object_is_absent('^');
  choice_set_selected(0x84ee,0,(char)uVar4);
  choice_set_selected(0x84fe,0,'\x01');
  choice_set_selected(0x84fe,1,DAT_000b4880);
  return;
}

/* ---- FUN_0005f5a0 @ 0x0005f5a0  size=46 ---- */
undefined4 FUN_0005f5a0(void)

{
  uint uVar1;
  undefined4 uStack_18;
  undefined2 uStack_14;
  
  uStack_18 = _FUN_0005f280;
  uStack_14 = uRam0005f284;
  uVar1 = FUN_0006171c();
  return CONCAT22((short)((ulonglong)((longlong)(int)uVar1 / 3) >> 0x10),
                  *(undefined2 *)((int)&uStack_18 + ((int)uVar1 % 3) * 2));
}

/* ---- FUN_0005f5d0 @ 0x0005f5d0  size=16 ---- */
void FUN_0005f5d0(undefined4 param_1,short param_2)

{
  if (param_2 == 2) {
    DAT_000b4856 = 1;
  }
  return;
}

/* ---- FUN_0005f5e0 @ 0x0005f5e0  size=14 ---- */
void FUN_0005f5e0(undefined4 param_1,short param_2)

{
  if (param_2 == 1) {
    DAT_000b4856 = 1;
  }
  return;
}

/* ---- FUN_0005f5f0 @ 0x0005f5f0  size=14 ---- */
void FUN_0005f5f0(undefined4 param_1,short param_2)

{
  if (param_2 == 1) {
    DAT_000b4856 = 1;
  }
  return;
}

/* ---- FUN_0005f600 @ 0x0005f600  size=40 ---- */
undefined4 FUN_0005f600(void)

{
  char cVar1;
  
  cVar1 = race_get_class('\b');
  if (cVar1 == '\0') {
    cVar1 = race_get_class('\x02');
    if (cVar1 == '\0') {
      return 0xbb9;
    }
  }
  return 0xba7;
}

/* ---- FUN_0005f630 @ 0x0005f630  size=18 ---- */
void FUN_0005f630(void)

{
  race_set_class('\x1a','\x02');
  return;
}

/* ---- FUN_0005f650 @ 0x0005f650  size=9 ---- */
void FUN_0005f650(void)

{
  DAT_000b4926 = 0;
  return;
}

/* ---- FUN_0005f660 @ 0x0005f660  size=9 ---- */
void FUN_0005f660(void)

{
  DAT_000b4928 = 0;
  return;
}

/* ---- FUN_0005f670 @ 0x0005f670  size=9 ---- */
void FUN_0005f670(void)

{
  DAT_000b4927 = 0;
  return;
}

/* ---- FUN_0005f6b0 @ 0x0005f6b0  size=45 ---- */
void FUN_0005f6b0(ushort param_1,ushort param_2)

{
  switch(param_2) {
  case 1:
  case 2:
  case 3:
  case 8:
  case 9:
  case 10:
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005f6e0 @ 0x0005f6e0  size=29 ---- */
void FUN_0005f6e0(undefined4 param_1,short param_2)

{
  if (param_2 == 1) {
    choice_set_selected(0x84cb,0xb,'\x01');
  }
  return;
}
