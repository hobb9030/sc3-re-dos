/* ==================================================================
 * src_reconstructed/game/misc/batch_07be56_07c448.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0007be56@0007be56, FUN_0007bec6@0007bec6, FUN_0007bf8a@0007bf8a, FUN_0007bf99@0007bf99, FUN_0007bfa5@0007bfa5, FUN_0007bfb4@0007bfb4, FUN_0007bfc0@0007bfc0, FUN_0007bfcf@0007bfcf, FUN_0007bfe0@0007bfe0, FUN_0007bfef@0007bfef, FUN_0007bffe@0007bffe, FUN_0007c02c@0007c02c, FUN_0007c054@0007c054, FUN_0007c0a9@0007c0a9, FUN_0007c0b5@0007c0b5, FUN_0007c0cc@0007c0cc, FUN_0007c0df@0007c0df, FUN_0007c151@0007c151, FUN_0007c1a6@0007c1a6, FUN_0007c1bb@0007c1bb, FUN_0007c26f@0007c26f, FUN_0007c337@0007c337, FUN_0007c352@0007c352, FUN_0007c43c@0007c43c, FUN_0007c448@0007c448
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0007be56 @ 0x0007be56  size=112 ---- */
void FUN_0007be56(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int unaff_ESI;
  
  FUN_0007a0d0(unaff_ESI,3);
  bVar1 = false;
  do {
    iVar2 = FUN_0007b630(unaff_ESI);
    if (iVar2 < 1) {
      if (!bVar1) {
        FUN_0007bb00(1);
        bVar1 = true;
      }
    }
    else {
      FUN_0007b930(-1);
    }
    iVar2 = get_ticks();
    do {
      iVar3 = mouse_buttons();
      if (iVar3 == 0) break;
      iVar3 = get_ticks();
    } while (iVar3 < iVar2 + 100);
    iVar2 = mouse_buttons();
    if (iVar2 == 0) {
      FUN_0007a0d0(unaff_ESI,3);
      return;
    }
  } while( true );
}

/* ---- FUN_0007bec6 @ 0x0007bec6  size=119 ---- */
void FUN_0007bec6(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int unaff_ESI;
  
  FUN_0007a0d0(unaff_ESI,4);
  bVar1 = false;
  do {
    iVar2 = FUN_0007b630(unaff_ESI);
    iVar3 = FUN_0007b650(unaff_ESI);
    if (iVar2 + 1 < iVar3) {
      FUN_0007b930(1);
    }
    else if (!bVar1) {
      FUN_0007bb00(1);
      bVar1 = true;
    }
    iVar2 = get_ticks();
    do {
      iVar3 = mouse_buttons();
      if (iVar3 == 0) break;
      iVar3 = get_ticks();
    } while (iVar3 < iVar2 + 100);
    iVar2 = mouse_buttons();
    if (iVar2 == 0) {
      FUN_0007a0d0(unaff_ESI,4);
      return;
    }
  } while( true );
}

/* ---- FUN_0007bf8a @ 0x0007bf8a  size=15 ---- */
undefined4 FUN_0007bf8a(undefined4 param_1,undefined4 param_2)

{
  FUN_0007b510(-1);
  return param_2;
}

/* ---- FUN_0007bf99 @ 0x0007bf99  size=12 ---- */
int FUN_0007bf99(undefined4 param_1,int param_2)

{
  FUN_0007b510(param_2);
  return param_2;
}

/* ---- FUN_0007bfa5 @ 0x0007bfa5  size=15 ---- */
undefined4 FUN_0007bfa5(undefined4 param_1,undefined4 param_2)

{
  FUN_0007b930(-1);
  return param_2;
}

/* ---- FUN_0007bfb4 @ 0x0007bfb4  size=12 ---- */
int FUN_0007bfb4(undefined4 param_1,int param_2)

{
  FUN_0007b930(param_2);
  return param_2;
}

/* ---- FUN_0007bfc0 @ 0x0007bfc0  size=15 ---- */
undefined4 FUN_0007bfc0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_0007b6b0();
  FUN_0007b930(iVar1);
  return param_2;
}

/* ---- FUN_0007bfcf @ 0x0007bfcf  size=17 ---- */
undefined4 FUN_0007bfcf(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_0007b6b0();
  FUN_0007b930(-iVar1);
  return param_2;
}

/* ---- FUN_0007bfe0 @ 0x0007bfe0  size=15 ---- */
undefined4 FUN_0007bfe0(undefined4 param_1,undefined4 param_2)

{
  FUN_0007b930(-9999);
  return param_2;
}

/* ---- FUN_0007bfef @ 0x0007bfef  size=15 ---- */
undefined4 FUN_0007bfef(undefined4 param_1,undefined4 param_2)

{
  FUN_0007b930(9999);
  return param_2;
}

/* ---- FUN_0007bffe @ 0x0007bffe  size=46 ---- */
undefined4 FUN_0007bffe(int param_1,undefined4 param_2)

{
  if ((param_1 < 0xff) && (((&DAT_000ae380)[(byte)((char)param_1 + 1)] & 0xc0) != 0)) {
    FUN_0007b840(param_1);
    return param_2;
  }
  return 0;
}

/* ---- FUN_0007c02c @ 0x0007c02c  size=19 ---- */
void FUN_0007c02c(int *param_1,undefined1 param_2)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)*param_1;
  *param_1 = (int)(puVar1 + 1);
  *puVar1 = param_2;
  param_1[4] = param_1[4] + 1;
  return;
}

/* ---- FUN_0007c054 @ 0x0007c054  size=50 ---- */
undefined4 FUN_0007c054(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  code *pcVar1;
  byte in_CF;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)(CONCAT11(0x3e,(char)param_1),param_1,param_1,param_4,param_3);
  if ((in_CF & 1) == 0) {
    FUN_0007c1a6(param_1,0);
    return 0;
  }
  FUN_0007c0a9(4);
  return 0xffffffff;
}

/* ---- FUN_0007c0a9 @ 0x0007c0a9  size=12 ---- */
void FUN_0007c0a9(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_00086008();
  *puVar1 = param_1;
  return;
}

/* ---- FUN_0007c0b5 @ 0x0007c0b5  size=7 ---- */
void FUN_0007c0b5(void)

{
  FUN_0007c0a9(0xe);
  return;
}

/* ---- FUN_0007c0cc @ 0x0007c0cc  size=12 ---- */
void FUN_0007c0cc(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_0008600e();
  *puVar1 = param_1;
  return;
}

/* ---- FUN_0007c0df @ 0x0007c0df  size=12 ---- */
uint FUN_0007c0df(uint param_1,int param_2)

{
  uint uVar1;
  byte bVar2;
  
  if (param_2 == 0) {
    return 0;
  }
  if (param_2 == 0) {
    return param_1;
  }
  bVar2 = (byte)param_1;
  FUN_0007c0cc(param_1 & 0xff);
  if (param_1 < 0x100) {
    if (2 < DAT_000ddde3) {
      if (bVar2 == 0x50) {
        bVar2 = 0xe;
      }
      else if (bVar2 < 0x22) {
        if (0x1f < bVar2) {
          bVar2 = 5;
        }
      }
      else {
        bVar2 = 0x13;
      }
    }
    if (0x13 < bVar2) {
      bVar2 = 0x13;
    }
    uVar1 = *(int *)((int)&DAT_000ddf10 + bVar2 + 1) >> 0x18;
  }
  else {
    uVar1 = param_1 >> 8 & 0xff;
  }
  FUN_0007c0a9(uVar1);
  return 0xffffffff;
}

/* ---- FUN_0007c151 @ 0x0007c151  size=85 ---- */
undefined4 FUN_0007c151(uint param_1)

{
  int iVar1;
  int iVar2;
  
  if (DAT_000ddf2c <= param_1) {
    return 0;
  }
  if ((int)param_1 < 6) {
    iVar2 = param_1 * 4;
    if ((PTR_DAT_000ddf80[iVar2 + 1] & 0x40) == 0) {
      PTR_DAT_000ddf80[iVar2 + 1] = PTR_DAT_000ddf80[iVar2 + 1] | 0x40;
      iVar1 = isatty(param_1);
      if (iVar1 != 0) {
        PTR_DAT_000ddf80[iVar2 + 1] = PTR_DAT_000ddf80[iVar2 + 1] | 0x20;
      }
    }
  }
  return *(undefined4 *)(PTR_DAT_000ddf80 + param_1 * 4);
}

/* ---- FUN_0007c1a6 @ 0x0007c1a6  size=21 ---- */
void FUN_0007c1a6(int param_1,uint param_2)

{
  *(uint *)(PTR_DAT_000ddf80 + param_1 * 4) = param_2 | 0x4000;
  return;
}

/* ---- FUN_0007c1bb @ 0x0007c1bb  size=180 ---- */
uint FUN_0007c1bb(byte *param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  bool bVar6;
  
  uVar5 = 0;
  iVar2 = tolower((uint)*param_1);
  cVar1 = (char)iVar2;
  if (((cVar1 != 'r') && (cVar1 != 'w')) && (cVar1 != 'a')) {
    FUN_0007c0a9(9);
    return 0;
  }
  uVar3 = 3;
  if (param_1[1] == 0x2b) {
    uVar4 = 0x43;
    if (param_1[2] != 0x62) {
      uVar5 = uVar3;
      if (param_1[2] == 0x74) goto LAB_0007c24e;
      bVar6 = DAT_000dd865 == 0x200;
LAB_0007c215:
      if (!bVar6) goto LAB_0007c24e;
    }
    uVar5 = uVar4;
  }
  else {
    uVar4 = 0x40;
    if (param_1[1] == 0x62) {
      uVar5 = uVar4;
      if (param_1[2] != 0x2b) goto LAB_0007c24e;
      uVar4 = 0x43;
    }
    else {
      if (param_1[1] == 0x74) {
        bVar6 = param_1[2] == 0x2b;
        uVar4 = uVar3;
        goto LAB_0007c215;
      }
      if (DAT_000dd865 != 0x200) goto LAB_0007c24e;
    }
    uVar5 = uVar4;
  }
LAB_0007c24e:
  if (cVar1 == 'w') {
    uVar5 = uVar5 | 2;
  }
  else if (cVar1 == 'a') {
    uVar5 = uVar5 | 0x82;
  }
  else {
    uVar5 = uVar5 | 1;
  }
  return uVar5;
}

/* ---- FUN_0007c26f @ 0x0007c26f  size=200 ---- */
int * FUN_0007c26f(undefined4 param_1,byte *param_2,undefined4 param_3,int param_4)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  int *extraout_ECX;
  char extraout_DL;
  undefined4 uVar5;
  
  *(byte *)(param_4 + 0xc) = *(byte *)(param_4 + 0xc) & 0xfc;
  uVar3 = FUN_0007c1bb(param_2);
  *(uint *)(param_4 + 0xc) = *(uint *)(param_4 + 0xc) | uVar3;
  iVar4 = tolower((uint)*param_2);
  if ((char)iVar4 == 'r') {
    uVar3 = 0;
    if ((*(byte *)(param_4 + 0xc) & 2) != 0) {
      uVar3 = 2;
    }
    if ((*(byte *)(param_4 + 0xc) & 0x40) == 0) {
      uVar3 = uVar3 | 0x100;
    }
    else {
      uVar3 = uVar3 | 0x200;
    }
    uVar5 = 0;
  }
  else {
    bVar1 = ((*(byte *)(param_4 + 0xc) & 1) != 0) + 0x21;
    if ((char)iVar4 == 'a') {
      bVar1 = bVar1 | 0x10;
    }
    else {
      bVar1 = bVar1 | 0x40;
    }
    if ((*(byte *)(param_4 + 0xc) & 0x40) == 0) {
      uVar2 = CONCAT11(1,bVar1);
    }
    else {
      uVar2 = CONCAT11(2,bVar1);
    }
    uVar3 = (uint)uVar2;
    uVar5 = 0x180;
  }
  iVar4 = FUN_0006a7d2(param_1,uVar3,param_3,uVar5);
  extraout_ECX[4] = iVar4;
  if (extraout_ECX[4] == -1) {
    __freefp((int)extraout_ECX);
    return (int *)0x0;
  }
  extraout_ECX[1] = 0;
  extraout_ECX[2] = 0;
  extraout_ECX[5] = 0;
  if (extraout_DL == 'a') {
    FUN_0007cb9b(extraout_ECX,0,2);
  }
  __chktty((int)extraout_ECX);
  return extraout_ECX;
}

/* ---- FUN_0007c337 @ 0x0007c337  size=27 ---- */
void FUN_0007c337(undefined4 param_1,byte *param_2,undefined4 param_3)

{
  uint *puVar1;
  
  puVar1 = FUN_00086014();
  if (puVar1 != (uint *)0x0) {
    FUN_0007c26f(param_1,param_2,param_3,(int)puVar1);
  }
  return;
}

/* ---- FUN_0007c352 @ 0x0007c352  size=10 ---- */
void FUN_0007c352(undefined4 param_1,byte *param_2)

{
  FUN_0007c337(param_1,param_2,0);
  return;
}

/* ---- FUN_0007c43c @ 0x0007c43c  size=12 ---- */
int FUN_0007c43c(int param_1)

{
  int iVar1;
  
  iVar1 = param_1 + 0x30;
  if (0x39 < iVar1) {
    iVar1 = param_1 + 0x57;
  }
  return iVar1;
}

/* ---- FUN_0007c448 @ 0x0007c448  size=105 ---- */
void FUN_0007c448(undefined1 *param_1,uint param_2)

{
  uint uVar1;
  int iVar2;
  undefined1 *puVar3;
  
  uVar1 = FUN_00086178();
  *param_1 = 0x74;
  puVar3 = param_1 + 4;
  do {
    iVar2 = FUN_0007c43c(uVar1 & 0xf);
    *puVar3 = (char)iVar2;
    puVar3 = puVar3 + -1;
    uVar1 = uVar1 >> 4;
  } while (puVar3 != param_1);
  param_1[5] = 0x5f;
  iVar2 = FUN_0007c43c((int)param_2 >> 4 & 0xf);
  param_1[6] = (char)iVar2;
  iVar2 = FUN_0007c43c(param_2 & 0xf);
  param_1[8] = 0x2e;
  param_1[9] = 0x74;
  param_1[10] = 0x6d;
  param_1[0xb] = 0x70;
  param_1[0xc] = 0;
  param_1[7] = (char)iVar2;
  return;
}
