/* ==================================================================
 * src_reconstructed/game/misc/batch_061c70_066840.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00061c70@00061c70, FUN_00061cc0@00061cc0, FUN_00061ef0@00061ef0, FUN_00061f80@00061f80, FUN_000622e0@000622e0, FUN_00062330@00062330, FUN_00062370@00062370, FUN_00062380@00062380, FUN_00062390@00062390, FUN_000623b0@000623b0, FUN_000623d0@000623d0, FUN_00062630@00062630, FUN_000626d0@000626d0, FUN_00062700@00062700, FUN_00062720@00062720, FUN_00062760@00062760, FUN_000628a0@000628a0, FUN_00062960@00062960, FUN_00062a70@00062a70, FUN_00062b30@00062b30, FUN_00062b90@00062b90, FUN_000667b0@000667b0, FUN_000667e0@000667e0, FUN_00066810@00066810, FUN_00066840@00066840
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00061c70 @ 0x00061c70  size=78 ---- */
void FUN_00061c70(undefined4 param_1,undefined4 param_2)

{
  undefined4 unaff_ECX;
  undefined2 uVar1;
  undefined4 unaff_EBX;
  
  if ((DAT_000dbcf6 == 0) && (DAT_000dbcfa == 0)) {
    uVar1 = (undefined2)((uint)unaff_ECX >> 0x10);
    _dos_setvect(0x1b,param_2,DAT_000dbcea,CONCAT22(uVar1,DAT_000dbcee));
    _dos_setvect(0x23,param_2,DAT_000dbcf0,CONCAT22(uVar1,DAT_000dbcf4));
    return;
  }
  FUN_00062330(param_1,param_2,unaff_EBX);
  return;
}

/* ---- FUN_00061cc0 @ 0x00061cc0  size=123 ---- */
void FUN_00061cc0(void)

{
  int iVar1;
  ushort in_CS;
  
  iVar1 = ini_get_fallback((byte *)"NORMAL",0,(char *)0x0,0);
  if (iVar1 == -1) {
    FUN_000622e0(0xffffffff);
  }
  else {
    DAT_000dbcea = FUN_00075dee(0x1b,0,FUN_00061c50);
    DAT_000dbcee = 0;
    _dos_setvect(0x1b,0,FUN_00061c50,(uint)in_CS);
    DAT_000dbcf0 = FUN_00075dee(0x23,0,FUN_00061c50);
    DAT_000dbcf4 = 0;
    _dos_setvect(0x23,0,FUN_00061c50,(uint)in_CS);
  }
  atexit(FUN_00061c70);
  return;
}

/* ---- FUN_00061ef0 @ 0x00061ef0  size=71 ---- */
void FUN_00061ef0(void)

{
  uint uVar1;
  
  if ((DAT_000dbcf6 == 0) && (DAT_000dbcfa == 0)) {
    do {
      uVar1 = poll_input_event();
    } while (uVar1 != 0);
    return;
  }
  DAT_000dbce4 = 0;
  DAT_000dbcfe = 0;
  DAT_000dbd00 = 0;
  DAT_000dbd04 = 0;
  DAT_000dbd02 = 0;
  return;
}

/* ---- FUN_00061f80 @ 0x00061f80  size=853 ---- */
undefined4 FUN_00061f80(undefined4 param_1)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  short sVar4;
  
  FUN_00066d58();
  bVar1 = in(0x60);
  bVar2 = in(0x61);
  out(0x61,bVar2 | 0x80);
  out(0x61,bVar2);
  if ((bVar1 == 0xe0) || (bVar1 == 0xe1)) {
    DAT_000dbcfd = '\x01';
    goto LAB_000622c5;
  }
  if (bVar1 == DAT_000dbcfc) goto LAB_000622c5;
  sVar4 = 0;
  DAT_000dbcfc = bVar1;
  if ((bVar1 & 0x80) == 0) {
    DAT_000dbd04 = 0;
    DAT_000dbd02 = bVar1;
    if (DAT_000dbd08 == 0) {
      DAT_000dbd08 = get_ticks();
    }
    bVar1 = DAT_000dbcfc;
    (&DAT_000dbd0c)[DAT_000dbcfc] = 1;
    if (bVar1 < 0x38) {
      if (bVar1 < 0x2a) {
        if (bVar1 != 0x1d) goto LAB_0006214e;
        DAT_000dbd90 = '\x01';
      }
      else if ((bVar1 < 0x2b) || (bVar1 == 0x36)) {
        DAT_000dbd8f = '\x01';
      }
      else {
LAB_0006214e:
        DAT_000dbd04 = *(short *)(&DAT_000dbd92 + (uint)DAT_000dbcfc * 2);
        if (((DAT_000dbcfd == '\0') || (DAT_000dbd36 == '\0')) || (DAT_000dbcfc != 0x37)) {
          if (DAT_000dbd90 == '\0') {
            if (DAT_000dbd91 == '\0') {
              sVar4 = DAT_000dbd04;
              if ((DAT_000dbd04 < 0x61) || (0x7a < DAT_000dbd04)) {
                if ((DAT_000dbcfc < 0x47) || (0x53 < DAT_000dbcfc)) {
                  if (DAT_000dbcfc < 0x59) {
joined_r0x0006226c:
                    if ((DAT_000dbcfd == '\0') && (DAT_000dbd8f != '\0')) goto LAB_00062277;
                  }
                }
                else if (DAT_000dbcfd == '\0') {
                  DAT_000dbcfd = DAT_000dbd8d;
                  if ((DAT_000dbd8d == '\0') || (DAT_000dbd8f != '\0')) goto joined_r0x0006226c;
LAB_00062277:
                  DAT_000dbd04 = *(short *)(&DAT_000dbe94 + (uint)DAT_000dbcfc * 2);
                  sVar4 = DAT_000dbd04;
                }
              }
              else if (((DAT_000dbd8c != '\0') && (DAT_000dbd8f == '\0')) ||
                      ((DAT_000dbd8c == '\0' && (DAT_000dbd8f != '\0')))) {
                DAT_000dbd04 = *(short *)(&DAT_000dbe94 + (uint)DAT_000dbcfc * 2);
                sVar4 = DAT_000dbd04;
              }
            }
            else {
              DAT_000dbd04 = *(short *)(&DAT_000dbff8 + (uint)DAT_000dbcfc * 2);
              sVar4 = DAT_000dbd04;
            }
          }
          else {
            DAT_000dbd04 = *(short *)(&DAT_000dbf46 + (uint)DAT_000dbcfc * 2);
            sVar4 = DAT_000dbd04;
          }
        }
        else {
          DAT_000dbd02 = 0x7f;
          DAT_000dbd04 = 0x1ff;
          sVar4 = DAT_000dbd04;
        }
      }
    }
    else if (bVar1 < 0x39) {
      DAT_000dbd91 = '\x01';
    }
    else if (bVar1 < 0x45) {
      if (bVar1 != 0x3a) goto LAB_0006214e;
      DAT_000dbd8c = DAT_000dbd8c == '\0';
    }
    else if (bVar1 < 0x46) {
      if (DAT_000dbd90 == '\0') {
        DAT_000dbd8d = DAT_000dbd8d == '\0';
      }
      else {
        DAT_000dbd02 = 0x7e;
        DAT_000dbd04 = 0x1fe;
        sVar4 = 0x1fe;
      }
    }
    else {
      if (bVar1 != 0x46) goto LAB_0006214e;
      DAT_000dbd8e = DAT_000dbd8e == '\0';
    }
  }
  else {
    uVar3 = bVar1 & 0xffffff7f;
    DAT_000dbd08 = 0;
    (&DAT_000dbd0c)[uVar3] = 0;
    if (uVar3 < 0x2a) {
      if (uVar3 == 0x1d) {
        DAT_000dbd90 = '\0';
      }
    }
    else if (uVar3 < 0x2b) {
LAB_00062024:
      if ((DAT_000dbd36 != '\0') || (DAT_000dbd8f = '\0', DAT_000dbd42 != '\0')) {
        DAT_000dbd8f = '\x01';
      }
    }
    else if (0x35 < uVar3) {
      if (uVar3 < 0x37) goto LAB_00062024;
      if (uVar3 == 0x38) {
        DAT_000dbd91 = '\0';
      }
    }
  }
  if (sVar4 != 0) {
    *(short *)(&DAT_00114f70 + (short)DAT_000dbcfe * 2) = sVar4;
    DAT_000dbcfe = DAT_000dbcfe + 1;
    if (0xf < DAT_000dbcfe) {
      DAT_000dbcfe = 0;
    }
  }
  DAT_000dbcfd = '\0';
LAB_000622c5:
  out(0x20,0x20);
  return param_1;
}

/* ---- FUN_000622e0 @ 0x000622e0  size=65 ---- */
void FUN_000622e0(undefined4 param_1)

{
  undefined4 unaff_EDX;
  ushort in_CS;
  
  if ((DAT_000dbcf6 == 0) && (DAT_000dbcfa == 0)) {
    DAT_000dbcf6 = FUN_00075dee(9,unaff_EDX,FUN_00061f80);
    DAT_000dbcfa = (short)unaff_EDX;
    _dos_setvect(9,unaff_EDX,FUN_00061f80,(uint)in_CS);
  }
  return;
}

/* ---- FUN_00062330 @ 0x00062330  size=64 ---- */
void FUN_00062330(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 unaff_ECX;
  
  if ((DAT_000dbcf6 != 0) || (DAT_000dbcfa != 0)) {
    _dos_setvect(9,param_2,DAT_000dbcf6,CONCAT22((short)((uint)unaff_ECX >> 0x10),DAT_000dbcfa));
    DAT_000dbcfa = 0;
    DAT_000dbcf6 = 0;
  }
  return;
}

/* ---- FUN_00062370 @ 0x00062370  size=8 ---- */
undefined1 FUN_00062370(void)

{
  return DAT_000dbd02;
}

/* ---- FUN_00062380 @ 0x00062380  size=8 ---- */
int FUN_00062380(void)

{
  return (int)DAT_000dbd04;
}

/* ---- FUN_00062390 @ 0x00062390  size=26 ---- */
undefined1 FUN_00062390(uint param_1)

{
  if ((0 < (int)param_1) && (param_1 < 0x80)) {
    return (&DAT_000dbd0c)[param_1];
  }
  return 0;
}

/* ---- FUN_000623b0 @ 0x000623b0  size=22 ---- */
bool FUN_000623b0(void)

{
  return DAT_000dbcfe != DAT_000dbd00;
}

/* ---- FUN_000623d0 @ 0x000623d0  size=151 ---- */
int FUN_000623d0(void)

{
  short sVar1;
  bool bVar2;
  undefined3 extraout_var;
  int iVar3;
  
  do {
    do {
      bVar2 = FUN_000623b0();
    } while (CONCAT31(extraout_var,bVar2) == 0);
    if (DAT_000dbcfc != DAT_000dc0b0) break;
    iVar3 = get_ticks();
  } while (iVar3 < DAT_000dc0ac);
  iVar3 = (int)(short)DAT_000dbd00;
  DAT_000dbd00 = DAT_000dbd00 + 1;
  sVar1 = *(short *)(&DAT_00114f70 + iVar3 * 2);
  if (0xf < DAT_000dbd00) {
    DAT_000dbd00 = 0;
  }
  DAT_000dc0b0 = DAT_000dbcfc;
  iVar3 = get_ticks();
  if (iVar3 - DAT_000dbd08 < 0xfa) {
    DAT_000dc0ac = DAT_000dbd08 + 0xfa;
  }
  else {
    iVar3 = get_ticks();
    DAT_000dc0ac = iVar3 + 0x1f;
  }
  DAT_000dbcfc = 0;
  return (int)sVar1;
}

/* ---- FUN_00062630 @ 0x00062630  size=148 ---- */
void FUN_00062630(char *param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  byte *pbVar4;
  char local_40 [32];
  char local_20 [12];
  
  builtin_strncpy(local_20,"LEGEND.INI",0xb);
  if ((param_1 != (char *)0x0) && (*param_1 != '\0')) {
    iVar2 = open_handle(local_20,(byte *)"wb");
    if (iVar2 == 0) {
      sprintf(local_40,"%s%s",param_1,local_20);
      iVar2 = open_handle(local_40,(byte *)"wb");
      if (iVar2 == 0) {
        return;
      }
    }
    uVar3 = 0xffffffff;
    pbVar4 = ini_text;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      bVar1 = *pbVar4;
      pbVar4 = pbVar4 + 1;
    } while (bVar1 != 0);
    ini_text_size = ~uVar3 - 1;
    write_handle(iVar2,ini_text,ini_text_size);
    close_handle(iVar2);
  }
  return;
}

/* ---- FUN_000626d0 @ 0x000626d0  size=41 ---- */
undefined4 FUN_000626d0(int param_1,char *param_2)

{
  char cVar1;
  
  cVar1 = *param_2;
  while( true ) {
    if (cVar1 == '\0') {
      return 0;
    }
    if ((param_1 == 0) || ((char)param_1 == *param_2)) break;
    cVar1 = param_2[1];
    param_2 = param_2 + 1;
  }
  return 1;
}

/* ---- FUN_00062700 @ 0x00062700  size=29 ---- */
undefined4 FUN_00062700(char *param_1)

{
  int iVar1;
  
  if ((param_1 != (char *)0x0) && (iVar1 = FUN_000626d0((int)*param_1,"\n\r"), iVar1 == 0)) {
    return 0;
  }
  return 1;
}

/* ---- FUN_00062720 @ 0x00062720  size=64 ---- */
char * FUN_00062720(char *param_1,char *param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  
  bVar1 = false;
  iVar3 = 0;
  pcVar4 = param_2;
  while( true ) {
    iVar2 = FUN_00062700(pcVar4);
    if (iVar2 != 0) break;
    iVar2 = FUN_000626d0((int)*pcVar4,param_1);
    if (iVar2 == 0) {
      if (bVar1) break;
    }
    else {
      bVar1 = true;
    }
    pcVar4 = pcVar4 + 1;
    iVar3 = iVar3 + 1;
  }
  return param_2 + iVar3;
}

/* ---- FUN_00062760 @ 0x00062760  size=58 ---- */
void FUN_00062760(char *param_1,int param_2,char *param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  
  iVar3 = 0;
  pcVar4 = param_1;
  if (0 < param_2) {
    do {
      iVar2 = FUN_000626d0((int)*param_3,"\t =\n\r");
      if (iVar2 != 0) break;
      iVar3 = iVar3 + 1;
      cVar1 = *param_3;
      param_3 = param_3 + 1;
      *pcVar4 = cVar1;
      pcVar4 = pcVar4 + 1;
    } while (iVar3 < param_2);
  }
  param_1[iVar3] = '\0';
  return;
}

/* ---- FUN_000628a0 @ 0x000628a0  size=180 ---- */
void FUN_000628a0(byte *param_1)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  char *pcVar5;
  char *dst;
  
  if ((param_1 != (byte *)0x0) && (*param_1 != 0)) {
    iVar2 = ini_get_fallback(param_1,1,(char *)0x0,0);
    if (-1 < iVar2) {
      pcVar3 = strstr(ini_text,(char *)param_1);
      dst = pcVar3;
      if (pcVar3 != ini_text) {
        do {
          iVar2 = FUN_00062700(dst + -1);
          if (iVar2 != 0) break;
          dst = dst + -1;
        } while (dst != ini_text);
      }
      do {
        pcVar5 = pcVar3;
        iVar2 = FUN_00062700(pcVar5);
        pcVar3 = pcVar5 + 1;
      } while (iVar2 == 0);
      pcVar5 = pcVar5 + 2;
      ini_text_size = ini_text_size - ((int)pcVar5 - (int)dst);
      uVar4 = 0xffffffff;
      pcVar3 = pcVar5;
      do {
        if (uVar4 == 0) break;
        uVar4 = uVar4 - 1;
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '\0');
      memmove(dst,pcVar5,~uVar4);
      ini_text = FUN_0006bbd0(ini_text,ini_text_size + 0x10);
    }
  }
  return;
}

/* ---- FUN_00062960 @ 0x00062960  size=260 ---- */
void FUN_00062960(undefined4 param_1,byte *param_2)

{
  byte bVar1;
  char cVar2;
  size_t n;
  int iVar3;
  uint uVar4;
  ushort uVar5;
  byte *pbVar6;
  char *pcVar7;
  byte *pbVar8;
  byte local_68 [80];
  undefined4 local_18;
  char *pcVar9;
  
  pbVar8 = local_68;
  if ((param_2 != (byte *)0x0) && (pbVar6 = param_2, local_18 = param_1, *param_2 != 0)) {
    while (iVar3 = FUN_000626d0((uint)*pbVar6,"\t \n\r"), iVar3 == 0) {
      *pbVar8 = *pbVar6;
      pbVar8 = pbVar8 + 1;
      pbVar6 = pbVar6 + 1;
    }
    *pbVar8 = 0;
    FUN_0007865f((char *)local_68);
    FUN_000628a0(local_68);
    n = ini_text_size;
    iVar3 = -1;
    pbVar8 = param_2;
    do {
      if (iVar3 == 0) break;
      iVar3 = iVar3 + -1;
      bVar1 = *pbVar8;
      pbVar8 = pbVar8 + 1;
    } while (bVar1 != 0);
    uVar5 = ~(ushort)iVar3 - 1;
    uVar4 = 0xffffffff;
    pcVar7 = ini_text;
    do {
      if (uVar4 == 0) break;
      uVar4 = uVar4 - 1;
      cVar2 = *pcVar7;
      pcVar7 = pcVar7 + 1;
    } while (cVar2 != '\0');
    ini_text_size = (~uVar4 - 1) + (uint)uVar5;
    ini_text = FUN_0006bbd0(ini_text,ini_text_size + 0x10);
    if ((short)local_18 == 0) {
      memmove(ini_text + uVar5,ini_text,n);
      memmove(ini_text,param_2,(uint)uVar5);
    }
    else {
      iVar3 = -1;
      pcVar7 = ini_text;
      do {
        pcVar9 = pcVar7;
        if (iVar3 == 0) break;
        iVar3 = iVar3 + -1;
        pcVar9 = pcVar7 + 1;
        cVar2 = *pcVar7;
        pcVar7 = pcVar9;
      } while (cVar2 != '\0');
      pbVar8 = (byte *)(pcVar9 + -1);
      do {
        bVar1 = *param_2;
        *pbVar8 = bVar1;
        if (bVar1 == 0) break;
        bVar1 = param_2[1];
        param_2 = param_2 + 2;
        pbVar8[1] = bVar1;
        pbVar8 = pbVar8 + 2;
      } while (bVar1 != 0);
    }
    FUN_0007865f(ini_text);
    ini_text[ini_text_size] = '\0';
  }
  return;
}

/* ---- FUN_00062a70 @ 0x00062a70  size=180 ---- */
int FUN_00062a70(byte *param_1,int param_2,char *param_3,int param_4)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  byte *pbVar4;
  
  iVar2 = ini_get(DAT_00115014,param_1,param_2,param_3,param_4);
  DAT_00115014 = (byte *)DAT_00115018;
  if (iVar2 != -1) {
    uVar3 = 0xffffffff;
    pbVar4 = param_1;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      bVar1 = *pbVar4;
      pbVar4 = pbVar4 + 1;
    } while (bVar1 != 0);
    DAT_00115014 = (byte *)(DAT_00115018 + (~uVar3 - 1));
    if (DAT_00115018 != 0) {
      return iVar2;
    }
  }
  iVar2 = ini_get(DAT_00115010,param_1,param_2,param_3,param_4);
  DAT_00115010 = (byte *)DAT_00115018;
  if (iVar2 != -1) {
    uVar3 = 0xffffffff;
    do {
      if (uVar3 == 0) break;
      uVar3 = uVar3 - 1;
      bVar1 = *param_1;
      param_1 = param_1 + 1;
    } while (bVar1 != 0);
    DAT_00115010 = (byte *)(DAT_00115018 + (~uVar3 - 1));
  }
  if (DAT_00115018 == 0) {
    return -1;
  }
  return iVar2;
}

/* ---- FUN_00062b30 @ 0x00062b30  size=24 ---- */
void FUN_00062b30(void)

{
  DAT_00115014 = &cmdline_overrides;
  DAT_00115010 = ini_text;
  return;
}

/* ---- FUN_00062b90 @ 0x00062b90  size=101 ---- */
int FUN_00062b90(byte *param_1,int param_2,char *param_3,int param_4)

{
  int iVar1;
  
  iVar1 = ini_get(DAT_00115014,param_1,param_2,param_3,param_4);
  DAT_00115014 = DAT_00115018;
  if ((iVar1 == -1) || (DAT_00115018 == (byte *)0x0)) {
    iVar1 = ini_get(DAT_00115010,param_1,param_2,param_3,param_4);
    DAT_00115010 = DAT_00115018;
    if (DAT_00115018 == (byte *)0x0) {
      iVar1 = -1;
    }
  }
  return iVar1;
}

/* ---- FUN_000667b0 @ 0x000667b0  size=28 ---- */
int FUN_000667b0(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_0006bb60(param_1);
  if (iVar1 != 0) {
    FUN_0006b370(iVar1,0x10);
  }
  return iVar1;
}

/* ---- FUN_000667e0 @ 0x000667e0  size=33 ---- */
int __cdecl FUN_000667e0(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_FUN_000dc0f0)(param_1);
  if (iVar1 != 0) {
    FUN_00066970(iVar1,param_1);
  }
  return iVar1;
}

/* ---- FUN_00066810 @ 0x00066810  size=33 ---- */
void __cdecl FUN_00066810(int param_1,undefined4 param_2)

{
  if (param_1 != 0) {
    FUN_00066990(param_1,param_2);
    (*(code *)PTR_free_000dc0f4)(param_1);
  }
  return;
}

/* ---- FUN_00066840 @ 0x00066840  size=60 ---- */
undefined4 __cdecl FUN_00066840(int param_1,uint *param_2,int *param_3,undefined4 param_4)

{
  uint uVar1;
  
  uVar1 = FUN_0006bb60(param_1 << 4);
  if (uVar1 == 0) {
    return 0;
  }
  FUN_0006b370(uVar1,0x10);
  *param_3 = (uVar1 >> 4) << 0x10;
  *param_2 = uVar1;
  return 1;
}
