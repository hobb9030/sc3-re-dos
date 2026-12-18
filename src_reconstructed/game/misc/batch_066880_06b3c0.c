/* ==================================================================
 * src_reconstructed/game/misc/batch_066880_06b3c0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00066880@00066880, FUN_00066890@00066890, FUN_00066900@00066900, FUN_00066970@00066970, FUN_00066990@00066990, FUN_000669b0@000669b0, FUN_00066a30@00066a30, FUN_00066a5b@00066a5b, FUN_00066d58@00066d58, FUN_00066dd0@00066dd0, FUN_00066ed0@00066ed0, FUN_0006a7d2@0006a7d2, FUN_0006a9fc@0006a9fc, FUN_0006ab20@0006ab20, FUN_0006ac80@0006ac80, FUN_0006ac90@0006ac90, FUN_0006acf0@0006acf0, FUN_0006ad10@0006ad10, FUN_0006af60@0006af60, FUN_0006b2c0@0006b2c0, FUN_0006b2f0@0006b2f0, FUN_0006b310@0006b310, FUN_0006b350@0006b350, FUN_0006b370@0006b370, FUN_0006b3c0@0006b3c0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00066880 @ 0x00066880  size=9 ---- */
void __cdecl FUN_00066880(void *param_1,undefined4 param_2,undefined4 param_3)

{
  free(param_1);
  return;
}

/* ---- FUN_00066890 @ 0x00066890  size=107 ---- */
bool __cdecl FUN_00066890(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  REGS local_38;
  REGS local_1c;
  
  uVar2 = param_2;
  if (param_1 < param_2) {
    uVar2 = param_1;
  }
  if (param_2 < param_1) {
    param_2 = param_1;
  }
  uVar1 = (param_2 - uVar2) + 1;
  local_38.x.eax = 0x600;
  local_38.x.ebx = uVar2 >> 0x10;
  local_38.x.ecx = uVar2 & 0xffff;
  local_38.x.esi = uVar1 >> 0x10;
  local_38.x.edi = uVar1 & 0xffff;
  dos_int_call(0x31,&local_38,&local_1c);
  return local_1c.x.cflag == 0;
}

/* ---- FUN_00066900 @ 0x00066900  size=107 ---- */
bool __cdecl FUN_00066900(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  REGS local_38;
  REGS local_1c;
  
  uVar2 = param_2;
  if (param_1 < param_2) {
    uVar2 = param_1;
  }
  if (param_2 < param_1) {
    param_2 = param_1;
  }
  uVar1 = (param_2 - uVar2) + 1;
  local_38.x.eax = 0x601;
  local_38.x.ebx = uVar2 >> 0x10;
  local_38.x.ecx = uVar2 & 0xffff;
  local_38.x.esi = uVar1 >> 0x10;
  local_38.x.edi = uVar1 & 0xffff;
  dos_int_call(0x31,&local_38,&local_1c);
  return local_1c.x.cflag == 0;
}

/* ---- FUN_00066970 @ 0x00066970  size=21 ---- */
void __cdecl FUN_00066970(int param_1,int param_2)

{
  FUN_00066890(param_1,param_2 + param_1);
  return;
}

/* ---- FUN_00066990 @ 0x00066990  size=21 ---- */
void __cdecl FUN_00066990(int param_1,int param_2)

{
  FUN_00066900(param_1,param_2 + param_1);
  return;
}

/* ---- FUN_000669b0 @ 0x000669b0  size=125 ---- */
char * FUN_000669b0(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined4 in_stack_00000004;
  char *in_stack_00000008;
  
  uVar1 = FUN_00066a30(in_stack_00000004);
  if (uVar1 == 0xffffffff) {
    return (char *)0x0;
  }
  if (in_stack_00000008 == (char *)0x0) {
    in_stack_00000008 = (char *)(*(code *)PTR_FUN_000dc0f0)();
  }
  if (in_stack_00000008 == (char *)0x0) {
    return (char *)0x0;
  }
  iVar2 = open_handle(in_stack_00000004,(byte *)"rb");
  if (iVar2 == 0) {
    (*(code *)PTR_free_000dc0f4)(in_stack_00000008);
    return (char *)0x0;
  }
  uVar3 = read_handle(iVar2,in_stack_00000008,uVar1);
  if (uVar3 == uVar1) {
    close_handle(iVar2);
    return in_stack_00000008;
  }
  (*(code *)PTR_free_000dc0f4)(in_stack_00000008);
  return (char *)0x0;
}

/* ---- FUN_00066a30 @ 0x00066a30  size=43 ---- */
long __cdecl FUN_00066a30(undefined4 param_1)

{
  int handle;
  long lVar1;
  
  handle = open_handle(param_1,(byte *)"rb");
  if (handle == 0) {
    return -1;
  }
  lVar1 = filelength(handle);
  close_handle(handle);
  return lVar1;
}

/* ---- FUN_00066a5b @ 0x00066a5b  size=1 ---- */
void FUN_00066a5b(void)

{
  return;
}

/* ---- FUN_00066d58 @ 0x00066d58  size=9 ---- */
void FUN_00066d58(void)

{
  return;
}

/* ---- FUN_00066dd0 @ 0x00066dd0  size=77 ---- */
undefined1 * FUN_00066dd0(int param_1,char *param_2)

{
  char cVar1;
  char *pcVar2;
  
  if (*(&PTR_DAT_000dc2cc)[param_1] == '\0') {
    pcVar2 = &DAT_00115368;
    do {
      cVar1 = *param_2;
      *pcVar2 = cVar1;
      if (cVar1 == '\0') break;
      cVar1 = param_2[1];
      param_2 = param_2 + 2;
      pcVar2[1] = cVar1;
      pcVar2 = pcVar2 + 2;
    } while (cVar1 != '\0');
  }
  else {
    sprintf(&DAT_00115368,"%s\\%s",(&PTR_DAT_000dc2cc)[param_1],param_2);
  }
  return &DAT_00115368;
}

/* ---- FUN_00066ed0 @ 0x00066ed0  size=40 ---- */
uint FUN_00066ed0(int param_1)

{
  uint uVar1;
  ushort local_c [2];
  
  uVar1 = read_handle(param_1,(char *)local_c,2);
  if (uVar1 == 0) {
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = (uint)local_c[0];
  }
  return uVar1;
}

/* ---- FUN_0006a7d2 @ 0x0006a7d2  size=453 ---- */
undefined8 __cdecl FUN_0006a7d2(char *param_1,undefined4 param_2,uint param_3,...)

{
  code *pcVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  undefined4 in_ECX;
  uint uVar5;
  byte bVar6;
  byte in_stack_00000010;
  uint in_stack_00000014;
  byte local_20;
  uint uStack_1c;
  uint uStack_18;
  
  for (; *param_1 == ' '; param_1 = param_1 + 1) {
  }
  local_20 = (byte)param_2 & 0x83;
  bVar6 = 0;
  uVar5 = 0xffffffff;
  pcVar1 = (code *)swi(0x21);
  iVar3 = (*pcVar1)(CONCAT11(0x3d,local_20 | (byte)param_3));
  uStack_18 = (iVar3 << 1 | (uint)bVar6) >> 1;
  if ((bVar6 & 1) == 0) {
    uVar5 = uStack_18 & 0xffff;
  }
  if ((((param_3 & 3) == 0) || (uVar5 == 0xffffffff)) || (iVar3 = isatty(uVar5), iVar3 != 0))
  goto LAB_0006a893;
  if ((param_3 & 0x400) != 0) {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)(0x3e00,CONCAT11((byte)param_3,(char)param_1),uVar5);
    FUN_0007c0a9(7);
    uVar5 = 0xffffffff;
    goto LAB_0006a98e;
  }
  if ((param_3 & 0x40) == 0) {
LAB_0006a893:
    if (uVar5 != 0xffffffff) {
LAB_0006a921:
      uVar4 = FUN_0007c151(uVar5);
      uVar4 = uVar4 & 0xffffff3c;
      iVar3 = isatty(uVar5);
      if (iVar3 != 0) {
        uVar4 = uVar4 | 0x2000;
      }
      uStack_1c = uStack_1c & 0xffffff7f;
      if (uStack_1c == 2) {
        uVar4 = uVar4 | 3;
      }
      if (uStack_1c == 0) {
        uVar4 = uVar4 | 1;
      }
      if (uStack_1c == 1) {
        uVar4 = uVar4 | 2;
      }
      if ((param_3 & 0x10) != 0) {
        uVar4 = uVar4 | 0x80;
      }
      if ((param_3 & 0x300) == 0) {
        if (DAT_000dd865 == 0x200) goto LAB_0006a983;
      }
      else if ((param_3 & 0x200) != 0) {
LAB_0006a983:
        uVar4 = uVar4 | 0x40;
      }
      FUN_0007c1a6(uVar5,uVar4);
      goto LAB_0006a98e;
    }
    if (((param_3 & 0x20) != 0) && ((short)uStack_18 == 2)) {
      if (in_stack_00000014 == 0) {
        in_stack_00000014 = 0x180;
      }
      bVar6 = 0;
      pcVar1 = (code *)swi(0x21);
      iVar3 = (*pcVar1)(CONCAT22((short)((in_stack_00000014 ^ _DAT_000ddf28) >> 0x10),
                                 CONCAT11(0x3c,(char)(in_stack_00000014 ^ _DAT_000ddf28))),param_1);
      bVar2 = (bVar6 & 1) != 0;
      uVar5 = (iVar3 << 1 | (uint)bVar6) >> 1;
      uStack_18 = uVar5 | (uint)bVar2 << 0x1f;
      bVar6 = 0;
      if (!bVar2) {
        pcVar1 = (code *)swi(0x21);
        iVar3 = (*pcVar1)(CONCAT22((short)(uStack_18 >> 0x10),CONCAT11(0x3e,(char)uVar5)),param_1,
                          uStack_18);
        bVar2 = (bVar6 & 1) != 0;
        uStack_18 = (iVar3 << 1 | (uint)bVar6) >> 1 | (uint)bVar2 << 0x1f;
        if (!bVar2) {
          bVar6 = 0;
          pcVar1 = (code *)swi(0x21);
          iVar3 = (*pcVar1)(CONCAT22((short)(uStack_18 >> 0x10),
                                     CONCAT11(0x3d,(byte)uStack_1c | in_stack_00000010)),param_1);
          uStack_18 = (iVar3 << 1 | (uint)bVar6) >> 1;
          if ((bVar6 & 1) == 0) {
            uVar5 = uStack_18 & 0xffff;
            goto LAB_0006a921;
          }
        }
      }
    }
  }
  else {
    bVar6 = 0;
    pcVar1 = (code *)swi(0x21);
    iVar3 = (*pcVar1)(0x4000,&stack0xffffffec,uVar5);
    bVar2 = (bVar6 & 1) != 0;
    uVar4 = (iVar3 << 1 | (uint)bVar6) >> 1;
    uStack_18 = uVar4 | (uint)bVar2 << 0x1f;
    if (!bVar2) goto LAB_0006a893;
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)(CONCAT22((short)(uStack_18 >> 0x10),CONCAT11(0x3e,(char)uVar4)),&stack0xffffffec,uVar5
             );
  }
  uVar5 = __set_errno_dos(uStack_18 & 0xffff);
LAB_0006a98e:
  return CONCAT44(in_ECX,uVar5);
}

/* ---- FUN_0006a9fc @ 0x0006a9fc  size=55 ---- */
void FUN_0006a9fc(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  code *pcVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = DAT_001157b8;
  DAT_001157b8 = 0x20;
  iVar2 = iVar3 << 2;
  while (iVar2 != 0) {
    pcVar1 = *(code **)(&DAT_00115734 + iVar2);
    iVar2 = iVar2 + -4;
    iVar3 = iVar3 + -1;
    (*pcVar1)(pcVar1,iVar2,iVar3,param_4,pcVar1,param_2,param_3);
  }
  return;
}

/* ---- FUN_0006ab20 @ 0x0006ab20  size=143 ---- */
void FUN_0006ab20(int param_1,size_t param_2)

{
  int iVar1;
  char *buf;
  
  if (*(int *)(&DAT_000dc55c + param_1 * 4) != 0) {
    if (*(void **)(&DAT_000dc5ac + param_1 * 4) != (void *)0x0) {
      free(*(void **)(&DAT_000dc5ac + param_1 * 4));
    }
    iVar1 = param_1 * 4;
    buf = (char *)FUN_0006bb60(param_2);
    *(char **)(&DAT_000dc5ac + iVar1) = buf;
    if (buf == (char *)0x0) {
      setvbuf(*(FILE **)(&DAT_000dc55c + iVar1),&DAT_001157bc + param_1 * 0x10,0x100,0x10);
      return;
    }
    setvbuf(*(FILE **)(&DAT_000dc55c + iVar1),buf,0x100,param_2);
    FUN_0006b370(*(int *)(&DAT_000dc5ac + iVar1),4);
  }
  return;
}

/* ---- FUN_0006ac80 @ 0x0006ac80  size=12 ---- */
void FUN_0006ac80(uint param_1,int param_2)

{
  FUN_0007c8ce(param_1,*(int **)(&DAT_000dc55c + param_2 * 4));
  return;
}

/* ---- FUN_0006ac90 @ 0x0006ac90  size=12 ---- */
void FUN_0006ac90(int param_1)

{
  FUN_0007c5a1(*(undefined4 **)(&DAT_000dc55c + param_1 * 4));
  return;
}

/* ---- FUN_0006acf0 @ 0x0006acf0  size=23 ---- */
void FUN_0006acf0(void)

{
  FUN_0007cd6c(DAT_000dc6a0);
  FUN_00075d20(DAT_000dc6ac);
  return;
}

/* ---- FUN_0006ad10 @ 0x0006ad10  size=590 ---- */
void FUN_0006ad10(void)

{
  byte *pbVar1;
  int iVar2;
  int extraout_EDX;
  int extraout_EDX_00;
  undefined *local_18;
  uint local_14;
  uint local_10;
  
  pbVar1 = FUN_0007cdca((byte *)0xac588);
  if (pbVar1 != (byte *)0x0) {
    iVar2 = FUN_0007ce78(pbVar1,"%u %u",&local_14,&local_10);
    if (0 < iVar2) {
      if (local_14 < 0x400) {
        local_14 = 0x400;
      }
      else if (0x8000 < local_14) {
        local_14 = 0x8000;
      }
      DAT_000dc67c = local_14 << 10;
      printf("prot_max_alloc = %u\n",DAT_000dc67c);
      if (1 < extraout_EDX) {
        if (0x800 < local_10) {
          local_10 = 0x800;
        }
        DAT_000dc680 = local_10 << 10;
        printf("prot_min_leave = %u\n",DAT_000dc680);
      }
    }
  }
  pbVar1 = FUN_0007cdca((byte *)"LECREALALLOC");
  if (pbVar1 != (byte *)0x0) {
    iVar2 = FUN_0007ce78(pbVar1,"%u %u",&local_14,&local_10);
    if (0 < iVar2) {
      if (0x280 < local_14) {
        local_14 = 0x280;
      }
      DAT_000dc684 = local_14 << 10;
      printf("real_max_alloc = %u\n",DAT_000dc684);
      if (1 < extraout_EDX_00) {
        if (0x200 < local_10) {
          local_10 = 0x200;
        }
        DAT_000dc688 = local_10 << 10;
        printf("real_min_leave = %u\n",DAT_000dc688);
      }
    }
  }
  pbVar1 = FUN_0007cdca((byte *)0xac610);
  if (pbVar1 != (byte *)0x0) {
    iVar2 = FUN_0007ce78(pbVar1,"%u",&local_18);
    if (0 < iVar2) {
      if (local_18 < &UNK_00010001) {
        if (local_18 < (undefined *)0x10) {
          local_18 = (undefined *)0x10;
        }
      }
      else {
        local_18 = (undefined *)0x10000;
      }
      DAT_000dc68c = local_18;
      printf("failed_adjust = %u\n",local_18);
    }
  }
  pbVar1 = FUN_0007cdca((byte *)"LECTABLESIZE");
  if (pbVar1 != (byte *)0x0) {
    iVar2 = FUN_0007ce78(pbVar1,"%u",&local_18);
    if (0 < iVar2) {
      if (local_18 < (undefined *)0x1001) {
        if (local_18 < (undefined *)0x800) {
          local_18 = (undefined *)0x800;
        }
      }
      else {
        local_18 = (undefined *)0x1000;
      }
      DAT_000dc690 = local_18;
      printf("master_table_size = %u\n",local_18);
    }
  }
  pbVar1 = FUN_0007cdca((byte *)"LECMAXHANDLE");
  if (pbVar1 != (byte *)0x0) {
    iVar2 = FUN_0007ce78(pbVar1,"%u",&local_18);
    if (0 < iVar2) {
      if (local_18 < (undefined *)0xc01) {
        if (local_18 < (undefined *)0x600) {
          local_18 = (undefined *)0x600;
        }
      }
      else {
        local_18 = (undefined *)0xc00;
      }
      DAT_000dc694 = local_18;
      printf("max_handles = %u\n",local_18);
    }
  }
  return;
}

/* ---- FUN_0006af60 @ 0x0006af60  size=851 ---- */
void FUN_0006af60(void)

{
  undefined4 *s;
  undefined4 *extraout_ECX;
  int iVar1;
  undefined2 *puVar2;
  uint uVar3;
  
  if (DAT_000dc6a0 != (uint *)0x0) {
    return;
  }
  FUN_0006ad10();
  DAT_000dc69c = (undefined2 *)FUN_00075da0();
  if (DAT_000dc680 < DAT_000dc69c) {
    DAT_000dc69c = (undefined2 *)((int)DAT_000dc69c - (int)DAT_000dc680);
  }
  if (DAT_000dc67c < DAT_000dc69c) {
    DAT_000dc69c = DAT_000dc67c;
  }
  puVar2 = (undefined2 *)((uint)DAT_000dc69c >> 1);
  while ((DAT_000dc6a0 = FUN_0007ce99(DAT_000dc69c), DAT_000dc6a0 == (uint *)0x0 &&
         (puVar2 <= DAT_000dc69c))) {
    DAT_000dc69c = (undefined2 *)((int)DAT_000dc69c - DAT_000dc68c);
    DAT_000dc6a0 = (uint *)0x0;
  }
  if (DAT_000dc6a0 == (uint *)0x0) {
    printf(
          "\nExtended/Expanded Memory allocation error.  Check the trouble-shooting\nsection of your manual for more information.\n"
          );
    exit_game(0x10);
  }
  iVar1 = 0;
  if (((uint)DAT_000dc6a0 & 0xf) != 0) {
    iVar1 = 0x10 - ((uint)DAT_000dc6a0 & 0xf);
  }
  s = (undefined4 *)((int)DAT_000dc6a0 + iVar1);
  DAT_000dc69c = (undefined2 *)((int)DAT_000dc69c - iVar1 & 0x7ffffff0);
  DAT_000dc6b0 = s;
  memset(s,0,DAT_000dc690 << 4);
  *DAT_000dc6b0 = 0;
  *(undefined2 *)(DAT_000dc6b0 + 1) = 0xffff;
  *(undefined4 *)((int)DAT_000dc6b0 + 6) = 0;
  *(undefined1 *)((int)DAT_000dc6b0 + 10) = 0x10;
  *(undefined1 *)((int)DAT_000dc6b0 + 0xb) = 1;
  DAT_000dc6b0[4] = (int)DAT_000dc69c + (int)s;
  *(undefined2 *)(DAT_000dc6b0 + 5) = 0xffff;
  *(undefined4 *)((int)DAT_000dc6b0 + 0x16) = 0;
  *(undefined1 *)((int)DAT_000dc6b0 + 0x1a) = 0x10;
  *(undefined1 *)((int)DAT_000dc6b0 + 0x1b) = 1;
  DAT_000dc6b4 = 1;
  iVar1 = FUN_0006b3c0((uint)s,DAT_000dc690 << 4);
  *(undefined1 *)(iVar1 + 0xb) = 2;
  DAT_000dc6a4 = FUN_00075d60();
  if (DAT_000dc688 < DAT_000dc6a4) {
    DAT_000dc6a4 = DAT_000dc6a4 - DAT_000dc688;
  }
  if (DAT_000dc684 < DAT_000dc6a4) {
    DAT_000dc6a4 = DAT_000dc684;
  }
  uVar3 = DAT_000dc6a4 >> 1;
  while ((DAT_000dc6a8 = FUN_00075cd0(DAT_000dc6a4,&DAT_000dc6ac), DAT_000dc6ac == 0 &&
         (uVar3 <= DAT_000dc6a4))) {
    DAT_000dc6a4 = DAT_000dc6a4 - DAT_000dc68c;
  }
  if (DAT_000dc6ac == 0) {
    printf(
          "Conventional Memory allocation error.  Check the trouble-shooting section\nof your manual for more information.\n"
          );
    exit_game(0x10);
    s = extraout_ECX;
  }
  iVar1 = DAT_000dc6a8;
  *(int *)((int)DAT_000dc6b0 + 6) = DAT_000dc6a8;
  iVar1 = FUN_0006b3c0(iVar1 + DAT_000dc6a4,(int)s - (iVar1 + DAT_000dc6a4));
  *(undefined1 *)(iVar1 + 0xb) = 1;
  DAT_000dc6b8 = malloc(DAT_000dc694 * 4);
  FUN_0006b370((int)DAT_000dc6b8,2);
  memset(DAT_000dc6b8,0,DAT_000dc694 * 4);
  memset(&DAT_00115900,0,0x80);
  DAT_000dc6bc = 0x16;
  if (DAT_000dc69c < 0xffc00) {
    fprintf((FILE *)&DAT_000dd690,
            "\nERROR: You need at least another %d bytes of Extended or Expanded Memory.\nCheck the Troubleshooting section of your manual for more information.\nPress any key to exit.\n"
            ,0xffc00 - (int)DAT_000dc69c);
    iVar1 = getch();
    if (iVar1 == 0x1b) goto LAB_0006b245;
  }
  else {
    if (0x1ffbff < DAT_000dc69c) goto LAB_0006b245;
    fprintf((FILE *)&DAT_000dd690,
            "\nYour system is %d bytes low on available Extended or Expanded\nMemory.  You should be able to complete the game, but you may miss some\nof the animations or sound.  Check the Troubleshooting section of your\nmanual for more information.  Press any key to continue, or <Esc> to abort.\n"
            ,0x1ffc00 - (int)DAT_000dc69c);
    iVar1 = getch();
    if (iVar1 != 0x1b) goto LAB_0006b245;
  }
  exit_game(0x10);
LAB_0006b245:
  if (DAT_000dc6a4 < 0x3fc00) {
    fprintf((FILE *)&DAT_000dd690,
            "\nERROR: You need at least another %d bytes of Conventional Memory.\nCheck the Troubleshooting section of your manual for more information.\nPress any key to exit.\n"
            ,0x3fc00 - DAT_000dc6a4);
    iVar1 = getch();
    if (iVar1 != 0x1b) {
      exit_game(0x10);
    }
  }
  atexit(FUN_0006acf0);
  return;
}

/* ---- FUN_0006b2c0 @ 0x0006b2c0  size=45 ---- */
int FUN_0006b2c0(undefined4 param_1,undefined *param_2)

{
  int iVar1;
  
  iVar1 = DAT_000dc6bc;
  if (0x1f < DAT_000dc6bc) {
    return 0;
  }
  (&PTR_s_<UNKNOWN>_000dc5fc)[DAT_000dc6bc] = param_2;
  DAT_000dc6bc = DAT_000dc6bc + 1;
  FUN_0006b2f0(iVar1,param_1);
  return iVar1;
}

/* ---- FUN_0006b2f0 @ 0x0006b2f0  size=21 ---- */
void FUN_0006b2f0(int param_1,undefined4 param_2)

{
  if ((2 < param_1) && (param_1 < DAT_000dc6bc)) {
    *(undefined4 *)(&DAT_00115900 + param_1 * 4) = param_2;
  }
  return;
}

/* ---- FUN_0006b310 @ 0x0006b310  size=59 ---- */
void FUN_0006b310(int *param_1,int param_2)

{
  int *piVar1;
  
  piVar1 = FUN_0006b780(*param_1);
  if ((piVar1 != (int *)0x0) && ((*(byte *)((int)piVar1 + 10) & 0x80) != 0)) {
    if (param_2 == 0) {
      *(byte *)((int)piVar1 + 10) = *(byte *)((int)piVar1 + 10) & 0xdf;
    }
    else if (*(int *)(&DAT_00115900 + param_2 * 4) != 0) {
      *(byte *)((int)piVar1 + 10) = *(byte *)((int)piVar1 + 10) | 0x20;
    }
    *(char *)((int)piVar1 + 0xb) = (char)param_2;
  }
  return;
}

/* ---- FUN_0006b350 @ 0x0006b350  size=18 ---- */
undefined1 FUN_0006b350(int param_1)

{
  undefined1 uVar1;
  int *piVar2;
  
  piVar2 = FUN_0006b780(param_1);
  uVar1 = 0;
  if (piVar2 != (int *)0x0) {
    uVar1 = *(undefined1 *)((int)piVar2 + 0xb);
  }
  return uVar1;
}

/* ---- FUN_0006b370 @ 0x0006b370  size=68 ---- */
void FUN_0006b370(int param_1,int param_2)

{
  byte bVar1;
  int *piVar2;
  
  piVar2 = FUN_0006b780(param_1);
  if ((piVar2 != (int *)0x0) && ((*(byte *)((int)piVar2 + 10) & 0x80) == 0)) {
    bVar1 = *(byte *)((int)piVar2 + 10);
    *(byte *)((int)piVar2 + 10) = bVar1 & 0xef;
    if (param_2 == 0) {
      *(byte *)((int)piVar2 + 10) = bVar1 & 0xcf;
    }
    else if (*(int *)(&DAT_00115900 + param_2 * 4) != 0) {
      *(byte *)((int)piVar2 + 10) = *(byte *)((int)piVar2 + 10) | 0x20;
    }
    *(char *)((int)piVar2 + 0xb) = (char)param_2;
  }
  return;
}

/* ---- FUN_0006b3c0 @ 0x0006b3c0  size=187 ---- */
int FUN_0006b3c0(uint param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 1;
  if (1 < DAT_000dc6b4) {
    iVar1 = 0x10;
    do {
      if (param_1 <= *(uint *)(DAT_000dc6b0 + iVar1)) break;
      iVar1 = iVar1 + 0x10;
      iVar2 = iVar2 + 1;
    } while (iVar1 < DAT_000dc6b4 << 4);
  }
  iVar1 = iVar2 * 0x10;
  memmove((void *)(DAT_000dc6b0 + iVar1 + 0x10),(void *)(DAT_000dc6b0 + iVar1),
          (DAT_000dc6b4 - iVar2) * 0x10 + 0x10);
  DAT_000dc6b4 = DAT_000dc6b4 + 1;
  memset((void *)(DAT_000dc6b0 + iVar1),0,0x10);
  *(uint *)(iVar1 + DAT_000dc6b0) = param_1;
  *(undefined2 *)(iVar1 + 4 + DAT_000dc6b0) = 0xffff;
  *(undefined4 *)(iVar1 + 6 + DAT_000dc6b0) = param_2;
  *(undefined1 *)(iVar1 + 10 + DAT_000dc6b0) = 0x10;
  *(undefined1 *)(iVar1 + 0xb + DAT_000dc6b0) = 0;
  return DAT_000dc6b0 + iVar1;
}
