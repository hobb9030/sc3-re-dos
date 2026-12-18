/* ==================================================================
 * src_reconstructed/game/misc/batch_059f00_05a460.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00059f00@00059f00, FUN_00059f10@00059f10, FUN_00059f20@00059f20, FUN_00059f60@00059f60, FUN_00059ff0@00059ff0, FUN_0005a000@0005a000, FUN_0005a010@0005a010, FUN_0005a020@0005a020, FUN_0005a030@0005a030, FUN_0005a050@0005a050, FUN_0005a0d0@0005a0d0, FUN_0005a0f0@0005a0f0, FUN_0005a120@0005a120, FUN_0005a1a0@0005a1a0, FUN_0005a250@0005a250, FUN_0005a270@0005a270, FUN_0005a340@0005a340, FUN_0005a350@0005a350, FUN_0005a370@0005a370, FUN_0005a3a0@0005a3a0, FUN_0005a3c0@0005a3c0, FUN_0005a3f0@0005a3f0, FUN_0005a440@0005a440, FUN_0005a450@0005a450, FUN_0005a460@0005a460
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00059f00 @ 0x00059f00  size=8 ---- */
void FUN_00059f00(void)

{
  DAT_000b48cf = 1;
  return;
}

/* ---- FUN_00059f10 @ 0x00059f10  size=15 ---- */
void FUN_00059f10(void)

{
  race_set_class('\b','\0');
  return;
}

/* ---- FUN_00059f20 @ 0x00059f20  size=18 ---- */
void FUN_00059f20(void)

{
  race_set_class('\b','\x01');
  return;
}

/* ---- FUN_00059f60 @ 0x00059f60  size=144 ---- */
undefined4 FUN_00059f60(undefined4 param_1,ushort param_2)

{
  ushort uVar1;
  
  switch(param_2) {
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  default:
    goto switchD_00059f76_caseD_5;
  case 6:
  case 7:
  case 8:
    uVar1 = 7;
  }
  choice_set_selected((ushort)param_1,uVar1,'\x01');
  param_1 = choice_set_selected((ushort)param_1,param_2,'\0');
switchD_00059f76_caseD_5:
  return param_1;
}

/* ---- FUN_00059ff0 @ 0x00059ff0  size=1 ---- */
void FUN_00059ff0(void)

{
  return;
}

/* ---- FUN_0005a000 @ 0x0005a000  size=8 ---- */
void FUN_0005a000(void)

{
  DAT_000b48f6 = 1;
  return;
}

/* ---- FUN_0005a010 @ 0x0005a010  size=10 ---- */
void FUN_0005a010(void)

{
  race_set_met('\b');
  return;
}

/* ---- FUN_0005a020 @ 0x0005a020  size=14 ---- */
void FUN_0005a020(undefined4 param_1,short param_2)

{
  if (param_2 == 5) {
    DAT_000b48d2 = 1;
  }
  return;
}

/* ---- FUN_0005a030 @ 0x0005a030  size=20 ---- */
void FUN_0005a030(undefined4 param_1,ushort param_2)

{
  if ((1 < param_2) && (param_2 < 5)) {
    DAT_000b48d2 = 1;
  }
  return;
}

/* ---- FUN_0005a050 @ 0x0005a050  size=8 ---- */
void FUN_0005a050(void)

{
  DAT_000b4881 = 1;
  return;
}

/* ---- FUN_0005a0d0 @ 0x0005a0d0  size=21 ---- */
void FUN_0005a0d0(ushort param_1,ushort param_2)

{
  choice_set_selected(param_1,param_2,'\0');
  return;
}

/* ---- FUN_0005a0f0 @ 0x0005a0f0  size=18 ---- */
void FUN_0005a0f0(void)

{
  queue_schedule_event(0x10bc0,1);
  return;
}

/* ---- FUN_0005a120 @ 0x0005a120  size=10 ---- */
void FUN_0005a120(void)

{
  DAT_000b4856 = 0x15;
  return;
}

/* ---- FUN_0005a1a0 @ 0x0005a1a0  size=124 ---- */
void FUN_0005a1a0(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  
  if (DAT_000b4891 == '\0') {
LAB_0005a1b8:
    cVar2 = '\0';
  }
  else {
    bVar1 = encounter_is_none();
    if (!bVar1) goto LAB_0005a1b8;
    cVar2 = '\x01';
  }
  choice_set_selected(0x8258,2,cVar2);
  choice_set_selected(0x8258,3,DAT_000b488d);
  uVar3 = object_is_absent('^');
  if ((char)uVar3 != '\0') {
    uVar3 = race_is_met('\n');
    if ((char)uVar3 == '\0') {
      cVar2 = '\x01';
      goto LAB_0005a206;
    }
  }
  cVar2 = '\0';
LAB_0005a206:
  choice_set_selected(0x8258,4,cVar2);
  return;
}

/* ---- FUN_0005a250 @ 0x0005a250  size=30 ---- */
undefined4 FUN_0005a250(void)

{
  uint uVar1;
  
  uVar1 = FUN_0006171c();
  return CONCAT22((short)((ulonglong)((longlong)(int)uVar1 / 4) >> 0x10),
                  *(undefined2 *)(&DAT_000dba64 + ((int)uVar1 % 4) * 2));
}

/* ---- FUN_0005a270 @ 0x0005a270  size=202 ---- */
undefined4 FUN_0005a270(undefined4 param_1)

{
  uint uVar1;
  undefined2 *puVar2;
  undefined4 unaff_EDX;
  
  puVar2 = object_get('S');
  uVar1 = *(uint *)(puVar2 + 5);
  if (uVar1 < 0x32) {
    if (uVar1 < 0x14) {
      if (uVar1 == 10) {
        return 0x4e4;
      }
    }
    else {
      if (uVar1 < 0x15) {
        return 0x4e5;
      }
      if (0x1d < uVar1) {
        if (uVar1 < 0x1f) {
          return 0x4e6;
        }
        if (uVar1 != 0x28) {
          return unaff_EDX;
        }
        return 0x4e7;
      }
    }
  }
  else {
    if (uVar1 < 0x33) {
      return 0x4e8;
    }
    if (uVar1 < 0x50) {
      if (0x3b < uVar1) {
        if (uVar1 < 0x3d) {
          return 0x4e9;
        }
        if (uVar1 != 0x46) {
          return unaff_EDX;
        }
        return 0x4ea;
      }
    }
    else {
      if (uVar1 < 0x51) {
        return 0x4eb;
      }
      if (0x59 < uVar1) {
        if (uVar1 < 0x5b) {
          return 0x4ec;
        }
        if (uVar1 != 100) {
          return unaff_EDX;
        }
        unaff_EDX = 0x4ed;
      }
    }
  }
  return unaff_EDX;
}

/* ---- FUN_0005a340 @ 0x0005a340  size=6 ---- */
undefined4 FUN_0005a340(void)

{
  return 0x4ee;
}

/* ---- FUN_0005a350 @ 0x0005a350  size=31 ---- */
uint FUN_0005a350(void)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar1 = object_is_absent('e');
  if ((char)uVar1 != '\0') {
    return 0x8270;
  }
  uVar2 = FUN_0005a250();
  return uVar2 & 0xffff;
}

/* ---- FUN_0005a370 @ 0x0005a370  size=47 ---- */
void FUN_0005a370(void)

{
  DAT_000b4886 = 1;
  object_mark_used('e');
  object_mark_used('8');
  queue_schedule_event(0x12740,0);
  dialog_end();
  return;
}

/* ---- FUN_0005a3a0 @ 0x0005a3a0  size=20 ---- */
void FUN_0005a3a0(void)

{
  queue_schedule_event(0x12760,0);
  dialog_end();
  return;
}

/* ---- FUN_0005a3c0 @ 0x0005a3c0  size=33 ---- */
int FUN_0005a3c0(void)

{
  bool bVar1;
  
  bVar1 = object_test_flag('Z',0x40);
  return bVar1 + 0x546;
}

/* ---- FUN_0005a3f0 @ 0x0005a3f0  size=77 ---- */
void FUN_0005a3f0(void)

{
  int iVar1;
  
  iVar1 = race_get_dialog_node('\n');
  if ((short)iVar1 == 3) {
    iVar1 = 0xe4;
  }
  else {
    iVar1 = 0xcf;
  }
  dialog_clip_play(iVar1);
  iVar1 = race_get_dialog_node('\n');
  iVar1 = dialog_portrait_index('\n',(short)iVar1);
  dialog_draw_portrait((short)iVar1);
  DAT_000b4856 = 8;
  return;
}

/* ---- FUN_0005a440 @ 0x0005a440  size=10 ---- */
void FUN_0005a440(void)

{
  object_consume(';');
  return;
}

/* ---- FUN_0005a450 @ 0x0005a450  size=8 ---- */
void FUN_0005a450(void)

{
  DAT_000b488d = 1;
  return;
}

/* ---- FUN_0005a460 @ 0x0005a460  size=8 ---- */
void FUN_0005a460(void)

{
  DAT_000b491f = 1;
  return;
}
