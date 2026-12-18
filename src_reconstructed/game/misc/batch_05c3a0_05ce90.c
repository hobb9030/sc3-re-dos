/* ==================================================================
 * src_reconstructed/game/misc/batch_05c3a0_05ce90.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005c3a0@0005c3a0, FUN_0005c3d0@0005c3d0, FUN_0005c500@0005c500, FUN_0005c740@0005c740, FUN_0005c760@0005c760, FUN_0005c780@0005c780, FUN_0005c790@0005c790, FUN_0005c7a0@0005c7a0, FUN_0005c7e0@0005c7e0, FUN_0005c800@0005c800, FUN_0005c850@0005c850, FUN_0005c900@0005c900, FUN_0005c910@0005c910, FUN_0005c960@0005c960, FUN_0005c970@0005c970, FUN_0005c980@0005c980, FUN_0005caf0@0005caf0, FUN_0005cd10@0005cd10, FUN_0005cd90@0005cd90, FUN_0005cdb0@0005cdb0, FUN_0005cdf0@0005cdf0, FUN_0005ce00@0005ce00, FUN_0005ce20@0005ce20, FUN_0005ce40@0005ce40, FUN_0005ce90@0005ce90
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005c3a0 @ 0x0005c3a0  size=42 ---- */
void FUN_0005c3a0(void)

{
  system_set_flag(0x7f,1,'\0');
  system_mark_visited(0x7f);
  planet_mark_explored(0x3d8);
  return;
}

/* ---- FUN_0005c3d0 @ 0x0005c3d0  size=8 ---- */
void FUN_0005c3d0(void)

{
  DAT_000b48dd = 1;
  return;
}

/* ---- FUN_0005c500 @ 0x0005c500  size=523 ---- */
void FUN_0005c500(void)

{
  char cVar1;
  bool bVar2;
  undefined4 uVar3;
  
  uVar3 = object_is_absent('Z');
  if (((char)uVar3 == '\0') || (DAT_000b48df == '\0')) {
    cVar1 = '\0';
  }
  else {
    cVar1 = '\x01';
  }
  choice_set_selected(0x82e5,0,cVar1);
  uVar3 = object_is_absent('A');
  if ((char)uVar3 == '\0') {
LAB_0005c554:
    cVar1 = '\0';
  }
  else {
    bVar2 = choice_is_asked(0x82e5,10);
    if (bVar2) goto LAB_0005c554;
    cVar1 = '\x01';
  }
  choice_set_selected(0x82e5,10,cVar1);
  uVar3 = object_is_absent('O');
  if ((char)uVar3 == '\0') {
LAB_0005c58e:
    cVar1 = '\0';
  }
  else {
    bVar2 = choice_is_asked(0x82e5,0xb);
    if (bVar2) goto LAB_0005c58e;
    cVar1 = '\x01';
  }
  choice_set_selected(0x82e5,0xb,cVar1);
  uVar3 = object_is_absent('N');
  if ((char)uVar3 == '\0') {
LAB_0005c5c8:
    cVar1 = '\0';
  }
  else {
    bVar2 = choice_is_asked(0x82e5,0xc);
    if (bVar2) goto LAB_0005c5c8;
    cVar1 = '\x01';
  }
  choice_set_selected(0x82e5,0xc,cVar1);
  if (DAT_000b489a == '\0') {
LAB_0005c5fd:
    cVar1 = '\0';
  }
  else {
    bVar2 = object_test_flag('K',4);
    if (bVar2) goto LAB_0005c5fd;
    cVar1 = '\x01';
  }
  choice_set_selected(0x82e5,0xd,cVar1);
  choice_set_selected(0x82d8,2,DAT_000b48e2);
  choice_set_selected(0x8306,0,'\x01');
  choice_set_selected(0x8306,1,'\x01');
  choice_set_selected(0x8306,2,'\0');
  bVar2 = object_test_flag('Z',4);
  if (bVar2) {
    uVar3 = object_is_absent('Z');
    if ((char)uVar3 != '\0') goto LAB_0005c69d;
    uVar3 = object_is_absent('^');
    if ((char)uVar3 == '\0') goto LAB_0005c69d;
    uVar3 = race_is_met('\x0e');
    if ((char)uVar3 != '\0') goto LAB_0005c69d;
    cVar1 = '\x01';
  }
  else {
LAB_0005c69d:
    cVar1 = '\0';
  }
  choice_set_selected(0x8308,1,cVar1);
  bVar2 = object_test_flag('Z',4);
  if (bVar2) {
    uVar3 = object_is_absent('Z');
    if ((char)uVar3 == '\0') {
      uVar3 = object_is_absent('^');
      if ((char)uVar3 != '\0') {
        uVar3 = race_is_met('\x0e');
        if ((char)uVar3 == '\0') {
          cVar1 = '\x01';
          goto LAB_0005c6f5;
        }
      }
    }
  }
  cVar1 = '\0';
LAB_0005c6f5:
  choice_set_selected(0x8308,2,cVar1);
  return;
}

/* ---- FUN_0005c740 @ 0x0005c740  size=18 ---- */
void FUN_0005c740(void)

{
  object_consume('K');
  DAT_000b48df = 1;
  return;
}

/* ---- FUN_0005c760 @ 0x0005c760  size=26 ---- */
void FUN_0005c760(void)

{
  DAT_000b48e6 = 1;
  queue_schedule_event(0x12500,0x14);
  return;
}

/* ---- FUN_0005c780 @ 0x0005c780  size=8 ---- */
void FUN_0005c780(void)

{
  DAT_000b48e1 = 1;
  return;
}

/* ---- FUN_0005c790 @ 0x0005c790  size=8 ---- */
void FUN_0005c790(void)

{
  DAT_000b48de = 1;
  return;
}

/* ---- FUN_0005c7a0 @ 0x0005c7a0  size=56 ---- */
void FUN_0005c7a0(void)

{
  int iVar1;
  
  DAT_000b48e5 = 1;
  object_set_flag('c',0x10,'\x01');
  iVar1 = digsite_find_by_planet(0x66);
  digsite_set_flag((ushort)iVar1,1,'\0');
  return;
}

/* ---- FUN_0005c7e0 @ 0x0005c7e0  size=18 ---- */
void FUN_0005c7e0(void)

{
  object_mark_used('c');
  DAT_000b48e3 = 1;
  return;
}

/* ---- FUN_0005c800 @ 0x0005c800  size=17 ---- */
void FUN_0005c800(void)

{
  DAT_000b48e0 = 1;
  planet_mark_explored(0x3ea);
  return;
}

/* ---- FUN_0005c850 @ 0x0005c850  size=172 ---- */
void FUN_0005c850(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  switch(param_2) {
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 4;
    break;
  case 3:
    uVar1 = 5;
    break;
  case 4:
    uVar1 = 9;
    break;
  case 5:
    uVar1 = 6;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    uVar1 = 8;
    break;
  default:
    goto switchD_0005c866_caseD_8;
  }
  choice_set_selected(param_1,uVar1,'\x01');
  choice_set_selected(param_1,param_2,'\0');
switchD_0005c866_caseD_8:
  return;
}

/* ---- FUN_0005c900 @ 0x0005c900  size=10 ---- */
void FUN_0005c900(void)

{
  object_mark_used('Z');
  return;
}

/* ---- FUN_0005c910 @ 0x0005c910  size=77 ---- */
void FUN_0005c910(ushort param_1,ushort param_2)

{
  bool bVar1;
  
  if (param_2 != 3) {
    choice_set_selected(param_1,param_2,'\0');
    bVar1 = choice_is_asked(param_1,0);
    if (bVar1) {
      bVar1 = choice_is_asked(param_1,1);
      if (bVar1) {
        choice_set_selected(param_1,2,'\x01');
      }
    }
  }
  return;
}

/* ---- FUN_0005c960 @ 0x0005c960  size=10 ---- */
void FUN_0005c960(void)

{
  race_set_met('\x0e');
  return;
}

/* ---- FUN_0005c970 @ 0x0005c970  size=8 ---- */
void FUN_0005c970(void)

{
  DAT_000b48e4 = 1;
  return;
}

/* ---- FUN_0005c980 @ 0x0005c980  size=8 ---- */
void FUN_0005c980(void)

{
  DAT_000b48e2 = 1;
  return;
}

/* ---- FUN_0005caf0 @ 0x0005caf0  size=481 ---- */
void FUN_0005caf0(void)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  
  choice_set_selected(0x830e,4,DAT_000b488d);
  choice_set_selected(0x830e,3,DAT_000b4891);
  choice_set_selected(0x830e,5,DAT_000b491f);
  choice_set_selected(0x830e,6,DAT_000b48e7);
  uVar3 = queue_is_scheduled(0x117b0);
  if ((char)uVar3 == '\0') {
    bVar1 = choice_is_asked(0x6ab,0);
    if (bVar1) goto LAB_0005cb70;
    cVar2 = '\x01';
  }
  else {
LAB_0005cb70:
    cVar2 = '\0';
  }
  choice_set_selected(0x830e,7,cVar2);
  choice_set_selected(0x830e,7,DAT_000b491e);
  choice_set_selected(0x8325,0,'\x01');
  choice_set_selected(0x8325,1,'\x01');
  choice_set_selected(0x8325,2,'\x01');
  choice_set_selected(0x8325,3,'\x01');
  choice_set_selected(0x8325,4,DAT_000b488d);
  uVar4 = object_is_absent('^');
  if ((char)uVar4 == '\0') {
LAB_0005cc1d:
    cVar2 = '\0';
  }
  else {
    uVar4 = race_is_met('\a');
    if ((char)uVar4 != '\0') goto LAB_0005cc1d;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8325,5,cVar2);
  choice_set_selected(0x8327,0,'\x01');
  choice_set_selected(0x8327,1,DAT_000b4880);
  uVar4 = object_is_absent('X');
  if ((char)uVar4 == '\0') {
LAB_0005cc7f:
    cVar2 = '\0';
  }
  else {
    bVar1 = object_test_flag('X',0x40);
    if (!bVar1) goto LAB_0005cc7f;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8328,3,cVar2);
  uVar4 = object_is_absent('X');
  if ((char)uVar4 != '\0') {
    bVar1 = object_test_flag('X',0x40);
    if (bVar1) {
      cVar2 = '\x01';
      goto LAB_0005ccbb;
    }
  }
  cVar2 = '\0';
LAB_0005ccbb:
  choice_set_selected(0x8329,4,cVar2);
  return;
}

/* ---- FUN_0005cd10 @ 0x0005cd10  size=30 ---- */
void FUN_0005cd10(void)

{
  race_set_class('\a','\0');
  queue_schedule_event(0x116c0,1);
  return;
}

/* ---- FUN_0005cd90 @ 0x0005cd90  size=30 ---- */
undefined4 FUN_0005cd90(void)

{
  uint uVar1;
  
  uVar1 = FUN_0006171c();
  return CONCAT22((short)((ulonglong)((longlong)(int)uVar1 / 3) >> 0x10),
                  *(undefined2 *)(&DAT_000dbba0 + ((int)uVar1 % 3) * 2));
}

/* ---- FUN_0005cdb0 @ 0x0005cdb0  size=48 ---- */
void FUN_0005cdb0(ushort param_1,short param_2)

{
  if (param_2 == 2) {
    choice_set_selected(param_1,2,'\0');
    choice_set_selected(param_1,3,'\x01');
  }
  return;
}

/* ---- FUN_0005cdf0 @ 0x0005cdf0  size=8 ---- */
void FUN_0005cdf0(void)

{
  DAT_000b48e8 = 1;
  return;
}

/* ---- FUN_0005ce00 @ 0x0005ce00  size=18 ---- */
void FUN_0005ce00(void)

{
  queue_schedule_event(0x117b0,2);
  return;
}

/* ---- FUN_0005ce20 @ 0x0005ce20  size=18 ---- */
void FUN_0005ce20(void)

{
  race_set_class('\x0f','\x02');
  return;
}

/* ---- FUN_0005ce40 @ 0x0005ce40  size=65 ---- */
void FUN_0005ce40(ushort param_1,short param_2)

{
  if (param_2 == 3) {
    choice_set_selected(param_1,3,'\0');
    choice_set_selected(param_1,4,'\x01');
    choice_set_selected(param_1,5,'\x01');
  }
  return;
}

/* ---- FUN_0005ce90 @ 0x0005ce90  size=8 ---- */
void FUN_0005ce90(void)

{
  DAT_000b48f0 = 1;
  return;
}
