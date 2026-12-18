/* ==================================================================
 * src_reconstructed/game/misc/batch_06b480_06e8bc.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0006b480@0006b480, FUN_0006b4d0@0006b4d0, FUN_0006b5a0@0006b5a0, FUN_0006b5d0@0006b5d0, FUN_0006b780@0006b780, FUN_0006b7c0@0006b7c0, FUN_0006b930@0006b930, FUN_0006b980@0006b980, FUN_0006ba60@0006ba60, FUN_0006bac0@0006bac0, FUN_0006bb10@0006bb10, FUN_0006bb60@0006bb60, FUN_0006bbd0@0006bbd0, FUN_0006bc60@0006bc60, FUN_0006bcb0@0006bcb0, FUN_0006bd00@0006bd00, FUN_0006e3bd@0006e3bd, FUN_0006e406@0006e406, FUN_0006e430@0006e430, FUN_0006e460@0006e460, FUN_0006e6c0@0006e6c0, FUN_0006e6fc@0006e6fc, FUN_0006e71f@0006e71f, FUN_0006e847@0006e847, FUN_0006e8bc@0006e8bc
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0006b480 @ 0x0006b480  size=68 ---- */
void FUN_0006b480(void *param_1)

{
  memmove(param_1,(void *)((int)param_1 + 0x10),DAT_000dc6b4 * 0x10 - ((int)param_1 - DAT_000dc6b0))
  ;
  memset((void *)(DAT_000dc6b0 + DAT_000dc6b4 * 0x10),0,0x10);
  DAT_000dc6b4 = DAT_000dc6b4 + -1;
  return;
}

/* ---- FUN_0006b4d0 @ 0x0006b4d0  size=204 ---- */
void FUN_0006b4d0(int param_1,uint param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
LAB_0006b4de:
  iVar5 = 0;
  if (DAT_000dc6b4 < 1) {
    return;
  }
  iVar4 = 0;
  do {
    piVar1 = (int *)(DAT_000dc6b0 + iVar4);
    if (((((int)param_2 / param_1 <= *(int *)((int)piVar1 + 6)) &&
         ((*(byte *)((int)piVar1 + 10) & 0x10) == 0)) && ((*(byte *)((int)piVar1 + 10) & 0x20) != 0)
        ) && (*(int *)(&DAT_00115900 + (uint)*(byte *)((int)piVar1 + 0xb) * 4) != 0)) {
      if ((*(byte *)((int)piVar1 + 10) & 0x80) == 0) {
        iVar2 = *piVar1;
      }
      else {
        iVar2 = (short)piVar1[1] * 4 + DAT_000dc6b8;
      }
      iVar2 = (**(code **)(&DAT_00115900 + (uint)*(byte *)((int)piVar1 + 0xb) * 4))(iVar2);
      if (iVar2 != 0) break;
    }
    iVar5 = iVar5 + 1;
    iVar4 = iVar4 + 0x10;
    if (DAT_000dc6b4 <= iVar5) {
      return;
    }
  } while( true );
  FUN_0006b7c0();
  uVar3 = FUN_0006bc60();
  if (param_2 < uVar3) {
    return;
  }
  goto LAB_0006b4de;
}

/* ---- FUN_0006b5a0 @ 0x0006b5a0  size=42 ---- */
void FUN_0006b5a0(uint param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 1;
  while( true ) {
    uVar1 = FUN_0006bc60();
    if ((param_1 <= uVar1) || (param_2 < iVar2)) break;
    FUN_0006b4d0(iVar2,param_1);
    iVar2 = iVar2 * 2;
  }
  return;
}

/* ---- FUN_0006b5d0 @ 0x0006b5d0  size=425 ---- */
int FUN_0006b5d0(int param_1,uint param_2)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  
  if (param_1 < 1) {
    return 0;
  }
  iVar7 = 0;
  uVar6 = param_1 + 0xfU & 0xfffff0;
  bVar2 = false;
  do {
    if (param_2 == 0) {
      if (-1 < DAT_000dc6b4 + -1) {
        iVar3 = (DAT_000dc6b4 + -1) * 0x10;
        do {
          iVar1 = *(int *)(DAT_000dc6b0 + 0x10 + iVar3);
          if (uVar6 <= (uint)(iVar1 - (*(int *)(DAT_000dc6b0 + iVar3) +
                                      *(int *)(DAT_000dc6b0 + 6 + iVar3)))) {
            iVar7 = FUN_0006b3c0(iVar1 - uVar6,uVar6);
            break;
          }
          iVar3 = iVar3 + -0x10;
        } while (-1 < iVar3);
      }
    }
    else if (param_2 < 2) {
      if (0 < DAT_000dc6b4) {
        iVar3 = 0;
        do {
          uVar5 = *(int *)(DAT_000dc6b0 + iVar3) + *(int *)(DAT_000dc6b0 + 6 + iVar3);
          if ((0x100000 < uVar5) && (uVar6 <= *(int *)(DAT_000dc6b0 + 0x10 + iVar3) - uVar5)) {
            iVar7 = FUN_0006b3c0(uVar5,uVar6);
            break;
          }
          iVar3 = iVar3 + 0x10;
        } while (iVar3 < DAT_000dc6b4 * 0x10);
      }
      if ((iVar7 == 0) && (-1 < DAT_000dc6b4 + -1)) {
        iVar3 = (DAT_000dc6b4 + -1) * 0x10;
        do {
          iVar1 = *(int *)(DAT_000dc6b0 + 0x10 + iVar3);
          if (uVar6 <= (uint)(iVar1 - (*(int *)(DAT_000dc6b0 + iVar3) +
                                      *(int *)(DAT_000dc6b0 + 6 + iVar3)))) {
            iVar7 = FUN_0006b3c0(iVar1 - uVar6,uVar6);
            break;
          }
          iVar3 = iVar3 + -0x10;
        } while (-1 < iVar3);
      }
    }
    else if ((param_2 == 2) && (0 < DAT_000dc6b4)) {
      iVar3 = 0;
      do {
        uVar5 = *(uint *)(DAT_000dc6b0 + 0x10 + iVar3);
        uVar4 = *(int *)(DAT_000dc6b0 + iVar3) + *(int *)(DAT_000dc6b0 + 6 + iVar3);
        if (0xfffff < uVar5) break;
        if (uVar6 <= uVar5 - uVar4) {
          iVar7 = FUN_0006b3c0(uVar4,uVar6);
          break;
        }
        iVar3 = iVar3 + 0x10;
      } while (iVar3 < DAT_000dc6b4 * 0x10);
    }
    if (iVar7 != 0) {
      return iVar7;
    }
    if (bVar2) {
      return 0;
    }
    FUN_0006b5a0(uVar6,0x40);
    bVar2 = true;
  } while( true );
}

/* ---- FUN_0006b780 @ 0x0006b780  size=63 ---- */
int * FUN_0006b780(int param_1)

{
  int iVar1;
  
  if ((param_1 != 0) && (1 < DAT_000dc6b4)) {
    iVar1 = 0x10;
    do {
      if (param_1 == *(int *)(DAT_000dc6b0 + iVar1)) {
        return (int *)(DAT_000dc6b0 + iVar1);
      }
      iVar1 = iVar1 + 0x10;
    } while (iVar1 < DAT_000dc6b4 * 0x10);
  }
  return (int *)0x0;
}

/* ---- FUN_0006b7c0 @ 0x0006b7c0  size=363 ---- */
void FUN_0006b7c0(void)

{
  void *src;
  undefined *src_00;
  undefined4 *puVar1;
  int *piVar2;
  void *dst;
  int iVar3;
  uint uVar4;
  undefined *dst_00;
  int iVar5;
  
  if (DAT_000dc698 == 0) {
    iVar5 = DAT_000dc6b4 + -1;
    if (-1 < iVar5) {
      iVar3 = iVar5 * 0x10 + 0x10;
      do {
        puVar1 = (undefined4 *)(iVar5 * 0x10 + DAT_000dc6b0);
        src = (void *)*puVar1;
        uVar4 = *(int *)((int)puVar1 + 6) + (int)src;
        if ((uVar4 < 0x100000) && (uVar4 < *(uint *)(DAT_000dc6b0 + iVar3))) {
          if ((*(byte *)((int)puVar1 + 10) & 0x80) != 0) {
            if ((*(byte *)((int)puVar1 + 10) & 0x10) == 0) {
              if (src == *(void **)(DAT_000dc6b8 + *(short *)(puVar1 + 1) * 4)) {
                dst = (void *)((int)src + (*(uint *)(DAT_000dc6b0 + iVar3) - uVar4));
                memmove(dst,src,*(size_t *)((int)puVar1 + 6));
                *puVar1 = dst;
                *(void **)(DAT_000dc6b8 + *(short *)(puVar1 + 1) * 4) = dst;
              }
            }
          }
        }
        iVar5 = iVar5 + -1;
        iVar3 = iVar3 + -0x10;
      } while (-1 < iVar5);
    }
    iVar5 = 0;
    if (0 < DAT_000dc6b4) {
      iVar3 = 0x10;
      do {
        piVar2 = (int *)(iVar5 * 0x10 + DAT_000dc6b0);
        puVar1 = (undefined4 *)(DAT_000dc6b0 + iVar3);
        dst_00 = (undefined *)(*piVar2 + *(int *)((int)piVar2 + 6));
        src_00 = (undefined *)*puVar1;
        if ((((&DAT_00100000 < dst_00) && (dst_00 < src_00)) &&
            ((*(byte *)((int)puVar1 + 10) & 0x80) != 0)) &&
           (((*(byte *)((int)puVar1 + 10) & 0x10) == 0 &&
            (src_00 == *(undefined **)(DAT_000dc6b8 + *(short *)(puVar1 + 1) * 4))))) {
          memmove(dst_00,src_00,*(size_t *)((int)puVar1 + 6));
          *puVar1 = dst_00;
          *(undefined **)(DAT_000dc6b8 + *(short *)(puVar1 + 1) * 4) = dst_00;
        }
        iVar5 = iVar5 + 1;
        iVar3 = iVar3 + 0x10;
      } while (iVar5 < DAT_000dc6b4);
    }
  }
  return;
}

/* ---- FUN_0006b930 @ 0x0006b930  size=71 ---- */
int FUN_0006b930(void)

{
  int iVar1;
  int iVar2;
  
  if ((DAT_000dc6b8 != 0) && (iVar2 = 0, DAT_000dc694 != 0)) {
    iVar1 = 0;
    do {
      if (*(int *)(DAT_000dc6b8 + iVar1) == 0) {
        return iVar2;
      }
      iVar1 = iVar1 + 4;
      iVar2 = iVar2 + 1;
    } while (iVar1 < DAT_000dc694 * 4);
  }
  return -1;
}

/* ---- FUN_0006b980 @ 0x0006b980  size=78 ---- */
undefined4 * FUN_0006b980(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  
  iVar1 = FUN_0006b930();
  puVar3 = (undefined4 *)0x0;
  if (-1 < iVar1) {
    FUN_0006b7c0();
    puVar2 = (undefined4 *)FUN_0006b5d0(param_1,1);
    if (puVar2 != (undefined4 *)0x0) {
      *(undefined1 *)((int)puVar2 + 10) = 0x80;
      *(short *)(puVar2 + 1) = (short)iVar1;
      puVar3 = (undefined4 *)(DAT_000dc6b8 + iVar1 * 4);
      *puVar3 = *puVar2;
    }
  }
  return puVar3;
}

/* ---- FUN_0006ba60 @ 0x0006ba60  size=85 ---- */
undefined4 FUN_0006ba60(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uVar3;
  
  uVar3 = 0xffffffff;
  if (param_1 != (int *)0x0) {
    piVar1 = FUN_0006b780(*param_1);
    if (((piVar1 != (int *)0x0) && ((*(byte *)((int)piVar1 + 10) & 0x80) != 0)) &&
       (piVar2 = (int *)((short)piVar1[1] * 4 + DAT_000dc6b8), *param_1 == *piVar2)) {
      *piVar2 = 0;
      FUN_0006b480(piVar1);
      uVar3 = 0;
    }
  }
  return uVar3;
}

/* ---- FUN_0006bac0 @ 0x0006bac0  size=75 ---- */
undefined4 FUN_0006bac0(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  
  uVar2 = 0xffffffff;
  if (param_1 != (int *)0x0) {
    piVar1 = FUN_0006b780(*param_1);
    if (((piVar1 != (int *)0x0) && ((*(byte *)((int)piVar1 + 10) & 0x80) != 0)) &&
       (*param_1 == *(int *)(DAT_000dc6b8 + (short)piVar1[1] * 4))) {
      uVar2 = 0;
      *(byte *)((int)piVar1 + 10) = *(byte *)((int)piVar1 + 10) | 0x10;
    }
  }
  return uVar2;
}

/* ---- FUN_0006bb10 @ 0x0006bb10  size=75 ---- */
undefined4 FUN_0006bb10(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  
  uVar2 = 0xffffffff;
  if (param_1 != (int *)0x0) {
    piVar1 = FUN_0006b780(*param_1);
    if (((piVar1 != (int *)0x0) && ((*(byte *)((int)piVar1 + 10) & 0x80) != 0)) &&
       (*param_1 == *(int *)(DAT_000dc6b8 + (short)piVar1[1] * 4))) {
      uVar2 = 0;
      *(byte *)((int)piVar1 + 10) = *(byte *)((int)piVar1 + 10) & 0xef;
    }
  }
  return uVar2;
}

/* ---- FUN_0006bb60 @ 0x0006bb60  size=30 ---- */
undefined4 FUN_0006bb60(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  FUN_0006b7c0();
  puVar1 = (undefined4 *)FUN_0006b5d0(param_1,2);
  uVar2 = 0;
  if (puVar1 != (undefined4 *)0x0) {
    uVar2 = *puVar1;
  }
  return uVar2;
}

/* ---- FUN_0006bbd0 @ 0x0006bbd0  size=83 ---- */
void * FUN_0006bbd0(void *param_1,size_t param_2)

{
  undefined1 uVar1;
  undefined3 extraout_var;
  void *dst;
  
  uVar1 = FUN_0006b350((int)param_1);
  free(param_1);
  DAT_000dc698 = 1;
  dst = malloc(param_2);
  DAT_000dc698 = 0;
  if (dst != (void *)0x0) {
    if (dst != param_1) {
      memmove(dst,param_1,param_2);
    }
    FUN_0006b370((int)dst,CONCAT31(extraout_var,uVar1));
  }
  return dst;
}

/* ---- FUN_0006bc60 @ 0x0006bc60  size=65 ---- */
uint FUN_0006bc60(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = 0;
  iVar4 = (DAT_000dc6b4 + -1) * 0x10;
  iVar1 = 0;
  if (0 < iVar4) {
    do {
      uVar2 = *(int *)(DAT_000dc6b0 + 0x10 + iVar1) -
              (*(int *)(DAT_000dc6b0 + iVar1) + *(int *)(DAT_000dc6b0 + 6 + iVar1));
      if (uVar3 < uVar2) {
        uVar3 = uVar2;
      }
      iVar1 = iVar1 + 0x10;
    } while (iVar1 < iVar4);
  }
  return uVar3;
}

/* ---- FUN_0006bcb0 @ 0x0006bcb0  size=69 ---- */
int FUN_0006bcb0(uint param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar4 = (DAT_000dc6b4 + -1) * 0x10;
  iVar1 = 0;
  if (0 < iVar4) {
    do {
      uVar2 = *(int *)(DAT_000dc6b0 + 0x10 + iVar1) -
              (*(int *)(DAT_000dc6b0 + iVar1) + *(int *)(DAT_000dc6b0 + 6 + iVar1));
      if (param_1 <= uVar2) {
        iVar3 = iVar3 + uVar2;
      }
      iVar1 = iVar1 + 0x10;
    } while (iVar1 < iVar4);
  }
  return iVar3;
}

/* ---- FUN_0006bd00 @ 0x0006bd00  size=19 ---- */
void FUN_0006bd00(byte *param_1,byte param_2,int param_3)

{
  while (param_3 = param_3 + -1, param_3 != -1) {
    *param_1 = *param_1 ^ param_2;
    param_1 = param_1 + 1;
  }
  return;
}

/* ---- FUN_0006e3bd @ 0x0006e3bd  size=73 ---- */
char * FUN_0006e3bd(uint param_1,char *param_2,uint param_3)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  char *pcVar4;
  char local_33 [35];
  
  pcVar3 = local_33;
  do {
    uVar2 = param_1 / param_3;
    *pcVar3 = "0123456789abcdefghijklmnopqrstuvwxyz"[param_1 % param_3];
    pcVar3 = pcVar3 + 1;
    param_1 = uVar2;
    pcVar4 = param_2;
  } while (uVar2 != 0);
  do {
    pcVar3 = pcVar3 + -1;
    cVar1 = *pcVar3;
    *pcVar4 = cVar1;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  return param_2;
}

/* ---- FUN_0006e406 @ 0x0006e406  size=27 ---- */
char * FUN_0006e406(uint param_1,char *param_2,uint param_3)

{
  char *pcVar1;
  
  pcVar1 = param_2;
  if ((param_3 == 10) && ((int)param_1 < 0)) {
    param_1 = -param_1;
    *param_2 = '-';
    pcVar1 = param_2 + 1;
  }
  FUN_0006e3bd(param_1,pcVar1,param_3);
  return param_2;
}

/* ---- FUN_0006e430 @ 0x0006e430  size=41 ---- */
void FUN_0006e430(undefined2 *param_1)

{
  *param_1 = 0;
  sprite_free(param_1 + 1);
  if (*(void **)(param_1 + 0x10) != (void *)0x0) {
    free(*(void **)(param_1 + 0x10));
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  return;
}

/* ---- FUN_0006e460 @ 0x0006e460  size=101 ---- */
bool FUN_0006e460(int param_1)

{
  int iVar1;
  ushort uVar2;
  
  uVar2 = 0xffff;
  iVar1 = 0;
  do {
    if (param_1 == *(int *)((int)&DAT_00115f46 + iVar1)) {
      uVar2 = *(ushort *)((int)&DAT_00115f30 + iVar1);
      break;
    }
    iVar1 = iVar1 + 0x28;
  } while (iVar1 < 0x1400);
  iVar1 = 0;
  do {
    if (uVar2 <= *(ushort *)((int)&DAT_00115f30 + iVar1)) {
      FUN_0006e430((undefined2 *)((int)&DAT_00115f30 + iVar1));
    }
    iVar1 = iVar1 + 0x28;
  } while (iVar1 != 0x1400);
  return uVar2 != 0xffff;
}

/* ---- FUN_0006e6c0 @ 0x0006e6c0  size=29 ---- */
void FUN_0006e6c0(undefined4 param_1,undefined4 param_2,undefined1 *param_3)

{
  code *pcVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined4 unaff_ECX;
  
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)(CONCAT11(0x1a,(char)param_1),param_3);
  pcVar1 = (code *)swi(0x21);
  uVar3 = (*pcVar1)(CONCAT11(0x4e,uVar2),unaff_ECX,param_3,param_1);
  uVar3 = __doserror(uVar3);
  FUN_0006e6fc(uVar3,param_3,param_3);
  return;
}

/* ---- FUN_0006e6fc @ 0x0006e6fc  size=35 ---- */
undefined4 FUN_0006e6fc(undefined4 param_1,undefined1 *param_2,undefined1 *param_3)

{
  code *pcVar1;
  int iVar2;
  undefined4 unaff_retaddr;
  
  if (DAT_000dddda == '\t') {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    for (iVar2 = 0x2b; param_1 = unaff_retaddr, iVar2 != 0; iVar2 = iVar2 + -1) {
      *param_2 = *param_3;
      param_3 = param_3 + 1;
      param_2 = param_2 + 1;
    }
  }
  return param_1;
}

/* ---- FUN_0006e71f @ 0x0006e71f  size=35 ---- */
undefined4 FUN_0006e71f(undefined4 param_1,undefined1 *param_2,undefined1 *param_3)

{
  code *pcVar1;
  int iVar2;
  undefined4 unaff_retaddr;
  
  if (DAT_000dddda == '\t') {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    for (iVar2 = 0x2b; param_1 = unaff_retaddr, iVar2 != 0; iVar2 = iVar2 + -1) {
      *param_3 = *param_2;
      param_2 = param_2 + 1;
      param_3 = param_3 + 1;
    }
  }
  return param_1;
}

/* ---- FUN_0006e847 @ 0x0006e847  size=5 ---- */
undefined1  [10] FUN_0006e847(void)

{
  unkbyte10 in_ST0;
  unkbyte10 in_ST1;
  undefined1 auVar1 [10];
  
  auVar1 = (undefined1  [10])fpatan(in_ST0,in_ST1);
  return auVar1;
}

/* ---- FUN_0006e8bc @ 0x0006e8bc  size=57 ---- */
int FUN_0006e8bc(byte *param_1,byte *param_2)

{
  byte bVar1;
  byte bVar2;
  
  while( true ) {
    bVar1 = *param_1;
    bVar2 = *param_2;
    if ((0x40 < bVar1) && (bVar1 < 0x5b)) {
      bVar1 = bVar1 + 0x20;
    }
    if ((0x40 < bVar2) && (bVar2 < 0x5b)) {
      bVar2 = bVar2 + 0x20;
    }
    if ((bVar1 != bVar2) || (bVar2 == 0)) break;
    param_1 = param_1 + 1;
    param_2 = param_2 + 1;
  }
  return (uint)bVar1 - (uint)bVar2;
}
