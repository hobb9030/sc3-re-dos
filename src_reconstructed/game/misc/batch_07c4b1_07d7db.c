/* ==================================================================
 * src_reconstructed/game/misc/batch_07c4b1_07d7db.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0007c4b1@0007c4b1, FUN_0007c5a1@0007c5a1, FUN_0007c62a@0007c62a, FUN_0007c659@0007c659, FUN_0007c704@0007c704, FUN_0007c8ce@0007c8ce, FUN_0007c972@0007c972, FUN_0007cb59@0007cb59, FUN_0007cb9b@0007cb9b, FUN_0007cc97@0007cc97, FUN_0007cd09@0007cd09, FUN_0007cd6c@0007cd6c, FUN_0007cdca@0007cdca, FUN_0007ce24@0007ce24, FUN_0007ce4d@0007ce4d, FUN_0007ce51@0007ce51, FUN_0007ce78@0007ce78, FUN_0007ce99@0007ce99, FUN_0007cf80@0007cf80, FUN_0007cfe8@0007cfe8, FUN_0007d65b@0007d65b, FUN_0007d6a6@0007d6a6, FUN_0007d771@0007d771, FUN_0007d78e@0007d78e, FUN_0007d7db@0007d7db
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0007c4b1 @ 0x0007c4b1  size=137 ---- */
uint FUN_0007c4b1(undefined4 *param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  uint uVar2;
  undefined1 auStack_20 [16];
  
  if (param_1[3] == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = 0;
    if ((*(byte *)((int)param_1 + 0xd) & 0x10) != 0) {
      uVar2 = FUN_00085b6a(param_1);
    }
    uVar1 = FUN_0007cc97((int)param_1);
    if (uVar1 != 0xffffffff) {
      param_3 = 0;
      __lseek(param_1[4],uVar1,0);
    }
    if (param_2 != 0) {
      uVar1 = FUN_0007c054(param_1[4],uVar1,param_3,param_1);
      uVar2 = uVar2 | uVar1;
    }
    if ((*(byte *)(param_1 + 3) & 8) != 0) {
      FUN_0007cd6c((undefined4 *)param_1[2]);
      param_1[2] = 0;
    }
    if ((*(byte *)((int)param_1 + 0xd) & 8) != 0) {
      FUN_0007c448(auStack_20,(uint)*(byte *)((int)param_1 + 0x19));
      thunk_FUN_00085a40(auStack_20);
    }
  }
  return uVar2;
}

/* ---- FUN_0007c5a1 @ 0x0007c5a1  size=137 ---- */
uint FUN_0007c5a1(undefined4 *param_1)

{
  int iVar1;
  uint uVar2;
  
  if ((*(byte *)(param_1 + 3) & 1) == 0) {
    FUN_0007c0a9(4);
    uVar2 = 0xffffffff;
    *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) | 0x20;
  }
  else {
    iVar1 = param_1[1];
    param_1[1] = iVar1 + -1;
    if (iVar1 + -1 < 0) {
      uVar2 = FUN_0007c62a(param_1);
    }
    else {
      uVar2 = (uint)*(byte *)*param_1;
      *param_1 = (byte *)*param_1 + 1;
    }
  }
  if ((*(byte *)(param_1 + 3) & 0x40) == 0) {
    if (uVar2 == 0xd) {
      iVar1 = param_1[1];
      param_1[1] = iVar1 + -1;
      if (iVar1 + -1 < 0) {
        uVar2 = FUN_0007c62a(param_1);
      }
      else {
        uVar2 = (uint)*(byte *)*param_1;
        *param_1 = (byte *)*param_1 + 1;
      }
    }
    if (uVar2 == 0x1a) {
      uVar2 = 0xffffffff;
      *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) | 0x10;
    }
  }
  return uVar2;
}

/* ---- FUN_0007c62a @ 0x0007c62a  size=47 ---- */
uint FUN_0007c62a(undefined4 *param_1)

{
  byte *pbVar1;
  int iVar2;
  
  iVar2 = FUN_0007c659(param_1);
  if (iVar2 == 0) {
    return 0xffffffff;
  }
  pbVar1 = (byte *)*param_1;
  param_1[1] = param_1[1] + -1;
  *param_1 = pbVar1 + 1;
  return (uint)*pbVar1;
}

/* ---- FUN_0007c659 @ 0x0007c659  size=171 ---- */
undefined4 FUN_0007c659(undefined4 *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  
  if (param_1[2] == 0) {
    FUN_00085af3(param_1);
  }
  if (((*(byte *)((int)param_1 + 0xd) & 0x20) != 0) && ((*(byte *)((int)param_1 + 0xd) & 6) != 0)) {
    __flushall(0x2000);
  }
  uVar1 = param_1[3];
  *param_1 = param_1[2];
  *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) & 0xfb;
  if (((uVar1 & 0x2400) == 0x2400) && (param_1[4] == 0)) {
    param_1[1] = 0;
    uVar1 = FUN_000861bf();
    if (uVar1 != 0xffffffff) {
      *(char *)*param_1 = (char)uVar1;
      param_1[1] = 1;
    }
  }
  else {
    if ((*(byte *)((int)param_1 + 0xd) & 4) == 0) {
      uVar2 = param_1[5];
    }
    else {
      uVar2 = 1;
    }
    uVar2 = __qread(param_1[4],*param_1,uVar2);
    param_1[1] = uVar2;
  }
  if ((int)param_1[1] < 1) {
    if (param_1[1] == 0) {
      *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) | 0x10;
    }
    else {
      param_1[1] = 0;
      *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) | 0x20;
    }
  }
  return param_1[1];
}

/* ---- FUN_0007c704 @ 0x0007c704  size=458 ---- */
uint FUN_0007c704(char *param_1,uint param_2,int param_3,int *param_4)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  char *local_18;
  uint local_14;
  uint local_10;
  
  if ((*(byte *)(param_4 + 3) & 1) == 0) {
    FUN_0007c0a9(4);
    *(byte *)(param_4 + 3) = *(byte *)(param_4 + 3) | 0x20;
    return 0;
  }
  local_14 = param_3 * param_2;
  if (local_14 == 0) {
    return 0;
  }
  if (param_4[2] == 0) {
    FUN_00085af3(param_4);
  }
  local_10 = 0;
  local_18 = param_1;
  if ((*(byte *)(param_4 + 3) & 0x40) == 0) {
    pcVar5 = param_1 + local_14;
    do {
      if ((param_4[1] == 0) && (iVar2 = FUN_0007c659(param_4), iVar2 == 0)) break;
      pcVar6 = (char *)*param_4;
      param_4[1] = param_4[1] + -1;
      *param_4 = (int)(pcVar6 + 1);
      cVar1 = *pcVar6;
      if (cVar1 == '\r') {
        if ((param_4[1] == 0) && (iVar2 = FUN_0007c659(param_4), iVar2 == 0)) break;
        pcVar6 = (char *)*param_4;
        param_4[1] = param_4[1] + -1;
        *param_4 = (int)(pcVar6 + 1);
        cVar1 = *pcVar6;
      }
      if (cVar1 == '\x1a') goto LAB_0007c808;
      *param_1 = cVar1;
      local_10 = local_10 + 1;
      param_1 = param_1 + 1;
    } while (param_1 != pcVar5);
  }
  else {
    do {
      while( true ) {
        uVar4 = param_4[1];
        if (uVar4 != 0) {
          if (local_14 < uVar4) {
            uVar4 = local_14;
          }
          pcVar5 = (char *)*param_4;
          pcVar6 = local_18;
          for (uVar3 = uVar4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
            *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
            pcVar5 = pcVar5 + 4;
            pcVar6 = pcVar6 + 4;
          }
          for (uVar3 = uVar4 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
            *pcVar6 = *pcVar5;
            pcVar5 = pcVar5 + 1;
            pcVar6 = pcVar6 + 1;
          }
          local_18 = local_18 + uVar4;
          local_10 = local_10 + uVar4;
          local_14 = local_14 - uVar4;
          *param_4 = *param_4 + uVar4;
          param_4[1] = param_4[1] - uVar4;
        }
        if (local_14 == 0) goto LAB_0007c8bc;
        if ((local_14 < (uint)param_4[5]) && ((*(byte *)((int)param_4 + 0xd) & 4) == 0)) break;
        uVar4 = local_14;
        if (((*(byte *)((int)param_4 + 0xd) & 4) == 0) && (0x200 < local_14)) {
          uVar4 = (uint)((uint3)(local_14 >> 8) & 0xfffffe) << 8;
        }
        iVar2 = __qread(param_4[4],local_18,uVar4);
        if (iVar2 == -1) {
          *(byte *)(param_4 + 3) = *(byte *)(param_4 + 3) | 0x20;
          goto LAB_0007c8bc;
        }
        if (iVar2 == 0) goto LAB_0007c808;
        local_18 = local_18 + iVar2;
        local_14 = local_14 - iVar2;
        local_10 = local_10 + iVar2;
      }
      iVar2 = FUN_0007c659(param_4);
    } while (iVar2 != 0);
  }
LAB_0007c8bc:
  return local_10 / param_2;
LAB_0007c808:
  *(byte *)(param_4 + 3) = *(byte *)(param_4 + 3) | 0x10;
  goto LAB_0007c8bc;
}

/* ---- FUN_0007c8ce @ 0x0007c8ce  size=164 ---- */
uint FUN_0007c8ce(uint param_1,int *param_2)

{
  uint uVar1;
  int iVar2;
  
  if ((*(byte *)(param_2 + 3) & 2) == 0) {
    FUN_0007c0a9(4);
    *(byte *)(param_2 + 3) = *(byte *)(param_2 + 3) | 0x20;
LAB_0007c8e9:
    uVar1 = 0xffffffff;
  }
  else {
    if (param_2[2] == 0) {
      FUN_00085af3(param_2);
    }
    uVar1 = 0x400;
    if ((param_1 == 10) && (uVar1 = 0x600, (*(byte *)(param_2 + 3) & 0x40) == 0)) {
      *(byte *)((int)param_2 + 0xd) = *(byte *)((int)param_2 + 0xd) | 0x10;
      *(undefined1 *)*param_2 = 0xd;
      iVar2 = param_2[1];
      *param_2 = *param_2 + 1;
      param_2[1] = iVar2 + 1;
      if (iVar2 + 1 == param_2[5]) {
        iVar2 = FUN_00085b6a(param_2);
        if (iVar2 != 0) goto LAB_0007c8e9;
      }
    }
    *(byte *)((int)param_2 + 0xd) = *(byte *)((int)param_2 + 0xd) | 0x10;
    *(char *)*param_2 = (char)param_1;
    iVar2 = param_2[1];
    *param_2 = *param_2 + 1;
    param_2[1] = iVar2 + 1;
    if (((uVar1 & param_2[3]) != 0) || (iVar2 + 1 == param_2[5])) {
      iVar2 = FUN_00085b6a(param_2);
      if (iVar2 != 0) goto LAB_0007c8e9;
    }
    uVar1 = param_1 & 0xff;
  }
  return uVar1;
}

/* ---- FUN_0007c972 @ 0x0007c972  size=487 ---- */
uint FUN_0007c972(byte *param_1,uint param_2,int param_3,int *param_4)

{
  uint uVar1;
  bool bVar2;
  uint uVar3;
  byte bVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *local_20;
  uint local_18;
  uint local_14;
  uint local_10;
  
  if ((*(byte *)(param_4 + 3) & 2) == 0) {
    FUN_0007c0a9(4);
    *(byte *)(param_4 + 3) = *(byte *)(param_4 + 3) | 0x20;
    local_18 = 0;
  }
  else {
    local_14 = param_3 * param_2;
    if (local_14 == 0) {
      local_18 = 0;
    }
    else {
      if (param_4[2] == 0) {
        FUN_00085af3(param_4);
      }
      uVar1 = param_4[3];
      bVar4 = *(byte *)(param_4 + 3);
      local_18 = 0;
      *(byte *)(param_4 + 3) = bVar4 & 0xcf;
      local_20 = param_1;
      if ((bVar4 & 0x40) == 0) {
        bVar2 = false;
        if ((*(byte *)((int)param_4 + 0xd) & 4) != 0) {
          bVar4 = *(byte *)((int)param_4 + 0xd) & 0xfa;
          *(byte *)((int)param_4 + 0xd) = bVar4;
          bVar2 = true;
          *(byte *)((int)param_4 + 0xd) = bVar4 | 1;
        }
        do {
          bVar4 = *local_20;
          local_20 = local_20 + 1;
          FUN_0007c8ce((uint)bVar4,param_4);
          if ((*(byte *)(param_4 + 3) & 0x30) != 0) break;
          local_18 = local_18 + 1;
        } while (local_14 - local_18 != 0);
        if (bVar2) {
          bVar4 = *(byte *)((int)param_4 + 0xd) & 0xfa;
          *(byte *)((int)param_4 + 0xd) = bVar4;
          *(byte *)((int)param_4 + 0xd) = bVar4 | 4;
          FUN_00085b6a(param_4);
        }
      }
      else {
        do {
          if ((param_4[1] == 0) && ((uint)param_4[5] <= local_14)) {
            local_10 = (uint)((uint3)(local_14 >> 8) & 0xfffffe) << 8;
            if ((local_14 & 0xfffffe00) == 0) {
              local_10 = local_14;
            }
            uVar3 = FUN_000861fb(param_4[4],(char *)local_20,local_10);
            if (uVar3 != 0xffffffff) {
              if (uVar3 == local_10) goto LAB_0007ca9a;
              FUN_0007c0a9(0xc);
            }
            *(byte *)(param_4 + 3) = *(byte *)(param_4 + 3) | 0x20;
          }
          else {
            local_10 = param_4[5] - param_4[1];
            if (local_14 < local_10) {
              local_10 = local_14;
            }
            pbVar5 = local_20;
            pbVar6 = (byte *)*param_4;
            for (uVar3 = local_10 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
              *(undefined4 *)pbVar6 = *(undefined4 *)pbVar5;
              pbVar5 = pbVar5 + 4;
              pbVar6 = pbVar6 + 4;
            }
            for (uVar3 = local_10 & 3; uVar3 != 0; uVar3 = uVar3 - 1) {
              *pbVar6 = *pbVar5;
              pbVar5 = pbVar5 + 1;
              pbVar6 = pbVar6 + 1;
            }
            bVar4 = *(byte *)((int)param_4 + 0xd);
            *param_4 = *param_4 + local_10;
            param_4[1] = param_4[1] + local_10;
            *(byte *)((int)param_4 + 0xd) = bVar4 | 0x10;
            if ((param_4[1] == param_4[5]) || ((bVar4 & 4) != 0)) {
              FUN_00085b6a(param_4);
            }
          }
LAB_0007ca9a:
          local_20 = local_20 + local_10;
          local_18 = local_18 + local_10;
          local_14 = local_14 - local_10;
        } while ((local_14 != 0) && ((*(byte *)(param_4 + 3) & 0x20) == 0));
      }
      if ((*(byte *)(param_4 + 3) & 0x20) != 0) {
        local_18 = 0;
      }
      param_4[3] = param_4[3] | uVar1 & 0x30;
      local_18 = local_18 / param_2;
    }
  }
  return local_18;
}

/* ---- FUN_0007cb59 @ 0x0007cb59  size=66 ---- */
undefined4 FUN_0007cb59(int param_1,int *param_2)

{
  *(byte *)(param_2 + 3) = *(byte *)(param_2 + 3) & 0xef;
  if ((param_1 <= param_2[1]) && (param_2[2] - *param_2 <= param_1)) {
    *param_2 = *param_2 + param_1;
    param_2[1] = param_2[1] - param_1;
    return 0;
  }
  param_2[1] = 0;
  *param_2 = param_2[2];
  return 1;
}

/* ---- FUN_0007cb9b @ 0x0007cb9b  size=252 ---- */
undefined4 FUN_0007cb9b(int *param_1,uint param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  long lVar3;
  
  if ((*(byte *)(param_1 + 3) & 6) == 0) {
    if (param_3 == 0) {
      lVar3 = tell(param_1[4]);
      iVar1 = FUN_0007cb59(param_2 - (lVar3 - param_1[1]),param_1);
      if ((iVar1 != 0) && (iVar1 = __lseek(param_1[4],param_2,0), iVar1 == -1)) {
        return 0xffffffff;
      }
    }
    else if (param_3 < 2) {
      iVar1 = param_1[1];
      iVar2 = FUN_0007cb59(param_2,param_1);
      if ((iVar2 != 0) && (iVar1 = __lseek(param_1[4],param_2 - iVar1,(char)param_3), iVar1 == -1))
      {
        return 0xffffffff;
      }
    }
    else {
      if (param_3 != 2) goto LAB_0007cbc1;
      *param_1 = param_1[2];
      *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) & 0xef;
      param_1[1] = 0;
      iVar1 = __lseek(param_1[4],param_2,2);
      if (iVar1 == -1) {
        return 0xffffffff;
      }
    }
  }
  else {
    if ((*(byte *)((int)param_1 + 0xd) & 0x10) == 0) {
      if (param_3 == 1) {
        param_2 = param_2 - param_1[1];
      }
      param_1[1] = 0;
      *param_1 = param_1[2];
    }
    else {
      iVar1 = FUN_00085b6a(param_1);
      if (iVar1 != 0) {
        if (param_3 != 0) {
          return 0xffffffff;
        }
        if (-1 < (int)param_2) {
          return 0xffffffff;
        }
LAB_0007cbc1:
        FUN_0007c0a9(9);
        return 0xffffffff;
      }
    }
    *(byte *)(param_1 + 3) = *(byte *)(param_1 + 3) & 0xeb;
    iVar1 = __lseek(param_1[4],param_2,(char)param_3);
    if (iVar1 == -1) {
      return 0xffffffff;
    }
  }
  return 0;
}

/* ---- FUN_0007cc97 @ 0x0007cc97  size=48 ---- */
int FUN_0007cc97(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = tell(*(int *)(param_1 + 0x10));
  if ((iVar2 != -1) && (iVar1 = *(int *)(param_1 + 4), iVar1 != 0)) {
    if ((*(byte *)(param_1 + 0xd) & 0x10) != 0) {
      return iVar1 + iVar2;
    }
    iVar2 = iVar2 - iVar1;
  }
  return iVar2;
}

/* ---- FUN_0007cd09 @ 0x0007cd09  size=99 ---- */
char * FUN_0007cd09(char *param_1,int param_2,undefined4 *param_3)

{
  uint uVar1;
  char *pcVar2;
  uint local_14;
  
  uVar1 = param_3[3];
  *(byte *)(param_3 + 3) = *(byte *)(param_3 + 3) & 0xcf;
  pcVar2 = param_1;
  do {
    param_2 = param_2 + -1;
    if (param_2 < 1) break;
    local_14 = FUN_0007c5a1(param_3);
    if (local_14 == 0xffffffff) break;
    *pcVar2 = (char)local_14;
    pcVar2 = pcVar2 + 1;
  } while ((char)local_14 != '\n');
  if ((local_14 == 0xffffffff) && ((pcVar2 == param_1 || ((*(byte *)(param_3 + 3) & 0x20) != 0)))) {
    param_1 = (char *)0x0;
  }
  else {
    *pcVar2 = '\0';
  }
  param_3[3] = param_3[3] | uVar1 & 0x30;
  return param_1;
}

/* ---- FUN_0007cd6c @ 0x0007cd6c  size=94 ---- */
void FUN_0007cd6c(undefined4 *param_1)

{
  undefined4 *puVar1;
  ushort in_DS;
  
  for (puVar1 = DAT_000ddf84;
      ((undefined4 *)puVar1[2] != (undefined4 *)0x0 &&
      ((param_1 < puVar1 || ((undefined4 *)puVar1[2] <= param_1))));
      puVar1 = (undefined4 *)puVar1[2]) {
  }
  FUN_00086486(param_1,(uint)in_DS,(int)puVar1);
  if ((puVar1 != DAT_000ddf88) && (DAT_000ddf8c < (uint)puVar1[5])) {
    DAT_000ddf8c = puVar1[5];
  }
  DAT_001180ed = 0;
  return;
}

/* ---- FUN_0007cdca @ 0x0007cdca  size=90 ---- */
byte * FUN_0007cdca(byte *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  undefined4 *puVar5;
  byte *pbVar6;
  
  if ((DAT_000df7c0 != (undefined4 *)0x0) && (param_1 != (byte *)0x0)) {
    uVar3 = 0xffffffff;
    pbVar6 = param_1;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      bVar1 = *pbVar6;
      pbVar6 = pbVar6 + 1;
    } while (bVar1 != 0);
    iVar4 = ~uVar3 - 1;
    for (puVar5 = DAT_000df7c0; pbVar6 = (byte *)*puVar5, pbVar6 != (byte *)0x0; puVar5 = puVar5 + 1
        ) {
      iVar2 = FUN_00085a88(pbVar6,param_1,iVar4);
      if ((iVar2 == 0) && (pbVar6[iVar4] == 0x3d)) {
        return pbVar6 + ~uVar3;
      }
    }
  }
  return (byte *)0x0;
}

/* ---- FUN_0007ce24 @ 0x0007ce24  size=41 ---- */
uint FUN_0007ce24(int param_1)

{
  uint uVar1;
  
  uVar1 = (uint)**(byte **)(param_1 + 8);
  if (uVar1 != 0) {
    *(byte **)(param_1 + 8) = *(byte **)(param_1 + 8) + 1;
    return uVar1;
  }
  *(byte *)(param_1 + 0x10) = *(byte *)(param_1 + 0x10) | 2;
  return 0xffffffff;
}

/* ---- FUN_0007ce4d @ 0x0007ce4d  size=4 ---- */
void FUN_0007ce4d(undefined4 param_1,int param_2)

{
  *(int *)(param_2 + 8) = *(int *)(param_2 + 8) + -1;
  return;
}

/* ---- FUN_0007ce51 @ 0x0007ce51  size=39 ---- */
void FUN_0007ce51(undefined4 param_1,byte *param_2,int *param_3)

{
  code *local_1c;
  code *local_18;
  undefined4 local_14;
  
  local_1c = FUN_0007ce24;
  local_18 = FUN_0007ce4d;
  local_14 = param_1;
  FUN_00086592(&local_1c,param_2,param_3);
  return;
}

/* ---- FUN_0007ce78 @ 0x0007ce78  size=33 ---- */
void __cdecl FUN_0007ce78(undefined4 param_1,byte *param_2,...)

{
  undefined1 *local_c [2];
  
  local_c[0] = &stack0x0000000c;
  FUN_0007ce51(param_1,param_2,(int *)local_c);
  return;
}

/* ---- FUN_0007ce99 @ 0x0007ce99  size=227 ---- */
uint * FUN_0007ce99(undefined2 *param_1)

{
  bool bVar1;
  uint *puVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  ushort in_DS;
  
  if ((param_1 == (undefined2 *)0x0) || ((undefined2 *)0xffffffd4 < param_1)) {
    puVar2 = (uint *)0x0;
  }
  else {
    puVar2 = (uint *)0x0;
    bVar1 = false;
    uVar5 = (int)param_1 + 3U & 0xfffffffc;
    while( true ) {
      while( true ) {
        uVar3 = uVar5;
        if (uVar5 < 0xc) {
          uVar3 = 0xc;
        }
        if ((uVar3 <= DAT_000ddf8c) || (iVar4 = DAT_000ddf88, DAT_000ddf88 == 0)) {
          DAT_000ddf8c = 0;
          iVar4 = DAT_000ddf84;
        }
        for (; iVar4 != 0; iVar4 = *(int *)(iVar4 + 8)) {
          DAT_000ddf88 = iVar4;
          puVar2 = FUN_000863de((uint)param_1,(uint)in_DS,iVar4);
          if (puVar2 != (uint *)0x0) goto LAB_0007cf63;
          if (DAT_000ddf8c < *(uint *)(iVar4 + 0x14)) {
            DAT_000ddf8c = *(uint *)(iVar4 + 0x14);
          }
        }
        if ((bVar1) || (iVar4 = FUN_000874a8(param_1), iVar4 == 0)) break;
        bVar1 = true;
      }
      iVar4 = FUN_00087663();
      if (iVar4 == 0) break;
      bVar1 = false;
    }
LAB_0007cf63:
    DAT_001180ed = 0;
  }
  return puVar2;
}

/* ---- FUN_0007cf80 @ 0x0007cf80  size=104 ---- */
undefined4 FUN_0007cf80(void)

{
  undefined4 uVar1;
  
  if ((DAT_000df7d8 == 0) && (DAT_000df7dc == 0)) {
    DAT_001180f0 = 0;
    DAT_00118104 = 0;
    DAT_00118100 = 0xffffffff;
    FUN_00087670();
    uVar1 = FUN_00087750();
    if ((short)uVar1 < 0) {
      FUN_00087810();
      return 0xfffffffd;
    }
    DAT_000df7d8 = 1;
    DAT_000df7dc = 1;
    FUN_00087670();
    return 0;
  }
  return 0xfffffff5;
}

/* ---- FUN_0007cfe8 @ 0x0007cfe8  size=40 ---- */
undefined4 FUN_0007cfe8(void)

{
  if (DAT_000df7d8 == 0) {
    return 0xffffffff;
  }
  FUN_00087810();
  DAT_000df7d8 = 0;
  DAT_000df7dc = 0;
  return 0;
}

/* ---- FUN_0007d65b @ 0x0007d65b  size=27 ---- */
void FUN_0007d65b(void)

{
  PTR_FUN_000decf4 = FUN_00088e49;
  PTR_FUN_000decf8 = FUN_00088f6e;
  return;
}

/* ---- FUN_0007d6a6 @ 0x0007d6a6  size=203 ---- */
void FUN_0007d6a6(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  code *pcVar2;
  int iVar3;
  undefined2 extraout_var;
  uint uVar4;
  uint *puVar5;
  undefined2 in_CS;
  ushort in_CR0;
  undefined2 uStack_6;
  undefined2 uStack_4;
  
  DAT_000dc73c = 3;
  DAT_000de014 = 1;
  DAT_000de012 = in_CR0 & 6;
  uVar1 = InterruptDescriptorTableRegister();
  uStack_6 = (undefined2)((uint)uVar1 >> 0x10);
  iVar3 = CONCAT22(uStack_4,uStack_6);
  puVar5 = (uint *)(iVar3 + 0x38);
  if (DAT_000ddddc == '\0') {
    if (DAT_000dddda == '\0') {
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)(0x2507,FUN_00089364,puVar5,in_CS);
      pcVar2 = (code *)swi(0x21);
      (*pcVar2)(CONCAT22(extraout_var,0xf304));
    }
    else if (DAT_000dddda == '\t') {
      FUN_0007d771();
      *puVar5 = param_2;
      *(undefined4 *)(iVar3 + 0x3c) = param_4;
      (**(code **)(DAT_000dc2b8 + 0x30))(0xe02,param_2,4);
    }
    else if (DAT_000dddda == '\x01') {
      FUN_0008c1a2(0);
    }
    else {
      uVar4 = FUN_0008c1a2(0);
      if ((char)uVar4 != '\x01') {
        FUN_0007d78e(uVar4,param_2 & 0xffff0000,puVar5);
      }
    }
  }
  else {
    FUN_0007d771();
    *puVar5 = param_2;
    *(undefined4 *)(iVar3 + 0x3c) = param_4;
    FUN_0007d7db();
  }
  return;
}

/* ---- FUN_0007d771 @ 0x0007d771  size=29 ---- */
void FUN_0007d771(void)

{
  return;
}

/* ---- FUN_0007d78e @ 0x0007d78e  size=77 ---- */
void FUN_0007d78e(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  code *pcVar1;
  undefined2 extraout_var;
  undefined2 in_ES;
  undefined4 uStack00000004;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)(0x2502,param_2,param_3,7);
  DAT_000de00c = param_3;
  DAT_000de010 = in_ES;
  if (DAT_000dddda < '\x03') {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)(CONCAT22(extraout_var,0x2504),FUN_00089364,param_3,7);
  }
  else {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)(CONCAT22(extraout_var,0x2504),FUN_000892f4);
    uStack00000004 = 0x7d7c3;
    FUN_0007d7db();
  }
  return;
}

/* ---- FUN_0007d7db @ 0x0007d7db  size=32 ---- */
void FUN_0007d7db(void)

{
  code *pcVar1;
  undefined2 uVar2;
  
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)(0x2535,&DAT_000ddfcc);
  _DAT_000ddfcc = _DAT_000ddfcc & 0xfffffffd | 4;
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)(uVar2,&DAT_000ddfcc,1);
  return;
}
