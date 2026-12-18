/* ==================================================================
 * src_reconstructed/game/misc/batch_05cea0_05d780.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005cea0@0005cea0, FUN_0005cec0@0005cec0, FUN_0005ced0@0005ced0, FUN_0005cef0@0005cef0, FUN_0005cf10@0005cf10, FUN_0005cf20@0005cf20, FUN_0005cfd0@0005cfd0, FUN_0005d190@0005d190, FUN_0005d1f0@0005d1f0, FUN_0005d230@0005d230, FUN_0005d260@0005d260, FUN_0005d280@0005d280, FUN_0005d2d0@0005d2d0, FUN_0005d340@0005d340, FUN_0005d350@0005d350, FUN_0005d3a0@0005d3a0, FUN_0005d420@0005d420, FUN_0005d440@0005d440, FUN_0005d450@0005d450, FUN_0005d470@0005d470, FUN_0005d480@0005d480, FUN_0005d540@0005d540, FUN_0005d760@0005d760, FUN_0005d770@0005d770, FUN_0005d780@0005d780
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005cea0 @ 0x0005cea0  size=27 ---- */
void FUN_0005cea0(ushort param_1,ushort param_2)

{
  if (param_2 != 6) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005cec0 @ 0x0005cec0  size=10 ---- */
void FUN_0005cec0(void)

{
  race_set_met('\a');
  return;
}

/* ---- FUN_0005ced0 @ 0x0005ced0  size=27 ---- */
void FUN_0005ced0(ushort param_1,ushort param_2)

{
  if (param_2 != 2) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005cef0 @ 0x0005cef0  size=21 ---- */
int FUN_0005cef0(void)

{
  uint uVar1;
  
  uVar1 = FUN_00029060();
  return ((char)uVar1 != '\0') + 0x6d2;
}

/* ---- FUN_0005cf10 @ 0x0005cf10  size=15 ---- */
void FUN_0005cf10(void)

{
  race_set_class('\a','\0');
  return;
}

/* ---- FUN_0005cf20 @ 0x0005cf20  size=10 ---- */
void FUN_0005cf20(void)

{
  FUN_00029f90('\x01');
  return;
}

/* ---- FUN_0005cfd0 @ 0x0005cfd0  size=399 ---- */
void FUN_0005cfd0(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  uint uVar4;
  
  choice_set_selected(0x8366,5,DAT_000b488d);
  choice_set_selected(0x8366,3,DAT_000b4891);
  bVar1 = choice_is_asked(0x49e,0);
  choice_set_selected(0x8363,3,bVar1);
  choice_set_selected(0x8365,9,DAT_000b48f3);
  choice_set_selected(0x8365,10,DAT_000b48f5);
  if (DAT_000b48f1 == '\0') {
LAB_0005d068:
    cVar2 = '\0';
  }
  else {
    uVar3 = object_is_absent('C');
    if ((char)uVar3 == '\0') goto LAB_0005d068;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8365,3,cVar2);
  if (DAT_000b48f2 == '\0') {
LAB_0005d098:
    cVar2 = '\0';
  }
  else {
    uVar3 = object_is_absent('C');
    if ((char)uVar3 == '\0') goto LAB_0005d098;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8365,4,cVar2);
  if (DAT_000b4850 == 0x80) {
    uVar4 = race_test_flag('\x0f',1);
    if ((char)uVar4 != '\0') {
      cVar2 = '\x01';
      goto LAB_0005d0d1;
    }
  }
  cVar2 = '\0';
LAB_0005d0d1:
  choice_set_selected(0x8365,5,cVar2);
  bVar1 = object_test_flag('*',4);
  choice_set_selected(0x8365,6,bVar1);
  bVar1 = object_test_flag('d',4);
  choice_set_selected(0x8365,7,bVar1);
  uVar3 = object_is_absent('C');
  choice_set_selected(0x836a,6,(char)uVar3);
  choice_set_selected(0x836b,4,DAT_000b488c);
  return;
}

/* ---- FUN_0005d190 @ 0x0005d190  size=96 ---- */
void FUN_0005d190(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if (param_2 < 2) {
    if (param_2 != 1) {
      return;
    }
    choice_set_selected(param_1,2,'\x01');
    uVar1 = 5;
  }
  else if (param_2 < 3) {
    uVar1 = 3;
  }
  else {
    if (param_2 != 3) {
      return;
    }
    uVar1 = 6;
  }
  choice_set_selected(param_1,uVar1,'\x01');
  return;
}

/* ---- FUN_0005d1f0 @ 0x0005d1f0  size=63 ---- */
void FUN_0005d1f0(ushort param_1,short param_2)

{
  if (param_2 == 0) {
    choice_set_selected(param_1,1,'\x01');
    choice_set_selected(param_1,2,'\x01');
    choice_set_selected(param_1,4,'\x01');
  }
  return;
}

/* ---- FUN_0005d230 @ 0x0005d230  size=29 ---- */
void FUN_0005d230(undefined4 param_1,short param_2)

{
  if (param_2 == 1) {
    choice_set_selected(0x8367,2,'\x01');
  }
  return;
}

/* ---- FUN_0005d260 @ 0x0005d260  size=21 ---- */
undefined4 FUN_0005d260(void)

{
  if (DAT_000b4892 != '\0') {
    return 0x7ec;
  }
  return 0x7ee;
}

/* ---- FUN_0005d280 @ 0x0005d280  size=57 ---- */
undefined4 FUN_0005d280(void)

{
  uint uVar1;
  
  uVar1 = planet_test_flag(0x2a6,0x2000);
  if ((char)uVar1 == '\0') {
    planet_set_flag(0x2a6,0x2000,'\x01');
    return 0x8364;
  }
  return 0x8365;
}

/* ---- FUN_0005d2d0 @ 0x0005d2d0  size=97 ---- */
void FUN_0005d2d0(ushort param_1,ushort param_2)

{
  if (param_2 < 8) {
    if (param_2 == 7) {
      choice_set_selected(param_1,7,'\0');
      choice_set_selected(param_1,8,'\x01');
      return;
    }
  }
  else {
    if (param_2 < 9) {
      choice_set_selected(param_1,param_2,'\0');
      return;
    }
    if (param_2 != 10) {
      return;
    }
    DAT_000b48f5 = 0;
  }
  return;
}

/* ---- FUN_0005d340 @ 0x0005d340  size=8 ---- */
void FUN_0005d340(void)

{
  DAT_000b48f3 = 1;
  return;
}

/* ---- FUN_0005d350 @ 0x0005d350  size=74 ---- */
void FUN_0005d350(ushort param_1,ushort param_2)

{
  char cVar1;
  
  if (1 < param_2) {
    if (param_2 < 3) {
      choice_set_selected(param_1,param_2,'\0');
      cVar1 = '\x01';
    }
    else {
      if (param_2 != 3) {
        return;
      }
      cVar1 = '\0';
    }
    choice_set_selected(param_1,3,cVar1);
  }
  return;
}

/* ---- FUN_0005d3a0 @ 0x0005d3a0  size=114 ---- */
void FUN_0005d3a0(ushort param_1,ushort param_2)

{
  ushort uVar1;
  char cVar2;
  
  if (param_2 < 4) {
    if (param_2 != 3) {
      return;
    }
    choice_set_selected(param_1,3,'\0');
    cVar2 = '\x01';
    uVar1 = 4;
  }
  else if (param_2 < 5) {
    choice_set_selected(param_1,param_2,'\0');
    cVar2 = '\x01';
    uVar1 = 5;
  }
  else {
    if (param_2 != 5) {
      return;
    }
    cVar2 = '\0';
    uVar1 = 5;
  }
  choice_set_selected(param_1,uVar1,cVar2);
  return;
}

/* ---- FUN_0005d420 @ 0x0005d420  size=29 ---- */
void FUN_0005d420(void)

{
  object_mark_used('C');
  DAT_000b48f2 = 0;
  DAT_000b48f1 = 1;
  return;
}

/* ---- FUN_0005d440 @ 0x0005d440  size=8 ---- */
void FUN_0005d440(void)

{
  DAT_000b48f2 = 1;
  return;
}

/* ---- FUN_0005d450 @ 0x0005d450  size=18 ---- */
void FUN_0005d450(void)

{
  object_mark_used('C');
  DAT_000b48f1 = 1;
  return;
}

/* ---- FUN_0005d470 @ 0x0005d470  size=10 ---- */
void FUN_0005d470(void)

{
  DAT_000b4856 = 0x13;
  return;
}

/* ---- FUN_0005d480 @ 0x0005d480  size=15 ---- */
void FUN_0005d480(void)

{
  queue_schedule_event(0x12a30,0);
  return;
}

/* ---- FUN_0005d540 @ 0x0005d540  size=472 ---- */
void FUN_0005d540(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  
  choice_set_selected(0x836d,0,DAT_000b48fa);
  choice_set_selected(0x836d,1,DAT_000b48f7);
  uVar3 = object_is_absent('^');
  if ((char)uVar3 != '\0') {
    uVar3 = race_is_met('\x12');
    if ((char)uVar3 == '\0') {
      cVar2 = '\x01';
      goto LAB_0005d58f;
    }
  }
  cVar2 = '\0';
LAB_0005d58f:
  choice_set_selected(0x8391,0,cVar2);
  choice_set_selected(0x8391,1,DAT_000b490f);
  bVar1 = choice_is_asked(0x8391,2);
  if ((bVar1) || (DAT_000b48f7 == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x8391,2,cVar2);
  choice_set_selected(0x8391,3,DAT_000b48f6);
  choice_set_selected(0x8391,4,'\0');
  bVar1 = choice_is_asked(0x8391,5);
  if ((bVar1) || (DAT_000b48f8 == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x8391,5,cVar2);
  bVar1 = choice_is_asked(0x8391,6);
  if ((bVar1) || (DAT_000b48f8 == '\0')) {
    cVar2 = '\0';
  }
  else {
    cVar2 = '\x01';
  }
  choice_set_selected(0x8391,6,cVar2);
  choice_set_selected(0x8391,7,'\0');
  choice_set_selected(0x8392,0,'\x01');
  choice_set_selected(0x8392,1,'\x01');
  choice_set_selected(0x8392,2,'\x01');
  choice_set_selected(0x8392,3,'\x01');
  choice_set_selected(0x8392,4,'\x01');
  choice_set_selected(0x8392,5,'\x01');
  iVar4 = FUN_00011fb0();
  choice_set_selected(0x8381,0,(char)iVar4);
  return;
}

/* ---- FUN_0005d760 @ 0x0005d760  size=15 ---- */
void FUN_0005d760(void)

{
  DAT_000b48f6 = 1;
  DAT_000b48fb = 1;
  return;
}

/* ---- FUN_0005d770 @ 0x0005d770  size=14 ---- */
void FUN_0005d770(undefined4 param_1,ushort param_2)

{
  if (param_2 < 2) {
    DAT_000b48f7 = 1;
  }
  return;
}

/* ---- FUN_0005d780 @ 0x0005d780  size=8 ---- */
void FUN_0005d780(void)

{
  DAT_000b4891 = 1;
  return;
}
