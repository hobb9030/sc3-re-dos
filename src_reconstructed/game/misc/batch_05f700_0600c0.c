/* ==================================================================
 * src_reconstructed/game/misc/batch_05f700_0600c0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0005f700@0005f700, FUN_0005f720@0005f720, FUN_0005f740@0005f740, FUN_0005f760@0005f760, FUN_0005f7c0@0005f7c0, FUN_0005f7e0@0005f7e0, FUN_0005f900@0005f900, FUN_0005fb80@0005fb80, FUN_0005fb90@0005fb90, FUN_0005fbb0@0005fbb0, FUN_0005fbc0@0005fbc0, FUN_0005fbd0@0005fbd0, FUN_0005fbe0@0005fbe0, FUN_0005fc40@0005fc40, FUN_0005fd40@0005fd40, FUN_0005fd50@0005fd50, FUN_0005fd70@0005fd70, FUN_0005fd90@0005fd90, FUN_0005fe70@0005fe70, FUN_00060030@00060030, FUN_00060040@00060040, FUN_00060060@00060060, FUN_00060080@00060080, FUN_000600a0@000600a0, FUN_000600c0@000600c0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0005f700 @ 0x0005f700  size=28 ---- */
void FUN_0005f700(void)

{
  race_set_class('\x1a','\x02');
  queue_cancel_event(0x121d0);
  return;
}

/* ---- FUN_0005f720 @ 0x0005f720  size=19 ---- */
void FUN_0005f720(void)

{
  object_consume('Y');
  DAT_000b4929 = 0;
  return;
}

/* ---- FUN_0005f740 @ 0x0005f740  size=10 ---- */
void FUN_0005f740(void)

{
  race_set_met('\x1a');
  return;
}

/* ---- FUN_0005f760 @ 0x0005f760  size=89 ---- */
undefined4 FUN_0005f760(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = DAT_000b492c;
  DAT_000b492c = DAT_000b492c + 1;
  switch(iVar1) {
  case 0:
    return 0xc15;
  case 1:
    return 0xc17;
  case 2:
    return 0xc1a;
  case 3:
    return 0xc1c;
  default:
    uVar2 = FUN_0006171c();
    return CONCAT22((short)((ulonglong)((longlong)(int)uVar2 / 4) >> 0x10),
                    *(undefined2 *)(&DAT_000dbbf0 + ((int)uVar2 % 4) * 2));
  }
}

/* ---- FUN_0005f7c0 @ 0x0005f7c0  size=27 ---- */
void FUN_0005f7c0(ushort param_1,ushort param_2)

{
  if (param_2 != 2) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005f7e0 @ 0x0005f7e0  size=15 ---- */
void FUN_0005f7e0(void)

{
  queue_schedule_event(0x118f0,0);
  return;
}

/* ---- FUN_0005f900 @ 0x0005f900  size=591 ---- */
void FUN_0005f900(void)

{
  char cVar1;
  undefined4 uVar2;
  
  choice_set_selected(0x850f,0,'\x01');
  choice_set_selected(0x850f,1,DAT_000b488d);
  choice_set_selected(0x850f,2,DAT_000b4891);
  choice_set_selected(0x850f,3,'\x01');
  choice_set_selected(0x850f,4,'\x01');
  if ((DAT_000b4885 == '\0') || (DAT_000b4852 != 0xd3)) {
    cVar1 = '\0';
  }
  else {
    cVar1 = '\x01';
  }
  choice_set_selected(0x850f,5,cVar1);
  if ((DAT_000b4885 == '\0') || (DAT_000b4852 != 0xd3)) {
    cVar1 = '\0';
  }
  else {
    cVar1 = '\x01';
  }
  choice_set_selected(0x8518,2,cVar1);
  choice_set_selected(0x852e,0,'\x01');
  choice_set_selected(0x852e,1,DAT_000b488d);
  choice_set_selected(0x852e,2,DAT_000b4891);
  choice_set_selected(0x852e,3,'\x01');
  choice_set_selected(0x852e,4,'\0');
  choice_set_selected(0x852e,5,'\x01');
  choice_set_selected(0x852e,6,'\x01');
  uVar2 = object_is_absent('O');
  choice_set_selected(0x852e,7,(char)uVar2);
  choice_set_selected(0x852e,8,'\0');
  choice_set_selected(0x852e,9,'\0');
  choice_set_selected(0x852e,10,'\0');
  choice_set_selected(0x852e,0xb,DAT_000b48e6);
  uVar2 = object_is_absent('N');
  choice_set_selected(0x852e,0xc,(char)uVar2);
  choice_set_selected(0x852e,0xd,DAT_000b492a);
  uVar2 = object_is_absent('P');
  choice_set_selected(0x852e,0xe,(char)uVar2);
  choice_set_selected(0x8532,2,DAT_000b4940);
  choice_set_selected(0x8532,3,DAT_000b4940);
  choice_set_selected(0x8519,1,DAT_000b488b);
  return;
}

/* ---- FUN_0005fb80 @ 0x0005fb80  size=1 ---- */
void FUN_0005fb80(void)

{
  return;
}

/* ---- FUN_0005fb90 @ 0x0005fb90  size=27 ---- */
void FUN_0005fb90(ushort param_1,ushort param_2)

{
  if (param_2 != 6) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005fbb0 @ 0x0005fbb0  size=15 ---- */
void FUN_0005fbb0(void)

{
  DAT_000b4939 = 1;
  DAT_000b4881 = 1;
  return;
}

/* ---- FUN_0005fbc0 @ 0x0005fbc0  size=8 ---- */
void FUN_0005fbc0(void)

{
  DAT_000b4881 = 1;
  return;
}

/* ---- FUN_0005fbd0 @ 0x0005fbd0  size=8 ---- */
void FUN_0005fbd0(void)

{
  DAT_000b4938 = 1;
  return;
}

/* ---- FUN_0005fbe0 @ 0x0005fbe0  size=37 ---- */
void FUN_0005fbe0(void)

{
  race_set_class('\x1b','\0');
  race_set_flag('\x1b',0x10,'\x01');
  return;
}

/* ---- FUN_0005fc40 @ 0x0005fc40  size=252 ---- */
void FUN_0005fc40(ushort param_1,ushort param_2)

{
  switch(param_2) {
  case 2:
    choice_set_selected(param_1,param_2,'\0');
    choice_set_selected(param_1,3,'\x01');
    return;
  case 3:
    choice_set_selected(param_1,param_2,'\0');
    choice_set_selected(param_1,4,'\x01');
    return;
  default:
    choice_set_selected(param_1,param_2,'\0');
switchD_0005fc57_caseD_d:
    return;
  case 7:
    choice_set_selected(param_1,param_2,'\0');
    choice_set_selected(param_1,8,'\x01');
    return;
  case 8:
    choice_set_selected(param_1,param_2,'\0');
    choice_set_selected(param_1,9,'\x01');
    return;
  case 9:
    choice_set_selected(param_1,param_2,'\0');
    choice_set_selected(param_1,10,'\x01');
    return;
  case 0xf:
    goto switchD_0005fc57_caseD_d;
  }
}

/* ---- FUN_0005fd40 @ 0x0005fd40  size=8 ---- */
void FUN_0005fd40(void)

{
  DAT_000b4940 = 1;
  return;
}

/* ---- FUN_0005fd50 @ 0x0005fd50  size=18 ---- */
void FUN_0005fd50(void)

{
  race_set_class('\x1b','\x01');
  return;
}

/* ---- FUN_0005fd70 @ 0x0005fd70  size=27 ---- */
void FUN_0005fd70(ushort param_1,ushort param_2)

{
  if (param_2 != 3) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_0005fd90 @ 0x0005fd90  size=10 ---- */
void FUN_0005fd90(void)

{
  planet_mark_explored(0x214);
  return;
}

/* ---- FUN_0005fe70 @ 0x0005fe70  size=390 ---- */
void FUN_0005fe70(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  
  choice_set_selected(0x855c,0,DAT_000b4949 == '\0');
  choice_set_selected(0x855c,2,DAT_000b488d);
  choice_set_selected(0x855c,1,'\x01');
  if ((DAT_000b4949 == '\0') || (DAT_000b4948 != '\0')) {
LAB_0005fede:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x855c,3);
    if (bVar1) goto LAB_0005fede;
    cVar2 = '\x01';
  }
  choice_set_selected(0x855c,3,cVar2);
  if (DAT_000b4948 == '\0') {
LAB_0005ff13:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x855c,4);
    if (bVar1) goto LAB_0005ff13;
    cVar2 = '\x01';
  }
  choice_set_selected(0x855c,4,cVar2);
  if (DAT_000b494a == '\0') {
LAB_0005ff48:
    cVar2 = '\0';
  }
  else {
    bVar1 = choice_is_asked(0x855c,5);
    if (bVar1) goto LAB_0005ff48;
    cVar2 = '\x01';
  }
  choice_set_selected(0x855c,5,cVar2);
  choice_set_selected(0x855c,6,DAT_000b494e);
  bVar1 = choice_is_asked(0x521,0);
  if (bVar1) {
    uVar3 = object_is_absent('e');
    if ((char)uVar3 != '\0') goto LAB_0005ffa9;
    bVar1 = object_test_flag('e',4);
    if (bVar1) goto LAB_0005ffa9;
    cVar2 = '\x01';
  }
  else {
LAB_0005ffa9:
    cVar2 = '\0';
  }
  choice_set_selected(0x855c,7,cVar2);
  uVar3 = object_is_absent('^');
  if ((char)uVar3 != '\0') {
    uVar3 = race_is_met('\x1c');
    if ((char)uVar3 == '\0') {
      cVar2 = '\x01';
      goto LAB_0005ffe0;
    }
  }
  cVar2 = '\0';
LAB_0005ffe0:
  choice_set_selected(0x855c,8,cVar2);
  return;
}

/* ---- FUN_00060030 @ 0x00060030  size=8 ---- */
void FUN_00060030(void)

{
  DAT_000b494d = 1;
  return;
}

/* ---- FUN_00060040 @ 0x00060040  size=23 ---- */
void FUN_00060040(void)

{
  DAT_000b494d = 0;
  race_set_class('\x1c','\0');
  return;
}

/* ---- FUN_00060060 @ 0x00060060  size=18 ---- */
void FUN_00060060(void)

{
  race_set_class('\x1c','\x01');
  return;
}

/* ---- FUN_00060080 @ 0x00060080  size=27 ---- */
void FUN_00060080(ushort param_1,ushort param_2)

{
  if (param_2 != 9) {
    choice_set_selected(param_1,param_2,'\0');
  }
  return;
}

/* ---- FUN_000600a0 @ 0x000600a0  size=18 ---- */
void FUN_000600a0(void)

{
  queue_schedule_event(0x11e50,1);
  return;
}

/* ---- FUN_000600c0 @ 0x000600c0  size=48 ---- */
void FUN_000600c0(ushort param_1,short param_2)

{
  if (param_2 == 2) {
    choice_set_selected(param_1,2,'\0');
    choice_set_selected(param_1,3,'\x01');
  }
  return;
}
