/* ==================================================================
 * src_reconstructed/game/misc/batch_06e910_079897.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0006e910@0006e910, FUN_00077e50@00077e50, FUN_00077f83@00077f83, FUN_00077fde@00077fde, FUN_00078002@00078002, FUN_00078025@00078025, FUN_00078086@00078086, FUN_00078161@00078161, FUN_00078168@00078168, FUN_000785b1@000785b1, FUN_000785c9@000785c9, FUN_0007861a@0007861a, FUN_00078627@00078627, FUN_0007865f@0007865f, FUN_00078740@00078740, FUN_00078770@00078770, FUN_00078860@00078860, FUN_00079404@00079404, FUN_0007944f@0007944f, FUN_0007949e@0007949e, FUN_0007949f@0007949f, FUN_0007955c@0007955c, FUN_00079645@00079645, FUN_00079743@00079743, FUN_00079897@00079897
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0006e910 @ 0x0006e910  size=119 ---- */
uint FUN_0006e910(uint param_1)

{
  uint uVar1;
  int iVar3;
  undefined2 uVar2;
  
  uVar2 = (undefined2)(param_1 >> 0x10);
  uVar1 = CONCAT22(uVar2,video_mode);
  if (video_mode < 0x25) {
    if (video_mode == 0) {
      DAT_000dc740 = 0;
      return uVar1;
    }
    if (video_mode != 8) {
      return uVar1;
    }
LAB_0006e96c:
    iVar3 = 5;
  }
  else {
    if ((video_mode < 0x26) || (video_mode < 0x27)) {
      DAT_000dc740 = 0;
      return CONCAT22(uVar2,video_mode) & 0xffff00ff;
    }
    if (video_mode < 0xb8) {
      if (video_mode != 0xb7) {
        return uVar1;
      }
    }
    else if (0xb8 < video_mode) {
      if (video_mode != 0xb9) {
        return uVar1;
      }
      goto LAB_0006e96c;
    }
    iVar3 = 3;
  }
  DAT_000dc740 = (char)(((ulonglong)param_1 & 0xffffffff000000ff) % (ulonglong)(longlong)iVar3);
  return (uint)(((ulonglong)param_1 & 0xffffffff000000ff) / (ulonglong)(longlong)iVar3);
}

/* ---- FUN_00077e50 @ 0x00077e50  size=307 ---- */
byte * FUN_00077e50(char *param_1,int *param_2,int param_3)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  byte *pbVar4;
  byte *pbVar5;
  
  *(undefined1 *)(param_3 + 0x17) = 0;
  *(undefined1 *)(param_3 + 0x16) = 0x20;
  pbVar4 = (byte *)FUN_00077f83(param_1,param_3);
  *(undefined4 *)(param_3 + 4) = 0;
  if ((*pbVar4 < 0x30) || (0x39 < *pbVar4)) {
    if (*pbVar4 == 0x2a) {
      piVar2 = (int *)*param_2;
      *param_2 = (int)(piVar2 + 1);
      iVar3 = *piVar2;
      *(int *)(param_3 + 4) = iVar3;
      if (iVar3 < 0) {
        *(int *)(param_3 + 4) = -iVar3;
        *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) | 8;
      }
      pbVar4 = pbVar4 + 1;
    }
  }
  else {
    do {
      bVar1 = *pbVar4;
      pbVar4 = pbVar4 + 1;
      *(uint *)(param_3 + 4) = *(int *)(param_3 + 4) * 10 + (bVar1 - 0x30);
      if (*pbVar4 < 0x30) break;
    } while (*pbVar4 < 0x3a);
  }
  *(undefined4 *)(param_3 + 8) = 0xffffffff;
  pbVar5 = pbVar4;
  if (*pbVar4 == 0x2e) {
    pbVar5 = pbVar4 + 1;
    *(undefined4 *)(param_3 + 8) = 0;
    if (*pbVar5 == 0x2a) {
      piVar2 = (int *)*param_2;
      *param_2 = (int)(piVar2 + 1);
      iVar3 = *piVar2;
      *(int *)(param_3 + 8) = iVar3;
      if (iVar3 < 0) {
        *(undefined4 *)(param_3 + 8) = 0xffffffff;
      }
      pbVar5 = pbVar4 + 2;
    }
    else {
      for (; (0x2f < *pbVar5 && (*pbVar5 < 0x3a)); pbVar5 = pbVar5 + 1) {
        *(uint *)(param_3 + 8) = *(int *)(param_3 + 8) * 10 + (*pbVar5 - 0x30);
      }
    }
  }
  bVar1 = *pbVar5;
  pbVar4 = pbVar5 + 1;
  if (bVar1 < 0x4e) {
    if (0x45 < bVar1) {
      if (bVar1 < 0x47) {
        *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) | 0x80;
      }
      else {
        if (bVar1 != 0x4c) {
          return pbVar5;
        }
        *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) | 0x40;
      }
      return pbVar4;
    }
  }
  else {
    if (0x4e < bVar1) {
      if (bVar1 < 0x6c) {
        if (bVar1 == 0x68) {
          *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) | 0x10;
          return pbVar4;
        }
        return pbVar5;
      }
      if ((0x6c < bVar1) && (bVar1 != 0x77)) {
        return pbVar5;
      }
      *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) | 0x20;
      return pbVar5 + 1;
    }
    *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) | 0x40;
    pbVar5 = pbVar4;
  }
  return pbVar5;
}

/* ---- FUN_00077f83 @ 0x00077f83  size=91 ---- */
void FUN_00077f83(char *param_1,int param_2)

{
  char cVar1;
  byte bVar2;
  
  *(undefined1 *)(param_2 + 0x14) = 0;
  do {
    cVar1 = *param_1;
    if (cVar1 == '-') {
      *(byte *)(param_2 + 0x14) = *(byte *)(param_2 + 0x14) | 8;
    }
    else if (cVar1 == '#') {
      *(byte *)(param_2 + 0x14) = *(byte *)(param_2 + 0x14) | 1;
    }
    else if (cVar1 == '+') {
      bVar2 = *(byte *)(param_2 + 0x14);
      *(byte *)(param_2 + 0x14) = bVar2 | 4;
      *(byte *)(param_2 + 0x14) = bVar2 & 0xfd | 4;
    }
    else if (cVar1 == ' ') {
      if ((*(byte *)(param_2 + 0x14) & 4) == 0) {
        *(byte *)(param_2 + 0x14) = *(byte *)(param_2 + 0x14) | 2;
      }
    }
    else {
      if (cVar1 != '0') {
        return;
      }
      *(undefined1 *)(param_2 + 0x16) = 0x30;
    }
    param_1 = param_1 + 1;
  } while( true );
}

/* ---- FUN_00077fde @ 0x00077fde  size=36 ---- */
void FUN_00077fde(char *param_1,undefined4 param_2,int param_3)

{
  char cVar1;
  int iVar2;
  
  for (iVar2 = 0; (cVar1 = *param_1, param_1 = param_1 + 1, cVar1 != '\0' && (iVar2 != param_3));
      iVar2 = iVar2 + 1) {
  }
  return;
}

/* ---- FUN_00078002 @ 0x00078002  size=35 ---- */
void FUN_00078002(short *param_1,undefined4 param_2,int param_3)

{
  short sVar1;
  int iVar2;
  
  for (iVar2 = 0; (sVar1 = *param_1, param_1 = param_1 + 1, sVar1 != 0 && (iVar2 != param_3));
      iVar2 = iVar2 + 1) {
  }
  return;
}

/* ---- FUN_00078025 @ 0x00078025  size=97 ---- */
void FUN_00078025(int param_1,char *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  char *pcVar4;
  char *pcVar5;
  
  itoa(param_1,param_2,0x10);
  uVar3 = 0xffffffff;
  pcVar4 = param_2;
  do {
    if (uVar3 == 0) break;
    uVar3 = uVar3 - 1;
    cVar1 = *pcVar4;
    pcVar4 = pcVar4 + 1;
  } while (cVar1 != '\0');
  iVar2 = param_3 + -1;
  pcVar4 = param_2 + (~uVar3 - 1);
  pcVar5 = param_2 + iVar2;
  while (pcVar4 != param_2) {
    pcVar4 = pcVar4 + -1;
    iVar2 = iVar2 + -1;
    *pcVar5 = *pcVar4;
    pcVar5 = pcVar5 + -1;
  }
  pcVar4 = param_2 + iVar2;
  for (; -1 < iVar2; iVar2 = iVar2 + -1) {
    *pcVar4 = '0';
    pcVar4 = pcVar4 + -1;
  }
  param_2[param_3] = '\0';
  return;
}

/* ---- FUN_00078086 @ 0x00078086  size=219 ---- */
void FUN_00078086(char *param_1,uint param_2,int param_3)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  
  pcVar2 = param_1;
  if ((int)param_2 < 0) {
    param_2 = -param_2;
    pcVar2 = param_1 + 1;
    *param_1 = '-';
  }
  if (*(int *)(param_3 + 8) == -1) {
    *(undefined4 *)(param_3 + 8) = 4;
  }
  itoa(param_2 >> 0x10,pcVar2,10);
  pcVar4 = pcVar2;
  do {
    pcVar3 = pcVar4;
    pcVar4 = pcVar3 + 1;
  } while (*pcVar3 != '\0');
  if (*(int *)(param_3 + 8) != 0) {
    *pcVar3 = '.';
    for (iVar1 = 0; iVar1 < *(int *)(param_3 + 8); iVar1 = iVar1 + 1) {
      param_2 = (param_2 & 0xffff) * 10;
      *pcVar4 = (char)(param_2 >> 0x10) + '0';
      pcVar4 = pcVar4 + 1;
    }
    *pcVar4 = '\0';
    pcVar3 = pcVar4;
  }
  if ((param_2 & 0x8000) != 0) {
    while (pcVar3 != pcVar2) {
      pcVar4 = pcVar3 + -1;
      if (*pcVar4 == '.') {
        pcVar4 = pcVar3 + -2;
      }
      if (*pcVar4 != '9') {
        *pcVar4 = *pcVar4 + '\x01';
        return;
      }
      *pcVar4 = '0';
      pcVar3 = pcVar4;
    }
    *pcVar2 = '1';
    pcVar2 = pcVar2 + 1;
    do {
      pcVar4 = pcVar2;
      pcVar2 = pcVar4 + 1;
    } while (*pcVar4 == '0');
    if (*pcVar4 == '.') {
      *pcVar4 = '0';
      pcVar4[1] = '.';
      for (pcVar4 = pcVar4 + 2; *pcVar4 == '0'; pcVar4 = pcVar4 + 1) {
      }
    }
    *pcVar4 = '0';
    pcVar4[1] = '\0';
  }
  return;
}

/* ---- FUN_00078161 @ 0x00078161  size=7 ---- */
void FUN_00078161(void)

{
  (*(code *)PTR_FUN_000decf4)();
  return;
}

/* ---- FUN_00078168 @ 0x00078168  size=1097 ---- */
ushort * FUN_00078168(ushort *param_1,int *param_2,int param_3,ushort *param_4)

{
  byte bVar1;
  undefined1 uVar2;
  uint *puVar3;
  short *psVar4;
  undefined4 *puVar5;
  int *piVar6;
  undefined1 *puVar7;
  bool bVar8;
  int iVar9;
  uint uVar10;
  uint unaff_EBP;
  ushort *puVar11;
  ushort uVar12;
  ushort in_DS;
  bool bVar13;
  
  bVar8 = true;
  bVar1 = *(byte *)(param_3 + 0x15);
  *(undefined4 *)(param_3 + 0xc) = 0;
  if (bVar1 < 0x69) {
    if (0x57 < bVar1) {
      if (bVar1 < 0x59) goto LAB_000781b5;
      if (bVar1 == 100) goto LAB_000781e9;
    }
  }
  else {
    if (0x69 < bVar1) {
      if (bVar1 < 0x75) {
        bVar13 = bVar1 == 0x6f;
      }
      else {
        if (bVar1 < 0x76) goto LAB_000781b5;
        bVar13 = bVar1 == 0x78;
      }
      if (!bVar13) goto LAB_000781f3;
LAB_000781b5:
      if ((*(byte *)(param_3 + 0x14) & 0x20) == 0) {
        if ((*(byte *)(param_3 + 0x14) & 0x10) == 0) {
          puVar3 = (uint *)*param_2;
          *param_2 = (int)(puVar3 + 1);
          unaff_EBP = *puVar3;
        }
        else {
          puVar11 = (ushort *)*param_2;
          *param_2 = (int)(puVar11 + 2);
          unaff_EBP = (uint)*puVar11;
        }
      }
      else {
        puVar3 = (uint *)*param_2;
        *param_2 = (int)(puVar3 + 1);
        unaff_EBP = *puVar3;
      }
      *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) & 0xf9;
    }
LAB_000781e9:
    if (*(int *)(param_3 + 8) != -1) {
      *(undefined1 *)(param_3 + 0x16) = 0x20;
    }
  }
LAB_000781f3:
  bVar1 = *(byte *)(param_3 + 0x15);
  uVar10 = 10;
  puVar11 = param_1;
  uVar12 = in_DS;
  if (bVar1 < 0x65) {
    if (bVar1 < 0x50) {
      if (bVar1 < 0x46) {
        bVar13 = bVar1 == 0x45;
      }
      else {
        if (bVar1 < 0x47) goto LAB_0007829f;
        bVar13 = bVar1 == 0x47;
      }
      if (!bVar13) goto LAB_000784ec;
      goto LAB_000782c9;
    }
    if (0x50 < bVar1) {
      if (bVar1 < 0x58) {
        if (bVar1 != 0x53) goto LAB_000784ec;
LAB_00078358:
        param_1 = param_4;
        if ((*(byte *)(param_3 + 0x14) & 0x80) == 0) {
          if ((*(byte *)(param_3 + 0x14) & 0x40) == 0) {
            puVar5 = (undefined4 *)*param_2;
            *param_2 = (int)(puVar5 + 1);
            puVar11 = (ushort *)*puVar5;
          }
          else {
            puVar5 = (undefined4 *)*param_2;
            *param_2 = (int)(puVar5 + 1);
            puVar11 = (ushort *)*puVar5;
          }
          if (puVar11 != (ushort *)0x0) {
            param_1 = puVar11;
          }
        }
        else {
          puVar5 = (undefined4 *)*param_2;
          *param_2 = (int)(puVar5 + 2);
          if (((ushort *)*puVar5 != (ushort *)0x0) || (*(ushort *)(puVar5 + 1) != 0)) {
            param_1 = (ushort *)*puVar5;
            uVar12 = *(ushort *)(puVar5 + 1);
          }
        }
        bVar1 = *(byte *)(param_3 + 0x14);
        bVar8 = false;
        *(byte *)(param_3 + 0x14) = bVar1 & 0xf9;
        if (*(char *)(param_3 + 0x15) == 'S') {
          if ((bVar1 & 0x20) == 0) {
            uVar10 = (uint)(byte)*param_1;
            param_1 = (ushort *)((int)param_1 + 1);
          }
          else {
            uVar10 = (uint)*param_1;
            param_1 = param_1 + 1;
          }
        }
        else {
          if ((bVar1 & 0x20) == 0) {
            param_2 = (int *)(uint)uVar12;
            iVar9 = *(int *)(param_3 + 8);
            goto LAB_0007830e;
          }
          uVar10 = FUN_00078002((short *)param_1,(uint)uVar12,*(int *)(param_3 + 8));
        }
      }
      else {
        if (bVar1 < 0x59) {
LAB_00078404:
          if (((*(byte *)(param_3 + 0x14) & 1) != 0) && (unaff_EBP != 0)) {
            *(undefined1 *)(param_3 + 0x17) = 0x30;
            *(undefined1 *)(param_3 + 0x19) = 0;
            *(undefined1 *)(param_3 + 0x18) = *(undefined1 *)(param_3 + 0x15);
          }
          uVar10 = 0x10;
LAB_00078421:
          FUN_0006e3bd(unaff_EBP,(char *)param_1,uVar10);
          if (*(char *)(param_3 + 0x15) == 'X') {
            FUN_000785b1((byte *)param_1);
          }
          goto LAB_000782f6;
        }
        if (bVar1 < 99) goto LAB_000784ec;
        if (99 < bVar1) goto LAB_00078318;
        puVar7 = (undefined1 *)*param_2;
        *param_2 = (int)(puVar7 + 4);
        uVar2 = *puVar7;
        *(undefined1 *)((int)param_1 + 1) = 0;
        *(undefined1 *)param_1 = uVar2;
        *(undefined4 *)(param_3 + 8) = 1;
        uVar10 = 1;
        bVar8 = false;
        *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) & 0xf9;
      }
      goto LAB_00078516;
    }
LAB_00078440:
    if (*(int *)(param_3 + 4) == 0) {
      if ((*(byte *)(param_3 + 0x14) & 0x80) == 0) {
        *(undefined4 *)(param_3 + 4) = 8;
      }
      else {
        *(undefined4 *)(param_3 + 4) = 0xd;
      }
    }
    *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) & 0xf9;
    piVar6 = (int *)*param_2;
    *param_2 = (int)(piVar6 + 1);
    iVar9 = *piVar6;
    if ((*(byte *)(param_3 + 0x14) & 0x80) != 0) {
      *param_2 = (int)(piVar6 + 2);
      FUN_00078025(piVar6[1] & 0xffff,(char *)param_1,4);
      *(undefined1 *)(param_1 + 2) = 0x3a;
      puVar11 = (ushort *)((int)param_1 + 5);
    }
    FUN_00078025(iVar9,(char *)puVar11,8);
    if (*(char *)(param_3 + 0x15) == 'P') {
      FUN_000785b1((byte *)param_1);
    }
LAB_00078305:
    iVar9 = -1;
    param_2 = (int *)(uint)in_DS;
    in_DS = uVar12;
LAB_0007830e:
    uVar10 = FUN_00077fde((char *)param_1,param_2,iVar9);
  }
  else {
    if (bVar1 < 0x66) {
LAB_000782c9:
      param_1 = (ushort *)FUN_00078161();
      iVar9 = -1;
      goto LAB_0007830e;
    }
    if (bVar1 < 0x6f) {
      if (bVar1 < 0x67) {
LAB_0007829f:
        if ((*(byte *)(param_3 + 0x14) & 0x10) != 0) {
          puVar3 = (uint *)*param_2;
          *param_2 = (int)(puVar3 + 1);
          FUN_00078086((char *)param_1,*puVar3,param_3);
          iVar9 = -1;
          param_2 = (int *)(uint)in_DS;
          goto LAB_0007830e;
        }
      }
      else if (0x67 < bVar1) {
        if (bVar1 == 0x69) {
LAB_00078318:
          if ((*(byte *)(param_3 + 0x14) & 0x20) == 0) {
            if ((*(byte *)(param_3 + 0x14) & 0x10) == 0) {
              piVar6 = (int *)*param_2;
              *param_2 = (int)(piVar6 + 1);
              itoa(*piVar6,(char *)param_1,10);
              goto LAB_000782f6;
            }
            psVar4 = (short *)*param_2;
            *param_2 = (int)(psVar4 + 2);
            uVar10 = (uint)*psVar4;
          }
          else {
            puVar3 = (uint *)*param_2;
            *param_2 = (int)(puVar3 + 1);
            uVar10 = *puVar3;
          }
          FUN_0006e406(uVar10,(char *)param_1,10);
          goto LAB_000782f6;
        }
        goto LAB_000784ec;
      }
      goto LAB_000782c9;
    }
    if (bVar1 < 0x70) {
      if ((*(byte *)(param_3 + 0x14) & 1) != 0) {
        *(undefined1 *)param_1 = 0x30;
        puVar11 = (ushort *)((int)param_1 + 1);
      }
      FUN_0006e406(unaff_EBP,(char *)puVar11,8);
LAB_000782f6:
      if ((*(int *)(param_3 + 8) == 0) && ((char)*puVar11 == '0')) {
        *(undefined1 *)param_1 = 0;
      }
      goto LAB_00078305;
    }
    if (bVar1 < 0x73) {
      if (bVar1 == 0x70) goto LAB_00078440;
    }
    else {
      if (bVar1 < 0x74) goto LAB_00078358;
      if (0x74 < bVar1) {
        if (bVar1 < 0x76) goto LAB_00078421;
        if (bVar1 == 0x78) goto LAB_00078404;
      }
    }
LAB_000784ec:
    *(undefined4 *)(param_3 + 4) = 0;
    uVar2 = *(undefined1 *)(param_3 + 0x15);
    *(undefined1 *)((int)param_1 + 1) = 0;
    *(undefined1 *)param_1 = uVar2;
    *(undefined4 *)(param_3 + 8) = 1;
    bVar8 = false;
    *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) & 0xf9;
    uVar10 = 1;
  }
LAB_00078516:
  if (!bVar8) goto LAB_0007855c;
  if ((byte)*param_1 == 0x2d) {
    param_1 = (ushort *)((int)param_1 + 1);
    *(undefined1 *)(param_3 + 0x18) = 0;
    uVar10 = uVar10 - 1;
    *(undefined1 *)(param_3 + 0x17) = 0x2d;
  }
  else {
    if ((*(byte *)(param_3 + 0x14) & 2) == 0) {
      if ((*(byte *)(param_3 + 0x14) & 4) == 0) goto LAB_0007854b;
      *(undefined1 *)(param_3 + 0x17) = 0x2b;
    }
    else {
      *(undefined1 *)(param_3 + 0x17) = 0x20;
    }
    *(undefined1 *)(param_3 + 0x18) = 0;
  }
LAB_0007854b:
  if (*(int *)(param_3 + 8) < (int)uVar10) {
    *(uint *)(param_3 + 8) = uVar10;
  }
  else {
    *(uint *)(param_3 + 0xc) = *(int *)(param_3 + 8) - uVar10;
  }
LAB_0007855c:
  if (*(char *)(param_3 + 0x16) == '*') {
    *(undefined1 *)(param_3 + 0x17) = 0;
    *(byte *)(param_3 + 0x14) = *(byte *)(param_3 + 0x14) & 0xf9;
  }
  if (((*(int *)(param_3 + 8) == -1) || ((int)uVar10 < *(int *)(param_3 + 8))) &&
     (*(char *)(param_3 + 0x15) != 'c')) {
    *(uint *)(param_3 + 8) = uVar10;
  }
  iVar9 = FUN_00077fde((char *)(param_3 + 0x17),(uint)in_DS,-1);
  *(int *)(param_3 + 4) =
       *(int *)(param_3 + 4) - (iVar9 + *(int *)(param_3 + 8) + *(int *)(param_3 + 0xc));
  return param_1;
}

/* ---- FUN_000785b1 @ 0x000785b1  size=24 ---- */
void FUN_000785b1(byte *param_1)

{
  int iVar1;
  
  for (; *param_1 != 0; param_1 = param_1 + 1) {
    iVar1 = toupper((uint)*param_1);
    *param_1 = (byte)iVar1;
  }
  return;
}

/* ---- FUN_000785c9 @ 0x000785c9  size=81 ---- */
int * FUN_000785c9(uint *param_1,int *param_2)

{
  uint uVar1;
  uint uVar2;
  
  FUN_00085216();
  uVar1 = *param_1;
  FUN_000854e6(0x63df,uVar1,DAT_000ded44,param_2);
  uVar2 = FUN_0008576c(param_2);
  if (uVar2 != 0) {
    FUN_000854e6(0x63df,uVar1,DAT_000ded44 - DAT_000ded48,param_2);
  }
  return param_2;
}

/* ---- FUN_0007861a @ 0x0007861a  size=13 ---- */
void FUN_0007861a(uint *param_1)

{
  FUN_000785c9(param_1,(int *)&DAT_001176f0);
  return;
}

/* ---- FUN_00078627 @ 0x00078627  size=23 ---- */
int FUN_00078627(void)

{
  code *pcVar1;
  char cVar2;
  
  if (DAT_000dddcc != 0) {
    return 1;
  }
  pcVar1 = (code *)swi(0x21);
  cVar2 = (*pcVar1)();
  return (int)(short)cVar2;
}

/* ---- FUN_0007865f @ 0x0007865f  size=31 ---- */
char * FUN_0007865f(char *param_1)

{
  char cVar1;
  char *pcVar2;
  
  for (pcVar2 = param_1; cVar1 = *pcVar2, cVar1 != '\0'; pcVar2 = pcVar2 + 1) {
    if ((byte)(cVar1 + 0x9fU) < 0x1a) {
      *pcVar2 = cVar1 + -0x20;
    }
  }
  return param_1;
}

/* ---- FUN_00078740 @ 0x00078740  size=43 ---- */
void FUN_00078740(void)

{
  byte bVar1;
  short sVar2;
  
  sVar2 = (short)_DAT_00000063 + 6;
  do {
    bVar1 = in(sVar2);
  } while ((bVar1 & 8) != 0);
  do {
    bVar1 = in(sVar2);
  } while ((bVar1 & 8) == 0);
  return;
}

/* ---- FUN_00078770 @ 0x00078770  size=236 ---- */
void FUN_00078770(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  if (DAT_000dd870 != 0) {
    DAT_000dd878 = DAT_000dd878 + 0x14;
    iVar4 = 0;
    do {
      if ((*(int *)((int)&DAT_00117a1e + iVar4) != 0) &&
         (*(uint *)((int)&DAT_00117a18 + iVar4) < DAT_000dd878)) {
        uVar7 = (uint)(byte)(&DAT_00117a1d)[iVar4];
        uVar6 = (uint)(byte)(&DAT_00117a1c)[iVar4];
        *(uint *)((int)&DAT_00117a18 + iVar4) = DAT_000dd878 + *(int *)((int)&DAT_00117a1e + iVar4);
        uVar2 = *(undefined2 *)((int)&DAT_00117718 + uVar7 * 3);
        uVar1 = *(undefined1 *)((int)&DAT_00117718 + uVar7 * 3 + 2);
        if (uVar6 < uVar7) {
          iVar3 = uVar7 * 3;
          while ((int)(uVar6 * 3 + -3) < iVar3 + -3) {
            *(undefined2 *)((int)&DAT_00117718 + iVar3) =
                 *(undefined2 *)((int)&DAT_00117714 + iVar3 + 1);
            *(undefined1 *)((int)&DAT_00117718 + iVar3 + 2) =
                 *(undefined1 *)((int)&DAT_00117714 + iVar3 + 3);
            iVar3 = iVar3 + -3;
          }
        }
        else {
          iVar3 = uVar7 * 3;
          while (iVar3 + 3 < (int)(uVar6 * 3 + 3)) {
            *(undefined2 *)((int)&DAT_00117718 + iVar3) =
                 *(undefined2 *)((int)&DAT_00117718 + iVar3 + 3);
            *(undefined1 *)((int)&DAT_00117718 + iVar3 + 2) = (&DAT_0011771d)[iVar3];
            iVar3 = iVar3 + 3;
          }
        }
        *(undefined2 *)((int)&DAT_00117718 + uVar6 * 3) = uVar2;
        *(undefined1 *)((int)&DAT_00117718 + uVar6 * 3 + 2) = uVar1;
        uVar5 = uVar7;
        if (uVar6 < uVar7) {
          uVar5 = uVar6;
        }
        if (uVar6 <= uVar7) {
          uVar6 = uVar7;
        }
        set_palette_range((undefined1 *)((int)&DAT_00117718 + uVar5 * 3),uVar5,uVar6);
      }
      iVar4 = iVar4 + 0x10;
    } while (iVar4 != 0x40);
  }
  return;
}

/* ---- FUN_00078860 @ 0x00078860  size=37 ---- */
void FUN_00078860(void)

{
  AIL_stop_timer(DAT_000dd874);
  AIL_release_timer_handle(DAT_000dd874);
  return;
}

/* ---- FUN_00079404 @ 0x00079404  size=75 ---- */
void FUN_00079404(byte param_1)

{
  byte bVar1;
  char *pcVar2;
  char *pcVar3;
  
  while( true ) {
    pcVar2 = &DAT_000df91e;
    bVar1 = param_1;
    for (pcVar3 = &DAT_000df8f4; pcVar3 < &DAT_000df91e; pcVar3 = pcVar3 + 6) {
      if ((*pcVar3 != '\x02') && ((byte)pcVar3[1] <= bVar1)) {
        bVar1 = pcVar3[1];
        pcVar2 = pcVar3;
      }
    }
    if (pcVar2 == &DAT_000df91e) break;
    if (*(code **)(pcVar2 + 2) != (code *)0x0) {
      (**(code **)(pcVar2 + 2))();
    }
    *pcVar2 = '\x02';
  }
  return;
}

/* ---- FUN_0007944f @ 0x0007944f  size=79 ---- */
void FUN_0007944f(byte param_1,byte param_2)

{
  byte bVar1;
  char *pcVar2;
  char *pcVar3;
  
  while( true ) {
    pcVar2 = &DAT_000df92a;
    bVar1 = param_1;
    for (pcVar3 = &DAT_000df91e; pcVar3 < &DAT_000df92a; pcVar3 = pcVar3 + 6) {
      if ((*pcVar3 != '\x02') && (bVar1 <= (byte)pcVar3[1])) {
        bVar1 = pcVar3[1];
        pcVar2 = pcVar3;
      }
    }
    if (pcVar2 == &DAT_000df92a) break;
    if ((bVar1 <= param_2) && (*(code **)(pcVar2 + 2) != (code *)0x0)) {
      (**(code **)(pcVar2 + 2))();
    }
    *pcVar2 = '\x02';
  }
  return;
}

/* ---- FUN_0007949e @ 0x0007949e  size=1 ---- */
void FUN_0007949e(void)

{
  return;
}

/* ---- FUN_0007949f @ 0x0007949f  size=189 ---- */
void FUN_0007949f(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  uint *puVar7;
  uint *puVar8;
  int local_20;
  int local_1c;
  
  iVar3 = FUN_0007955c((char *)DAT_000dddb0,0,&local_20);
  iVar3 = iVar3 + 1;
  local_1c = iVar3 * 4;
  uVar5 = (local_20 - (int)DAT_000dddb0) + 1;
  puVar4 = FUN_0007ce99((undefined2 *)(local_1c + 4 + uVar5));
  iVar2 = local_1c;
  if (puVar4 == (uint *)0x0) {
    _DAT_000dc2c0 = 0;
    DAT_000dc2c4 = (undefined4 *)0x0;
  }
  else {
    DAT_000dc2c4 = (undefined4 *)((int)puVar4 + uVar5);
    puVar7 = DAT_000dddb0;
    puVar8 = puVar4;
    for (uVar6 = uVar5 >> 2; uVar6 != 0; uVar6 = uVar6 - 1) {
      *puVar8 = *puVar7;
      puVar7 = puVar7 + 1;
      puVar8 = puVar8 + 1;
    }
    for (uVar5 = uVar5 & 3; puVar1 = DAT_000dc2c4, uVar5 != 0; uVar5 = uVar5 - 1) {
      *(char *)puVar8 = (char)*puVar7;
      puVar7 = (uint *)((int)puVar7 + 1);
      puVar8 = (uint *)((int)puVar8 + 1);
    }
    *DAT_000dc2c4 = DAT_000dddb4;
    FUN_0007955c((char *)puVar4,(int)(puVar1 + 1),&local_20);
    _DAT_000dc2c0 = iVar3;
    *(undefined4 *)((int)DAT_000dc2c4 + iVar2) = 0;
  }
  DAT_001180dc = iVar3;
  DAT_001180e0 = DAT_000dc2c4;
  return;
}

/* ---- FUN_0007955c @ 0x0007955c  size=233 ---- */
int FUN_0007955c(char *param_1,int param_2,undefined4 *param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  char *local_18;
  
  iVar4 = 0;
  do {
    while( true ) {
      for (; (cVar1 = *param_1, cVar1 == ' ' || (cVar1 == '\t')); param_1 = param_1 + 1) {
      }
      pcVar3 = param_1;
      iVar5 = iVar4;
      if (cVar1 == '\0') goto LAB_00079635;
      pcVar6 = param_1;
      if (cVar1 == '\"') {
        local_18 = param_1 + 1;
        pcVar3 = local_18;
        pcVar6 = local_18;
        while ((cVar1 = *pcVar3, cVar1 != '\"' && (cVar1 != '\0'))) {
          pcVar2 = pcVar3;
          if ((cVar1 == '\\') && ((pcVar3[1] == '\"' || (pcVar3[1] == '\\')))) {
            pcVar2 = pcVar3 + 1;
          }
          pcVar3 = pcVar2 + 1;
          if (param_2 != 0) {
            *pcVar6 = *pcVar2;
            pcVar6 = pcVar6 + 1;
          }
        }
      }
      else {
        while (((cVar1 = *pcVar3, local_18 = param_1, cVar1 != '\0' && (cVar1 != ' ')) &&
               (cVar1 != '\t'))) {
          pcVar2 = pcVar3;
          if ((cVar1 == '\\') && (pcVar3[1] == '\"')) {
            pcVar2 = pcVar3 + 1;
          }
          pcVar3 = pcVar2 + 1;
          if (param_2 != 0) {
            *pcVar6 = *pcVar2;
            pcVar6 = pcVar6 + 1;
          }
        }
      }
      param_1 = pcVar3 + 1;
      iVar5 = iVar4 + 1;
      if (param_2 == 0) break;
      *(char **)(param_2 + iVar4 * 4) = local_18;
      if (*pcVar3 == '\0') {
        *pcVar6 = '\0';
        goto LAB_00079635;
      }
      *pcVar6 = '\0';
      iVar4 = iVar5;
    }
    iVar4 = iVar5;
  } while (*pcVar3 != '\0');
LAB_00079635:
  *param_3 = pcVar3;
  return iVar5;
}

/* ---- FUN_00079645 @ 0x00079645  size=59 ---- */
void FUN_00079645(undefined4 param_1,uint param_2)

{
  code *pcVar1;
  ushort uVar2;
  uint unaff_ECX;
  byte bVar3;
  
  bVar3 = false;
  pcVar1 = (code *)swi(0x21);
  uVar2 = (*pcVar1)(0x4300,param_1);
  if (((!(bool)bVar3) && (bVar3 = 0, (param_2 & 2) != 0)) && (bVar3 = 0, (unaff_ECX & 1) != 0)) {
    uVar2 = 0x600;
    bVar3 = 1;
  }
  FUN_0007c0df((uint)uVar2,-(uint)bVar3 >> 0x10);
  return;
}

/* ---- FUN_00079743 @ 0x00079743  size=340 ---- */
int FUN_00079743(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  uint uVar5;
  
  iVar2 = (int)(CONCAT44(param_1[4] >> 0x1f,param_1[4]) % 0xc);
  puVar3 = &DAT_000ae4c0;
  if (-0xb048160 < param_1[5]) {
    iVar4 = param_1[5] + param_1[4] / 0xc;
    for (; iVar2 < 0; iVar2 = iVar2 + 0xc) {
      iVar4 = iVar4 + -1;
    }
    if (-1 < iVar4) {
      iVar1 = FUN_00085624(iVar4 + 0x76c);
      if (iVar1 != 0) {
        puVar3 = &DAT_000ae4da;
      }
      iVar2 = param_1[3] + (int)*(short *)(puVar3 + iVar2 * 2) + iVar4 * 0x16d + (iVar4 + 3 >> 2);
      iVar1 = iVar2 + -1;
      if (iVar4 != 0) {
        iVar1 = iVar2 + -2;
      }
      for (uVar5 = *param_1 + (param_1[1] + param_1[2] * 0x3c) * 0x3c; (int)uVar5 < 0;
          uVar5 = uVar5 + 0x15180) {
        iVar1 = iVar1 + -1;
      }
      FUN_000854e6(iVar1,uVar5,0,param_1);
      FUN_00085216();
      iVar2 = uVar5 + DAT_000ded44;
      if (param_1[8] < 0) {
        FUN_0008576c(param_1);
      }
      if (0 < param_1[8]) {
        iVar2 = iVar2 - DAT_000ded48;
      }
      for (; iVar2 < 0; iVar2 = iVar2 + 0x15180) {
        iVar1 = iVar1 + -1;
      }
      if (0x63dd < iVar1) {
        if (iVar1 != 0x63de) {
          return iVar2 + (iVar1 + -0x63df) * 0x15180;
        }
        if ((0 < DAT_000ded44) && (-1 < iVar2 + -0x15180)) {
          return iVar2 + -0x15180;
        }
      }
    }
  }
  return -1;
}

/* ---- FUN_00079897 @ 0x00079897  size=17 ---- */
void FUN_00079897(undefined4 *param_1,uint param_2)

{
  FUN_0007c8ce(param_2,(int *)*param_1);
  param_1[4] = param_1[4] + 1;
  return;
}
