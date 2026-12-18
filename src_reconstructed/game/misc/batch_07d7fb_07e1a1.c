/* ==================================================================
 * src_reconstructed/game/misc/batch_07d7fb_07e1a1.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0007d7fb@0007d7fb, FUN_0007d875@0007d875, FUN_0007d8b0@0007d8b0, FUN_0007d8d1@0007d8d1, FUN_0007d8d6@0007d8d6, FUN_0007d8da@0007d8da, FUN_0007d915@0007d915, FUN_0007d998@0007d998, FUN_0007d9a5@0007d9a5, FUN_0007d9b2@0007d9b2, FUN_0007dad8@0007dad8, FUN_0007db08@0007db08, FUN_0007db3b@0007db3b, FUN_0007dc8e@0007dc8e, FUN_0007dcc9@0007dcc9, FUN_0007dcf5@0007dcf5, FUN_0007dd1c@0007dd1c, FUN_0007df87@0007df87, FUN_0007dfcc@0007dfcc, FUN_0007dfd0@0007dfd0, FUN_0007e037@0007e037, FUN_0007e111@0007e111, FUN_0007e14e@0007e14e, FUN_0007e15a@0007e15a, FUN_0007e1a1@0007e1a1
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0007d7fb @ 0x0007d7fb  size=122 ---- */
void FUN_0007d7fb(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  code *pcVar1;
  undefined4 uVar2;
  
  if (DAT_000de014 != '\x01') {
    return;
  }
  if (DAT_000ddddc == '\0') {
    if (DAT_000dddda == '\t') {
      (**(code **)(DAT_000dc2b8 + 0x30))(0xe02,param_2,0,DAT_000dc2b8,param_2,param_3,param_4);
    }
    else if (DAT_000dddda == '\0') {
      pcVar1 = (code *)swi(0x21);
      (*pcVar1)(CONCAT11(0xf3,(char)DAT_000de012));
    }
    else if (DAT_000dddda == '\x01') {
      FUN_0008c26c(0,CONCAT22((short)((uint)param_2 >> 0x10),DAT_000dc2bc));
    }
    else {
      uVar2 = FUN_0008c26c(CONCAT31((int3)((uint)param_1 >> 8),DAT_000dddda),0);
      if ((char)uVar2 != '\x01') {
        FUN_0007d875(uVar2,0,param_3);
      }
    }
  }
  else {
    FUN_0007d8b0();
  }
  DAT_000de014 = 0;
  return;
}

/* ---- FUN_0007d875 @ 0x0007d875  size=59 ---- */
void FUN_0007d875(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)(0x2504,DAT_000de00c,param_3,7);
  if ('\x02' < DAT_000dddda) {
    FUN_0007d8b0();
  }
  return;
}

/* ---- FUN_0007d8b0 @ 0x0007d8b0  size=33 ---- */
void FUN_0007d8b0(void)

{
  code *pcVar1;
  undefined2 uVar2;
  
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)(0x2535,&DAT_000ddfcc);
  _DAT_000ddfcc = (uint)DAT_000de012;
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)(uVar2,&DAT_000ddfcc,1);
  return;
}

/* ---- FUN_0007d8d1 @ 0x0007d8d1  size=5 ---- */
void FUN_0007d8d1(undefined2 *param_1)

{
  undefined2 in_FPUControlWord;
  undefined2 in_FPUStatusWord;
  undefined2 in_FPUTagWord;
  undefined2 in_FPULastInstructionOpcode;
  undefined4 in_FPUDataPointer;
  undefined4 in_FPUInstructionPointer;
  unkbyte10 in_ST0;
  unkbyte10 in_ST1;
  unkbyte10 in_ST2;
  unkbyte10 in_ST3;
  unkbyte10 in_ST4;
  unkbyte10 in_ST5;
  unkbyte10 in_ST6;
  unkbyte10 in_ST7;
  
  *param_1 = in_FPUControlWord;
  param_1[2] = in_FPUStatusWord;
  param_1[4] = in_FPUTagWord;
  *(undefined4 *)(param_1 + 10) = in_FPUDataPointer;
  *(undefined4 *)(param_1 + 6) = in_FPUInstructionPointer;
  param_1[9] = in_FPULastInstructionOpcode;
  *(unkbyte10 *)(param_1 + 0xe) = in_ST0;
  *(unkbyte10 *)(param_1 + 0x13) = in_ST1;
  *(unkbyte10 *)(param_1 + 0x18) = in_ST2;
  *(unkbyte10 *)(param_1 + 0x1d) = in_ST3;
  *(unkbyte10 *)(param_1 + 0x22) = in_ST4;
  *(unkbyte10 *)(param_1 + 0x27) = in_ST5;
  *(unkbyte10 *)(param_1 + 0x2c) = in_ST6;
  *(unkbyte10 *)(param_1 + 0x31) = in_ST7;
  return;
}

/* ---- FUN_0007d8d6 @ 0x0007d8d6  size=4 ---- */
undefined1  [10] FUN_0007d8d6(int param_1)

{
  return *(undefined1 (*) [10])(param_1 + 0x1c);
}

/* ---- FUN_0007d8da @ 0x0007d8da  size=49 ---- */
void FUN_0007d8da(void)

{
  if (DAT_000dc73d != '\0') {
    PTR_FUN_000df8a4 = FUN_0007d8d1;
    PTR_FUN_000df8a8 = FUN_0007d8d6;
  }
  FUN_0008c2c6();
  return;
}

/* ---- FUN_0007d915 @ 0x0007d915  size=64 ---- */
void FUN_0007d915(void)

{
  char cVar1;
  
  if (DAT_000dc73c == '\0') {
    DAT_000dc73d = DAT_000dc73c;
    cVar1 = FUN_0007d8da();
    if (DAT_000dddd8 == '\0') {
      DAT_000dc73c = cVar1;
      DAT_000dc73d = cVar1;
    }
  }
  return;
}

/* ---- FUN_0007d998 @ 0x0007d998  size=13 ---- */
void FUN_0007d998(void)

{
  DAT_000de1ae = DAT_000de1ae + 1;
  return;
}

/* ---- FUN_0007d9a5 @ 0x0007d9a5  size=13 ---- */
void FUN_0007d9a5(void)

{
  DAT_000de1ae = DAT_000de1ae + -1;
  return;
}

/* ---- FUN_0007d9b2 @ 0x0007d9b2  size=294 ---- */
undefined4 FUN_0007d9b2(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  undefined2 in_SS;
  undefined1 auStack_30 [16];
  
  iVar1 = DAT_000de1a6;
  if (DAT_000de1aa != 0) {
    out(0x20,0x20);
    return param_1;
  }
  DAT_000debc4 = auStack_30;
  DAT_000de1aa = 1;
  uVar3 = 0;
  DAT_000debc0 = in_SS;
  do {
    if (*(int *)((int)&DAT_000de058 + uVar3) == 2) {
      uVar2 = *(int *)((int)&DAT_000de098 + uVar3) + iVar1;
      if (*(uint *)((int)&DAT_000de0d8 + uVar3) <= uVar2) {
        uVar2 = uVar2 - *(int *)((int)&DAT_000de0d8 + uVar3);
        *(int *)((int)&DAT_000de118 + uVar3) = *(int *)((int)&DAT_000de118 + uVar3) + 1;
      }
      *(uint *)((int)&DAT_000de098 + uVar3) = uVar2;
    }
    uVar3 = uVar3 + 4;
  } while (uVar3 < 0x40);
  out(0x20,0x20);
  if (DAT_000de1ae < 1) {
    uVar3 = 0;
    do {
      while (*(int *)((int)&DAT_000de118 + uVar3) != 0) {
        *(int *)((int)&DAT_000de118 + uVar3) = *(int *)((int)&DAT_000de118 + uVar3) + -1;
        DAT_000debbc = *(undefined4 *)((int)&DAT_000de158 + uVar3);
        DAT_000debb8 = 0x7da66;
        (**(code **)((int)&DAT_000de018 + uVar3))();
      }
      uVar3 = uVar3 + 4;
    } while (uVar3 < 0x3c);
  }
  if (DAT_000de154 != 0) {
    DAT_000de154 = DAT_000de154 + -1;
    DAT_000de1aa = DAT_000de1aa + -1;
    LOCK();
    UNLOCK();
    LOCK();
    UNLOCK();
    return param_1;
  }
  DAT_000de1aa = DAT_000de1aa + -1;
  return param_1;
}

/* ---- FUN_0007dad8 @ 0x0007dad8  size=48 ---- */
undefined1 __cdecl FUN_0007dad8(undefined4 param_1)

{
  undefined1 uVar1;
  
  out(0x43,0x36);
  _DAT_000de1a2 = param_1;
  out(0x40,(char)param_1);
  uVar1 = (undefined1)((uint)param_1 >> 8);
  out(0x40,uVar1);
  return uVar1;
}

/* ---- FUN_0007db08 @ 0x0007db08  size=51 ---- */
void __cdecl FUN_0007db08(uint param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_1 < 0xd68d) {
    uVar1 = (undefined4)(((ulonglong)param_1 * 10000) / 0x20bc);
  }
  FUN_0007dad8(uVar1);
  return;
}

/* ---- FUN_0007db3b @ 0x0007db3b  size=101 ---- */
void FUN_0007db3b(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined4 *puVar4;
  
  thunk_FUN_0007d998();
  uVar1 = 0xffffffff;
  uVar3 = 0;
  do {
    if ((*(int *)((int)&DAT_000de058 + uVar3) != 0) &&
       (*(uint *)((int)&DAT_000de0d8 + uVar3) < uVar1)) {
      uVar1 = *(uint *)((int)&DAT_000de0d8 + uVar3);
    }
    uVar3 = uVar3 + 4;
  } while (uVar3 < 0x40);
  if (uVar1 != DAT_000de1a6) {
    DAT_000de1a6 = uVar1;
    FUN_0007db08(uVar1);
    puVar4 = &DAT_000de098;
    for (iVar2 = 0x10; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = 0;
      puVar4 = puVar4 + 1;
    }
  }
  thunk_FUN_0007d9a5();
  return;
}

/* ---- FUN_0007dc8e @ 0x0007dc8e  size=59 ---- */
void FUN_0007dc8e(void)

{
  code *pcVar1;
  undefined4 extraout_ECX;
  byte in_CF;
  byte in_PF;
  byte in_AF;
  byte in_ZF;
  byte in_SF;
  byte in_TF;
  byte in_IF;
  byte in_OF;
  byte in_NT;
  byte in_AC;
  byte in_VIF;
  byte in_VIP;
  byte in_ID;
  uint uVar2;
  
  uVar2 = (uint)(in_NT & 1) * 0x4000 | (uint)(in_OF & 1) * 0x800 | (uint)(in_IF & 1) * 0x200 |
          (uint)(in_TF & 1) * 0x100 | (uint)(in_SF & 1) * 0x80 | (uint)(in_ZF & 1) * 0x40 |
          (uint)(in_AF & 1) * 0x10 | (uint)(in_PF & 1) * 4 | (uint)(in_CF & 1) |
          (uint)(in_ID & 1) * 0x200000 | (uint)(in_VIP & 1) * 0x100000 |
          (uint)(in_VIF & 1) * 0x80000 | (uint)(in_AC & 1) * 0x40000;
  FUN_0007dad8(0);
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)(0x2508,DAT_000de198,DAT_000de19c,extraout_ECX,uVar2);
  return;
}

/* ---- FUN_0007dcc9 @ 0x0007dcc9  size=44 ---- */
// DECOMPILE FAILED: 
Low-level Error: Cannot specify logical size for multiple piece join

/* ---- FUN_0007dcf5 @ 0x0007dcf5  size=39 ---- */
void __cdecl FUN_0007dcf5(undefined4 param_1,uint param_2)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x31);
  (*pcVar1)(0x201,param_2 & 0xffff,param_1,param_2 >> 0x10);
  return;
}

/* ---- FUN_0007dd1c @ 0x0007dd1c  size=74 ---- */
void FUN_0007dd1c(void)

{
  undefined2 in_CS;
  byte in_CF;
  byte in_PF;
  byte in_AF;
  byte in_ZF;
  byte in_SF;
  byte in_TF;
  byte in_IF;
  byte in_OF;
  byte in_NT;
  
  _DAT_99999997 =
       (ushort)(in_NT & 1) * 0x4000 | (ushort)(in_OF & 1) * 0x800 | (ushort)(in_IF & 1) * 0x200 |
       (ushort)(in_TF & 1) * 0x100 | (ushort)(in_SF & 1) * 0x80 | (ushort)(in_ZF & 1) * 0x40 |
       (ushort)(in_AF & 1) * 0x10 | (ushort)(in_PF & 1) * 4 | (ushort)(in_CF & 1);
  _DAT_99999995 = in_CS;
  _DAT_99999993 = 0x9999;
  _DAT_99999991 = 0x9999;
  _DAT_9999998f = 0x9999;
  return;
}

/* ---- FUN_0007df87 @ 0x0007df87  size=69 ---- */
void __cdecl FUN_0007df87(uint param_1)

{
  code *pcVar1;
  
  if ((param_1 != 0xffffffff) && (param_1 == DAT_000de1b4)) {
    if (7 < param_1) {
      param_1 = param_1 + 0x60;
    }
    pcVar1 = (code *)swi(0x31);
    (*pcVar1)(0x205,DAT_000de1bc,param_1 + 8,DAT_000de1b8);
    DAT_000de1b4 = 0xffffffff;
  }
  return;
}

/* ---- FUN_0007dfcc @ 0x0007dfcc  size=4 ---- */
uint FUN_0007dfcc(void)

{
  byte in_CF;
  byte in_PF;
  byte in_AF;
  byte in_ZF;
  byte in_SF;
  byte in_TF;
  byte in_IF;
  byte in_OF;
  byte in_NT;
  byte in_AC;
  byte in_VIF;
  byte in_VIP;
  byte in_ID;
  
  return (uint)(in_NT & 1) * 0x4000 | (uint)(in_OF & 1) * 0x800 | (uint)(in_IF & 1) * 0x200 |
         (uint)(in_TF & 1) * 0x100 | (uint)(in_SF & 1) * 0x80 | (uint)(in_ZF & 1) * 0x40 |
         (uint)(in_AF & 1) * 0x10 | (uint)(in_PF & 1) * 4 | (uint)(in_CF & 1) |
         (uint)(in_ID & 1) * 0x200000 | (uint)(in_VIP & 1) * 0x100000 | (uint)(in_VIF & 1) * 0x80000
         | (uint)(in_AC & 1) * 0x40000;
}

/* ---- FUN_0007dfd0 @ 0x0007dfd0  size=21 ---- */
void __cdecl FUN_0007dfd0(uint param_1)

{
  return;
}

/* ---- FUN_0007e037 @ 0x0007e037  size=218 ---- */
int FUN_0007e037(void)

{
  code *pcVar1;
  int iVar2;
  short *psVar3;
  byte in_AF;
  byte in_TF;
  byte in_IF;
  byte in_NT;
  int in_stack_00000004;
  short in_stack_00000008;
  int in_stack_0000000c;
  short *in_stack_00000010;
  short local_3e [2];
  short local_3a;
  short local_2e;
  short local_2a;
  short local_26;
  short local_22;
  ushort local_1e;
  undefined2 local_1c;
  undefined2 local_1a;
  
  thunk_FUN_0007d998();
  psVar3 = local_3e;
  for (iVar2 = 2; iVar2 != 0; iVar2 = iVar2 + -1) {
    *(undefined1 *)psVar3 = 0;
    psVar3 = (short *)((int)psVar3 + 1);
  }
  for (iVar2 = 0xc; iVar2 != 0; iVar2 = iVar2 + -1) {
    psVar3[0] = 0;
    psVar3[1] = 0;
    psVar3 = psVar3 + 2;
  }
  local_1a = 0;
  local_1c = 0;
  local_1e = (ushort)(in_NT & 1) * 0x4000 | (ushort)(in_IF & 1) * 0x200 |
             (ushort)(in_TF & 1) * 0x100 | (ushort)(in_AF & 1) * 0x10 | 5;
  local_22 = in_stack_00000008;
  if (in_stack_0000000c != 0) {
    local_26 = *(short *)(in_stack_0000000c + 4);
    local_2a = *(short *)(in_stack_0000000c + 6);
    local_3a = *(short *)(in_stack_0000000c + 8);
    local_3e[0] = *(short *)(in_stack_0000000c + 10);
  }
  local_2e = *(short *)(*(int *)(in_stack_00000004 + 8) + 0x32);
  pcVar1 = (code *)swi(0x31);
  (*pcVar1)(0x300);
  if (in_stack_00000010 != (short *)0x0) {
    *in_stack_00000010 = local_22;
    in_stack_00000010[2] = local_26;
    in_stack_00000010[3] = local_2a;
    in_stack_00000010[4] = local_3a;
    in_stack_00000010[5] = local_3e[0];
    in_stack_00000010[1] = local_2e;
  }
  thunk_FUN_0007d9a5();
  return (int)local_22;
}

/* ---- FUN_0007e111 @ 0x0007e111  size=61 ---- */
void FUN_0007e111(void)

{
  byte bVar1;
  short sVar2;
  int in_stack_00000004;
  
  sVar2 = (short)_DAT_00000063 + 6;
  for (; in_stack_00000004 != 0; in_stack_00000004 = in_stack_00000004 + -1) {
    do {
      bVar1 = in(sVar2);
    } while ((bVar1 & 8) == 0);
    do {
      bVar1 = in(sVar2);
    } while ((bVar1 & 8) != 0);
  }
  return;
}

/* ---- FUN_0007e14e @ 0x0007e14e  size=12 ---- */
undefined4 FUN_0007e14e(void)

{
  return DAT_000de1aa;
}

/* ---- FUN_0007e15a @ 0x0007e15a  size=71 ---- */
uint __cdecl FUN_0007e15a(undefined4 param_1)

{
  uint uVar1;
  
  thunk_FUN_0007d998();
  uVar1 = 0;
  do {
    if (*(int *)((int)&DAT_000de058 + uVar1) == 0) {
      *(undefined4 *)((int)&DAT_000de058 + uVar1) = 1;
      *(undefined4 *)((int)&DAT_000de018 + uVar1) = param_1;
      goto LAB_0007e195;
    }
    uVar1 = uVar1 + 4;
  } while (uVar1 < 0x3c);
  uVar1 = 0xffffffff;
LAB_0007e195:
  thunk_FUN_0007d9a5();
  return uVar1;
}

/* ---- FUN_0007e1a1 @ 0x0007e1a1  size=40 ---- */
undefined4 FUN_0007e1a1(void)

{
  undefined4 uVar1;
  int in_stack_00000004;
  undefined4 in_stack_00000008;
  
  uVar1 = thunk_FUN_0007d998();
  if (in_stack_00000004 != -1) {
    LOCK();
    uVar1 = *(undefined4 *)((int)&DAT_000de158 + in_stack_00000004);
    *(undefined4 *)((int)&DAT_000de158 + in_stack_00000004) = in_stack_00000008;
    UNLOCK();
  }
  thunk_FUN_0007d9a5();
  return uVar1;
}
