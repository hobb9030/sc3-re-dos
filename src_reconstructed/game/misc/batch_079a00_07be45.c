/* ==================================================================
 * src_reconstructed/game/misc/batch_079a00_07be45.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00079a00@00079a00, FUN_00079a70@00079a70, FUN_00079a80@00079a80, FUN_00079b80@00079b80, FUN_00079cc0@00079cc0, FUN_00079f40@00079f40, FUN_0007a040@0007a040, FUN_0007a0d0@0007a0d0, FUN_0007a260@0007a260, FUN_0007ac00@0007ac00, FUN_0007b420@0007b420, FUN_0007b4a0@0007b4a0, FUN_0007b510@0007b510, FUN_0007b590@0007b590, FUN_0007b630@0007b630, FUN_0007b650@0007b650, FUN_0007b6b0@0007b6b0, FUN_0007b780@0007b780, FUN_0007b840@0007b840, FUN_0007b930@0007b930, FUN_0007ba50@0007ba50, FUN_0007bb00@0007bb00, FUN_0007bdc3@0007bdc3, FUN_0007bdf7@0007bdf7, FUN_0007be45@0007be45
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00079a00 @ 0x00079a00  size=64 ---- */
void FUN_00079a00(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = iVar2 + 4;
    *(undefined4 *)((int)&DAT_00117ae4 + iVar2) = 0;
    *(undefined4 *)((int)&DAT_00117abc + iVar2) = 0;
    iVar2 = iVar1;
  } while (iVar1 != 0x28);
  _DAT_00117b18 = 0xf;
  _DAT_00117b24 = 0x1a;
  return;
}

/* ---- FUN_00079a70 @ 0x00079a70  size=16 ---- */
undefined4 FUN_00079a70(undefined4 param_1)

{
  undefined4 uVar1;
  
  uVar1 = _DAT_00117b18;
  _DAT_00117b18 = param_1;
  return uVar1;
}

/* ---- FUN_00079a80 @ 0x00079a80  size=225 ---- */
void FUN_00079a80(int param_1,int param_2)

{
  uint uVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  short sVar8;
  undefined4 uStack_30;
  short local_2a;
  short local_26;
  short local_22;
  
  if ((((-1 < param_1) && (param_1 < DAT_000dc54c)) && (-1 < param_2)) &&
     (param_2 <= (int)(&DAT_00117abc)[param_1])) {
    iVar3 = 8;
    puVar6 = (undefined4 *)((&DAT_00117ae4)[param_1] + param_2 * 0x20);
    puVar7 = &uStack_30;
    while( true ) {
      if (iVar3 == 0) break;
      iVar3 = iVar3 + -1;
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    uVar1 = (uint)uStack_30._1_1_;
    if ((uVar1 & 0x80) == 0) {
      sVar4 = uStack_30._2_2_ + 1;
      sVar5 = local_2a + 1;
      sVar2 = local_26 + -1;
      sVar8 = local_22 + -1;
      if (uVar1 == 1) {
        set_color(DAT_00117b18);
        fill_rect(2,sVar4,sVar5,sVar2,sVar8);
        set_color(0);
      }
      else {
        if (uVar1 != 2) {
          return;
        }
        set_color(0xd);
        fill_rect(2,sVar4,sVar5,sVar2,sVar8);
        set_color(0);
      }
      fill_rect(1,uStack_30._2_2_,local_2a,local_26,local_22);
    }
  }
  return;
}

/* ---- FUN_00079b80 @ 0x00079b80  size=315 ---- */
uint FUN_00079b80(void)

{
  uint uVar1;
  void *pvVar2;
  undefined1 *puVar3;
  short *psVar4;
  int in_stack_00000004;
  undefined4 in_stack_00000008;
  undefined4 in_stack_0000000c;
  undefined4 in_stack_00000010;
  undefined4 in_stack_00000014;
  undefined1 uStack00000018;
  byte in_stack_0000001c;
  undefined2 in_stack_00000020;
  
  if ((in_stack_00000004 < 0) || (DAT_000dc54c <= in_stack_00000004)) {
    return 0xffffffff;
  }
  uVar1 = (&DAT_00117abc)[in_stack_00000004];
  (&DAT_00117abc)[in_stack_00000004] = uVar1 + 1;
  if (uVar1 == 0) {
    pvVar2 = malloc(0x20);
    (&DAT_00117ae4)[in_stack_00000004] = pvVar2;
    FUN_0006b370((int)pvVar2,0xe);
  }
  else {
    pvVar2 = FUN_0006bbd0((void *)(&DAT_00117ae4)[in_stack_00000004],uVar1 * 0x20 + 0x20);
    (&DAT_00117ae4)[in_stack_00000004] = pvVar2;
  }
  puVar3 = (undefined1 *)((&DAT_00117ae4)[in_stack_00000004] + uVar1 * 0x20);
  *(undefined4 *)(puVar3 + 2) = in_stack_00000008;
  *(undefined4 *)(puVar3 + 6) = in_stack_0000000c;
  *(undefined4 *)(puVar3 + 10) = in_stack_00000010;
  *(undefined4 *)(puVar3 + 0xe) = in_stack_00000014;
  *puVar3 = uStack00000018;
  puVar3[1] = in_stack_0000001c;
  switch(_uStack00000018) {
  case 3:
  case 6:
    *(undefined4 *)(puVar3 + 0x14) = 0;
    *(undefined4 *)(puVar3 + 0x18) = 0;
    *(undefined4 *)(puVar3 + 0x1c) = 0;
    *(undefined2 *)(puVar3 + 0x12) = in_stack_00000020;
    break;
  case 4:
    if (1 < uVar1) {
      if (uVar1 < 3) {
        if ((in_stack_0000001c & 0x80) != 0) {
          return uVar1;
        }
        draw_sprite_at(DAT_00117b0c,(short)in_stack_00000008,(short)in_stack_0000000c);
        return uVar1;
      }
      if (4 < uVar1) {
        return uVar1;
      }
      psVar4 = DAT_00117b2c;
      if (uVar1 == 3) {
        psVar4 = DAT_00117b20;
      }
      draw_sprite_at(psVar4,(short)in_stack_00000008,(short)in_stack_0000000c);
      return uVar1;
    }
    if (uVar1 != 1) {
      return uVar1;
    }
  case 0:
  case 1:
    FUN_00079a80(in_stack_00000004,uVar1);
  }
  return uVar1;
}

/* ---- FUN_00079cc0 @ 0x00079cc0  size=187 ---- */
void FUN_00079cc0(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  
  if ((((-1 < param_1) && (param_1 < DAT_000dc54c)) && (-1 < param_2)) &&
     (param_2 <= (int)(&DAT_00117abc)[param_1])) {
    iVar3 = param_2 << 5;
    iVar2 = param_2;
    if (param_2 < (int)(&DAT_00117abc)[param_1]) {
      do {
        iVar2 = iVar2 + 1;
        FUN_0007ac00((char *)((&DAT_00117ae4)[param_1] + iVar3));
        iVar3 = iVar3 + 0x20;
      } while (iVar2 < (int)(&DAT_00117abc)[param_1]);
    }
    if (param_2 == 0) {
      if ((void *)(&DAT_00117ae4)[param_1] != (void *)0x0) {
        free((void *)(&DAT_00117ae4)[param_1]);
      }
      (&DAT_00117ae4)[param_1] = 0;
    }
    else {
      pvVar1 = FUN_0006bbd0((void *)(&DAT_00117ae4)[param_1],param_2 * 0x20 + 0x20);
      (&DAT_00117ae4)[param_1] = pvVar1;
    }
    (&DAT_00117abc)[param_1] = (int)(char)param_2;
  }
  return;
}

/* ---- FUN_00079f40 @ 0x00079f40  size=139 ---- */
void FUN_00079f40(int param_1,int param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined4 uStack_30;
  short local_2a;
  short local_26;
  short local_22;
  
  if ((((-1 < param_1) && (param_1 < DAT_000dc54c)) && (-1 < param_2)) &&
     (param_2 <= (int)(&DAT_00117abc)[param_1])) {
    puVar6 = (undefined4 *)((&DAT_00117ae4)[param_1] + param_2 * 0x20);
    puVar7 = &uStack_30;
    for (iVar5 = 8; sVar3 = local_22, sVar1 = local_2a, sVar2 = local_26, iVar5 != 0;
        iVar5 = iVar5 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar7 = puVar7 + 1;
    }
    set_color(DAT_00117b18);
    draw_begin_rect(uStack_30._2_2_,sVar1,sVar2,sVar3);
    uVar4 = fill_rect(2,uStack_30._2_2_,local_2a,local_26,local_22);
    draw_end(uVar4);
  }
  return;
}

/* ---- FUN_0007a040 @ 0x0007a040  size=129 ---- */
void FUN_0007a040(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  if (((-1 < param_1) && (param_1 < DAT_000dc54c)) &&
     (iVar1 = (&DAT_00117ae4)[param_1], (*(byte *)(iVar1 + 0x41) & 0x80) == 0)) {
    set_color(10);
    fill_rect(2,(short)*(undefined4 *)(iVar1 + 0x42) + 1,(short)*(undefined4 *)(iVar1 + 0x46),
              (short)*(undefined4 *)(iVar1 + 0x4a) + -1,(short)*(undefined4 *)(iVar1 + 0x4e));
    FUN_00079a80(param_1,1);
    iVar2 = *(int *)(iVar1 + 0x46);
    *(int *)(iVar1 + 0x46) = param_2;
    *(int *)(iVar1 + 0x4e) = *(int *)(iVar1 + 0x4e) + (param_2 - iVar2);
    draw_sprite_at(DAT_00117b0c,(short)*(undefined4 *)(iVar1 + 0x42),(short)param_2);
  }
  return;
}

/* ---- FUN_0007a0d0 @ 0x0007a0d0  size=118 ---- */
void FUN_0007a0d0(int param_1,int param_2)

{
  short *psVar1;
  int iVar2;
  undefined4 *puVar3;
  char *pcVar4;
  char local_30 [32];
  
  if ((((-1 < param_1) && (param_1 < DAT_000dc54c)) && (-1 < param_2)) &&
     ((param_2 <= (int)(&DAT_00117abc)[param_1] && ((param_2 == 3 || (param_2 == 4)))))) {
    puVar3 = (undefined4 *)(param_2 * 0x20 + (&DAT_00117ae4)[param_1]);
    pcVar4 = local_30;
    for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
      *(undefined4 *)pcVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      pcVar4 = (char *)((int)pcVar4 + 4);
    }
    if (local_30[0] == '\x04') {
      psVar1 = DAT_00117b14;
      if (param_2 == 3) {
        psVar1 = DAT_00117b10;
      }
      draw_sprite_at(psVar1,(short)local_30._2_4_,(short)local_30._6_4_);
    }
  }
  return;
}

/* ---- FUN_0007a260 @ 0x0007a260  size=138 ---- */
undefined4 FUN_0007a260(int param_1,int param_2,undefined4 *param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined1 auStack_28 [6];
  undefined4 local_22;
  
  if ((((param_1 < 0) || (DAT_000dc54c <= param_1)) || (param_2 < 0)) ||
     ((int)(&DAT_00117abc)[param_1] < param_2)) {
    if (param_3 != (undefined4 *)0x0) {
      *param_3 = 0;
    }
    if (param_4 != (undefined4 *)0x0) {
      *param_4 = 0;
    }
    uVar1 = 0;
  }
  else {
    puVar3 = (undefined4 *)((&DAT_00117ae4)[param_1] + param_2 * 0x20);
    puVar4 = (undefined4 *)auStack_28;
    for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    if ((auStack_28[1] & 0x80) != 0) {
      return 0;
    }
    if (param_3 != (undefined4 *)0x0) {
      *param_3 = auStack_28._2_4_;
    }
    if (param_4 != (undefined4 *)0x0) {
      *param_4 = local_22;
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* ---- FUN_0007ac00 @ 0x0007ac00  size=25 ---- */
void FUN_0007ac00(char *param_1)

{
  if ((*param_1 == '\x03') && (*(void **)(param_1 + 0x1c) != (void *)0x0)) {
    free(*(void **)(param_1 + 0x1c));
  }
  return;
}

/* ---- FUN_0007b420 @ 0x0007b420  size=115 ---- */
void FUN_0007b420(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_000ddf00;
  if (-1 < param_1) {
    (&DAT_00117b70)[param_1] = 0xffffffff;
    if (param_1 == iVar1) {
      DAT_000ddf00 = -1;
    }
    iVar1 = 0;
    iVar2 = 0;
    _DAT_000ddf04 = 0;
    do {
      if ((*(int *)((int)&DAT_00117b70 + iVar2) != -1) &&
         (_DAT_000ddf04 = iVar1 + 1, DAT_000ddf00 < 0)) {
        DAT_000ddf00 = iVar1;
      }
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 4;
    } while (iVar1 < 2);
    DAT_000ddf08 = 0xffffffff;
    DAT_000ddf0c = 0xffffffff;
    DAT_000ddf10 = 0xffffffff;
  }
  return;
}

/* ---- FUN_0007b4a0 @ 0x0007b4a0  size=18 ---- */
undefined4 FUN_0007b4a0(int param_1)

{
  if (param_1 < 0) {
    return 0xffffffff;
  }
  return (&DAT_00117b70)[param_1];
}

/* ---- FUN_0007b510 @ 0x0007b510  size=113 ---- */
void FUN_0007b510(int param_1)

{
  if (-1 < DAT_000ddf00) {
    FUN_0007bb00(0);
    do {
      if (param_1 < 1) {
        DAT_000ddf00 = DAT_000ddf00 + -1;
        if (DAT_000ddf00 < 0) {
          DAT_000ddf00 = 9;
        }
      }
      else {
        DAT_000ddf00 = DAT_000ddf00 + 1;
        if (DAT_000ddf00 == 10) {
          DAT_000ddf00 = 0;
        }
      }
    } while (0x7fffffff < (uint)(&DAT_00117b70)[DAT_000ddf00]);
    FUN_0007bb00(1);
  }
  return;
}

/* ---- FUN_0007b590 @ 0x0007b590  size=152 ---- */
undefined4 FUN_0007b590(int param_1)

{
  int iVar1;
  int iVar2;
  int local_18;
  undefined4 local_14;
  
  load_font(0);
  iVar1 = FUN_0007b4a0(DAT_000ddf00);
  if ((-1 < iVar1) && (iVar1 = iVar1 * 4, *(int *)(&DAT_00117b50 + iVar1) != 0)) {
    text_context_get_origin(DAT_000ddf00,&local_14,&local_18);
    iVar2 = (param_1 - (local_18 + DAT_00115428)) / DAT_00115430;
    *(int *)(&DAT_00117b58 + iVar1) = *(int *)(&DAT_00117b60 + iVar1) + iVar2;
    FUN_0007b930(0);
    if ((-1 < iVar2) &&
       ((iVar2 < *(int *)(&DAT_00117b48 + iVar1) && (iVar2 < *(int *)(&DAT_00117b50 + iVar1))))) {
      return 1;
    }
  }
  return 0;
}

/* ---- FUN_0007b630 @ 0x0007b630  size=23 ---- */
undefined4 FUN_0007b630(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_0007b4a0(param_1);
  if (iVar1 < 0) {
    return 0xffffffff;
  }
  return *(undefined4 *)(&DAT_00117b58 + iVar1 * 4);
}

/* ---- FUN_0007b650 @ 0x0007b650  size=20 ---- */
undefined4 FUN_0007b650(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_0007b4a0(param_1);
  if (iVar1 < 0) {
    return 0;
  }
  return *(undefined4 *)(&DAT_00117b50 + iVar1 * 4);
}

/* ---- FUN_0007b6b0 @ 0x0007b6b0  size=25 ---- */
undefined4 FUN_0007b6b0(void)

{
  int iVar1;
  
  iVar1 = FUN_0007b4a0(DAT_000ddf00);
  if (iVar1 < 0) {
    return 0;
  }
  return *(undefined4 *)(&DAT_00117b48 + iVar1 * 4);
}

/* ---- FUN_0007b780 @ 0x0007b780  size=188 ---- */
void FUN_0007b780(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int local_30;
  undefined4 local_2c;
  uint local_28;
  int local_24;
  short local_20 [2];
  short local_1c [2];
  
  local_24 = param_1;
  iVar3 = FUN_0007b4a0(DAT_000ddf00);
  if ((-1 < iVar3) && (iVar3 = iVar3 * 4, 1 < *(int *)(&DAT_00117b50 + iVar3))) {
    iVar1 = *(int *)(&DAT_00117b40 + iVar3);
    iVar2 = *(int *)(&DAT_00117b38 + iVar3);
    FUN_0007a260(DAT_000ddf00,2,&local_2c,&local_30);
    local_28 = iVar2 - iVar1;
    iVar6 = local_30;
    do {
      iVar4 = mouse_get_state(local_20,local_1c);
      iVar5 = (local_1c[0] + local_30) - local_24;
      if (iVar5 < iVar1) {
        iVar5 = iVar1;
      }
      if (iVar2 < iVar5) {
        iVar5 = iVar2;
      }
      if (iVar6 != iVar5) {
        *(uint *)(&DAT_00117b58 + iVar3) =
             (uint)((iVar5 - iVar1) * *(int *)(&DAT_00117b50 + iVar3)) / local_28;
        FUN_0007b930(0);
        iVar6 = iVar5;
      }
    } while (iVar4 != 0);
  }
  return;
}

/* ---- FUN_0007b840 @ 0x0007b840  size=190 ---- */
void FUN_0007b840(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char local_1c;
  
  iVar2 = FUN_0007b4a0(DAT_000ddf00);
  if ((-1 < iVar2) && (iVar1 = iVar2 * 4, 0 < *(int *)(&DAT_00117b50 + iVar1))) {
    iVar3 = tolower(param_1);
    iVar5 = (int)(char)(&DAT_00117c2e)[iVar2];
    iVar6 = iVar5 * 4;
    while( true ) {
      local_1c = (char)iVar3;
      iVar4 = tolower((int)**(char **)(iVar6 + *(int *)(&DAT_00117b68 + iVar1)));
      if ((local_1c <= iVar4) || (*(int *)(&DAT_00117b50 + iVar1) <= iVar5)) break;
      iVar6 = iVar6 + 4;
      iVar5 = iVar5 + 1;
    }
    iVar2 = iVar2 * 4;
    *(int *)(&DAT_00117b58 + iVar2) = iVar5;
    if ((*(int *)(&DAT_00117b60 + iVar2) < iVar5) &&
       (*(int *)(&DAT_00117b60 + iVar2) =
             *(int *)(&DAT_00117b50 + iVar2) - *(int *)(&DAT_00117b48 + iVar2),
       *(int *)(&DAT_00117b50 + iVar2) - *(int *)(&DAT_00117b48 + iVar2) < 0)) {
      *(undefined4 *)(&DAT_00117b60 + iVar2) = 0;
    }
    FUN_0007b930(0);
  }
  return;
}

/* ---- FUN_0007b930 @ 0x0007b930  size=274 ---- */
void FUN_0007b930(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = FUN_0007b4a0(DAT_000ddf00);
  if ((-1 < iVar2) && (iVar4 = iVar2 * 4, 0 < *(int *)(&DAT_00117b50 + iVar4))) {
    iVar1 = *(int *)(&DAT_00117b60 + iVar4);
    if ((param_1 < -1) || (1 < param_1)) {
      iVar4 = iVar2 * 4;
      iVar5 = iVar1 + param_1;
      iVar6 = *(int *)(&DAT_00117b50 + iVar4) - *(int *)(&DAT_00117b48 + iVar4);
      if (iVar6 < iVar5) {
        iVar5 = *(int *)(&DAT_00117b50 + iVar4) + -1;
        if (iVar6 < 0) {
          iVar6 = 0;
        }
      }
      else {
        iVar6 = iVar5;
        if (iVar5 < 0) {
          iVar5 = 0;
          iVar6 = iVar5;
        }
      }
    }
    else {
      iVar5 = *(int *)(&DAT_00117b58 + iVar4) + param_1;
      if (iVar5 < 0) {
        iVar5 = 0;
      }
      else if (*(int *)(&DAT_00117b50 + iVar4) + -1 < iVar5) {
        iVar5 = *(int *)(&DAT_00117b50 + iVar4) + -1;
      }
      iVar6 = iVar5;
      if (((iVar1 <= iVar5) &&
          (iVar4 = (iVar5 - *(int *)(&DAT_00117b48 + iVar2 * 4)) + 1, iVar6 = iVar1, iVar1 < iVar4))
         && (iVar6 = iVar4, iVar4 < 0)) {
        iVar6 = 0;
      }
    }
    iVar2 = iVar2 * 4;
    iVar4 = *(int *)(&DAT_00117b40 + iVar2);
    iVar1 = *(int *)(&DAT_00117b50 + iVar2);
    *(int *)(&DAT_00117b60 + iVar2) = iVar6;
    *(int *)(&DAT_00117b58 + iVar2) = iVar5;
    if (1 < iVar1) {
      iVar4 = iVar4 + ((iVar5 * (*(int *)(&DAT_00117b38 + iVar2) - iVar4) + iVar1) - 2U) /
                      (iVar1 - 1U);
    }
    draw_begin();
    FUN_0007a040(DAT_000ddf00,iVar4);
    uVar3 = FUN_0007bb00(1);
    draw_end(uVar3);
  }
  return;
}

/* ---- FUN_0007ba50 @ 0x0007ba50  size=165 ---- */
void FUN_0007ba50(int param_1,int param_2,int param_3,char *param_4,short param_5)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  
  iVar8 = DAT_00115424 * param_2 + DAT_0011542c;
  sVar4 = (short)DAT_0011542c;
  sVar1 = (short)DAT_00115424;
  iVar7 = DAT_00115428 + param_3 * DAT_00115430;
  sVar2 = (short)DAT_00115430;
  sVar3 = (short)iVar7;
  if (param_1 == 0) {
    uVar5 = 0xd;
  }
  else {
    uVar5 = 0;
  }
  set_color(uVar5);
  fill_rect(2,((short)iVar8 - sVar4) + 1,sVar3,((short)param_2 + param_5) * sVar1 + -1,
            sVar2 + sVar3 + -1);
  if (param_1 == 0) {
    uVar6 = 0;
  }
  else {
    uVar6 = 0xd;
  }
  set_text_colors(uVar6,0xffffffff);
  set_text_pos(iVar8,iVar7);
  draw_text(param_4);
  return;
}

/* ---- FUN_0007bb00 @ 0x0007bb00  size=651 ---- */
void FUN_0007bb00(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  char local_94 [80];
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  
  local_2c = param_1;
  iVar2 = FUN_0007b4a0(DAT_000ddf00);
  if (-1 < iVar2) {
    iVar4 = iVar2 * 4;
    local_40 = *(int *)(&DAT_00117b60 + iVar4);
    local_20 = *(int *)(&DAT_00117b58 + iVar4);
    local_28 = *(int *)(&DAT_00117b48 + iVar4);
    local_24 = iVar2;
    load_font(0);
    iVar1 = *(int *)(&DAT_00117b30 + iVar4);
    text_context_get_origin(DAT_000ddf00,&local_38,&local_3c);
    local_38 = local_38 / DAT_00115424;
    local_3c = local_3c / DAT_00115430;
    iVar3 = draw_begin();
    sVar5 = (short)iVar1;
    if ((iVar2 == DAT_000ddf08) && (local_40 == DAT_000ddf0c)) {
      if (((DAT_000ddf10 != local_20) && (-1 < DAT_000ddf10)) &&
         (DAT_000ddf10 < *(int *)(&DAT_00117b50 + iVar4))) {
        local_44 = DAT_000ddf10 - local_40;
        FUN_000707fa(local_94,*(char **)(*(int *)(&DAT_00117b68 + iVar4) + DAT_000ddf10 * 4),iVar1);
        if (((&DAT_00117c30)[iVar2] & 1) != 0) {
          iVar2 = toupper((int)local_94[0]);
          local_94[0] = (char)iVar2;
        }
        local_94[iVar1] = '\0';
        FUN_0007ba50(0,local_38,local_3c + local_44,local_94,sVar5);
      }
      iVar2 = local_20 - local_40;
      if (local_20 < *(int *)(&DAT_00117b50 + local_24 * 4)) {
        FUN_000707fa(local_94,*(char **)(*(int *)(&DAT_00117b68 + local_24 * 4) + local_20 * 4),
                     iVar1);
        if (((&DAT_00117c30)[local_24] & 1) != 0) {
          iVar4 = toupper((int)local_94[0]);
          local_94[0] = (char)iVar4;
        }
        local_94[iVar1] = '\0';
      }
      else {
        local_94[0] = '\0';
      }
      FUN_0007ba50(local_2c,local_38,local_3c + iVar2,local_94,sVar5);
      iVar3 = (int)(char)(&DAT_00117c2e)[local_24];
      if ((iVar3 == DAT_000ddf10) || (iVar3 == local_20)) {
        DAT_000ddf0c = -1;
      }
    }
    else {
      local_30 = 0;
      if (0 < local_28) {
        local_34 = local_24 * 4;
        iVar2 = local_40;
        do {
          if (iVar2 < *(int *)(&DAT_00117b50 + local_34)) {
            FUN_000707fa(local_94,*(char **)(*(int *)(&DAT_00117b68 + local_34) + iVar2 * 4),iVar1);
            if (((&DAT_00117c30)[local_24] & 1) != 0) {
              iVar4 = toupper((int)local_94[0]);
              local_94[0] = (char)iVar4;
            }
            local_94[iVar1] = '\0';
          }
          else {
            local_94[0] = '\0';
          }
          local_1c = local_38;
          if ((iVar2 == local_20) && (local_2c != 0)) {
            iVar4 = 1;
          }
          else {
            iVar4 = 0;
          }
          FUN_0007ba50(iVar4,local_38,local_3c + local_30,local_94,sVar5);
          iVar2 = iVar2 + 1;
          iVar3 = local_30 + 1;
          local_30 = iVar3;
        } while (iVar3 < local_28);
      }
    }
    draw_end(iVar3);
    DAT_000ddf08 = local_24;
    DAT_000ddf0c = local_40;
    DAT_000ddf10 = local_20;
  }
  return;
}

/* ---- FUN_0007bdc3 @ 0x0007bdc3  size=52 ---- */
undefined4 FUN_0007bdc3(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 unaff_EBP;
  
  iVar1 = FUN_0007b590(param_3);
  if (iVar1 != 0) {
    iVar1 = mouse_poll_button_press(1);
    if (iVar1 == 0) {
      unaff_EBP = 0x20;
    }
    else {
      unaff_EBP = 0xd;
    }
  }
  mouse_wait_release();
  return unaff_EBP;
}

/* ---- FUN_0007bdf7 @ 0x0007bdf7  size=78 ---- */
void FUN_0007bdf7(void)

{
  int iVar1;
  int unaff_ESI;
  int unaff_EDI;
  int unaff_retaddr;
  
  iVar1 = FUN_0007a260(unaff_ESI,2,(undefined4 *)&stack0x00000004,(undefined4 *)&stack0x00000000);
  if (iVar1 == 0) {
    FUN_0007bb00(1);
  }
  else if (unaff_retaddr < unaff_EDI) {
    iVar1 = FUN_0007b6b0();
    FUN_0007b930(iVar1);
  }
  else {
    iVar1 = FUN_0007b6b0();
    FUN_0007b930(-iVar1);
  }
  mouse_wait_release();
  return;
}

/* ---- FUN_0007be45 @ 0x0007be45  size=17 ---- */
void FUN_0007be45(undefined4 param_1,undefined4 param_2,int param_3)

{
  FUN_0007b780(param_3);
  return;
}
