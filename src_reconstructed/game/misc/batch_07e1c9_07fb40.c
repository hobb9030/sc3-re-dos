/* ==================================================================
 * src_reconstructed/game/misc/batch_07e1c9_07fb40.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0007e1c9@0007e1c9, FUN_0007e1f0@0007e1f0, FUN_0007e214@0007e214, FUN_0007e268@0007e268, FUN_0007e2bc@0007e2bc, FUN_0007e2ec@0007e2ec, FUN_0007e36a@0007e36a, FUN_0007e38f@0007e38f, FUN_0007e418@0007e418, FUN_0007e467@0007e467, FUN_0007e508@0007e508, FUN_0007e7e9@0007e7e9, FUN_0007ea17@0007ea17, FUN_0007eaba@0007eaba, FUN_0007ec3d@0007ec3d, FUN_0007ec6a@0007ec6a, FUN_0007ed0e@0007ed0e, FUN_0007ee48@0007ee48, FUN_0007ee80@0007ee80, FUN_0007efc0@0007efc0, FUN_0007f2e0@0007f2e0, FUN_0007f510@0007f510, FUN_0007f990@0007f990, FUN_0007fa90@0007fa90, FUN_0007fb40@0007fb40
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0007e1c9 @ 0x0007e1c9  size=39 ---- */
void FUN_0007e1c9(void)

{
  int in_stack_00000004;
  
  thunk_FUN_0007d998();
  if (in_stack_00000004 != -1) {
    *(undefined4 *)((int)&DAT_000de058 + in_stack_00000004) = 0;
  }
  thunk_FUN_0007d9a5();
  return;
}

/* ---- FUN_0007e1f0 @ 0x0007e1f0  size=36 ---- */
void FUN_0007e1f0(void)

{
  bool bVar1;
  int iVar2;
  
  thunk_FUN_0007d998();
  iVar2 = 0x38;
  do {
    AIL_release_timer_handle(iVar2);
    bVar1 = 3 < iVar2;
    iVar2 = iVar2 + -4;
  } while (bVar1);
  thunk_FUN_0007d9a5();
  return;
}

/* ---- FUN_0007e214 @ 0x0007e214  size=48 ---- */
void __cdecl FUN_0007e214(int param_1)

{
  thunk_FUN_0007d998();
  if ((param_1 != -1) && (*(int *)((int)&DAT_000de058 + param_1) == 1)) {
    *(undefined4 *)((int)&DAT_000de058 + param_1) = 2;
  }
  thunk_FUN_0007d9a5();
  return;
}

/* ---- FUN_0007e268 @ 0x0007e268  size=48 ---- */
void FUN_0007e268(void)

{
  int in_stack_00000004;
  
  thunk_FUN_0007d998();
  if ((in_stack_00000004 != -1) && (*(int *)((int)&DAT_000de058 + in_stack_00000004) == 2)) {
    *(undefined4 *)((int)&DAT_000de058 + in_stack_00000004) = 1;
  }
  thunk_FUN_0007d9a5();
  return;
}

/* ---- FUN_0007e2bc @ 0x0007e2bc  size=48 ---- */
void FUN_0007e2bc(void)

{
  int in_stack_00000004;
  undefined4 in_stack_00000008;
  
  thunk_FUN_0007d998();
  *(undefined4 *)((int)&DAT_000de0d8 + in_stack_00000004) = in_stack_00000008;
  *(undefined4 *)((int)&DAT_000de098 + in_stack_00000004) = 0;
  FUN_0007db3b();
  thunk_FUN_0007d9a5();
  return;
}

/* ---- FUN_0007e2ec @ 0x0007e2ec  size=48 ---- */
void __cdecl FUN_0007e2ec(undefined4 param_1,uint param_2)

{
  thunk_FUN_0007d998();
  AIL_set_timer_period(param_1,1000000 / param_2);
  thunk_FUN_0007d9a5();
  return;
}

/* ---- FUN_0007e36a @ 0x0007e36a  size=37 ---- */
void FUN_0007e36a(void)

{
  FUN_00066890(&DAT_000de018,&DAT_000debc8);
  FUN_00066890(FUN_0007d998,FUN_0007e36a);
  return;
}

/* ---- FUN_0007e38f @ 0x0007e38f  size=137 ---- */
void FUN_0007e38f(void)

{
  if (DAT_000debcc == 0) {
    FUN_00066890(FUN_0007e38f,FUN_0007ec6a);
    FUN_00066970(&DAT_00117c84,0x40);
    FUN_00066970(&ail_preferences,0x4c);
    FUN_00066970(&DAT_00117cdc,0x100);
    FUN_00066970(&DAT_00117cc4,0x18);
    FUN_00066970(&DAT_000debc8,4);
    FUN_00066970(&DAT_00117ddc,4);
    DAT_000debcc = 1;
  }
  return;
}

/* ---- FUN_0007e418 @ 0x0007e418  size=79 ---- */
void FUN_0007e418(void)

{
  undefined4 in_stack_00000004;
  
  if (DAT_000debc8 == 0) {
    DAT_000debc8 = 1;
    DAT_00117ddc = thunk_FUN_0007dfcc();
    AIL_call_driver(in_stack_00000004,0x302,0,0);
    FUN_00070ff5(DAT_00117ddc);
    DAT_000debc8 = 0;
  }
  return;
}

/* ---- FUN_0007e467 @ 0x0007e467  size=161 ---- */
int __cdecl FUN_0007e467(char *param_1,int param_2,int *param_3)

{
  byte bVar1;
  uint uVar2;
  size_t sVar3;
  uint uVar4;
  int iVar5;
  int local_10;
  int local_c;
  
  local_10 = 0;
  local_c = 1;
  uVar4 = 0;
  while( true ) {
    sVar3 = strlen(param_1);
    if (sVar3 <= uVar4) break;
    if (param_1[uVar4] == '-') {
      local_c = -local_c;
    }
    else if (((&DAT_000ae380)[(byte)(param_1[uVar4] + 1)] & 2) == 0) {
      for (iVar5 = 0; iVar5 < param_2; iVar5 = iVar5 + 1) {
        bVar1 = "0123456789ABCDEF"[iVar5];
        uVar2 = toupper((uint)(byte)param_1[uVar4]);
        if (uVar2 == bVar1) {
          local_10 = local_10 * param_2 + iVar5;
          break;
        }
      }
      if (iVar5 == param_2) break;
    }
    uVar4 = uVar4 + 1;
  }
  if (param_3 != (int *)0x0) {
    *param_3 = (int)(param_1 + uVar4);
  }
  return local_10 * local_c;
}

/* ---- FUN_0007e508 @ 0x0007e508  size=712 ---- */
undefined4 __cdecl FUN_0007e508(undefined4 *param_1,undefined4 param_2)

{
  FILE *fp;
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  size_t sVar4;
  uint uVar5;
  byte *pbVar6;
  char acStack_174 [128];
  char local_f4 [128];
  undefined2 local_74;
  undefined2 local_72;
  undefined2 local_70;
  undefined2 local_6e;
  char acStack_5d [81];
  
  memset(acStack_174,0,0x118);
  memset(&local_74,-1,0x18);
  fp = (FILE *)FUN_0007c352(param_2,(byte *)"rt");
  if (fp == (FILE *)0x0) {
    return 0;
  }
  do {
    while( true ) {
      do {
        pcVar3 = FUN_0007cd09(acStack_5d + 1,0x50,(undefined4 *)fp);
        if ((pcVar3 == (char *)0x0) || ((fp->_flag & 0x10) != 0)) {
          fclose(fp);
          sVar4 = strlen(local_f4);
          if ((sVar4 != 0) && (sVar4 = strlen(acStack_174), sVar4 != 0)) {
            pcVar3 = acStack_174;
            for (iVar1 = 0x46; iVar1 != 0; iVar1 = iVar1 + -1) {
              *param_1 = *(undefined4 *)pcVar3;
              pcVar3 = (char *)((int)pcVar3 + 4);
              param_1 = param_1 + 1;
            }
            return 1;
          }
          pcVar3 = "Corrupted .INI file\n";
          pcVar2 = (char *)&DAT_00117cdc;
          for (iVar1 = 5; iVar1 != 0; iVar1 = iVar1 + -1) {
            *(undefined4 *)pcVar2 = *(undefined4 *)pcVar3;
            pcVar3 = pcVar3 + 4;
            pcVar2 = pcVar2 + 4;
          }
          *pcVar2 = *pcVar3;
          return 0;
        }
        sVar4 = strlen(acStack_5d + 1);
        while ((-1 < (int)(sVar4 - 1) && (((&DAT_000ae380)[(byte)(acStack_5d[sVar4] + 1)] & 2) != 0)
               )) {
          acStack_5d[sVar4] = '\0';
          sVar4 = sVar4 - 1;
        }
        uVar5 = 0;
        while ((sVar4 = strlen(acStack_5d + 1), uVar5 < sVar4 &&
               (((&DAT_000ae380)[(byte)(acStack_5d[uVar5 + 1] + 1)] & 2) != 0))) {
          uVar5 = uVar5 + 1;
        }
        pbVar6 = (byte *)(acStack_5d + uVar5 + 1);
        while ((sVar4 = strlen(acStack_5d + 1), uVar5 < sVar4 &&
               (((&DAT_000ae380)[(byte)(acStack_5d[uVar5 + 1] + 1)] & 2) == 0))) {
          uVar5 = uVar5 + 1;
        }
        iVar1 = uVar5 + 1;
        while ((sVar4 = strlen(acStack_5d + 1), uVar5 < sVar4 &&
               (((&DAT_000ae380)[(byte)(acStack_5d[uVar5 + 1] + 1)] & 2) != 0))) {
          uVar5 = uVar5 + 1;
        }
        pcVar3 = acStack_5d + uVar5 + 1;
        sVar4 = strlen(acStack_5d + 1);
      } while ((sVar4 <= uVar5) || (acStack_5d[iVar1] = '\0', *pbVar6 == 0x3b));
      iVar1 = FUN_00085a88(pbVar6,(byte *)"DRIVER",7);
      if (iVar1 != 0) break;
      pcVar2 = local_f4;
LAB_0007e667:
      strcpy(pcVar2,pcVar3);
    }
    iVar1 = FUN_00085a88(pbVar6,(byte *)"DEVICE",7);
    pcVar2 = acStack_174;
    if (iVar1 == 0) goto LAB_0007e667;
    iVar1 = FUN_00085a88(pbVar6,(byte *)"IO_ADDR",8);
    if (iVar1 == 0) {
      iVar1 = FUN_0007e467(pcVar3,0x10,0);
      local_74 = (undefined2)iVar1;
    }
    else {
      iVar1 = FUN_00085a88(pbVar6,(byte *)"IRQ",4);
      if (iVar1 == 0) {
        iVar1 = FUN_0007e467(pcVar3,10,0);
        local_72 = (undefined2)iVar1;
      }
      else {
        iVar1 = FUN_00085a88(pbVar6,(byte *)"DMA_8_bit",10);
        if (iVar1 == 0) {
          iVar1 = FUN_0007e467(pcVar3,10,0);
          local_70 = (undefined2)iVar1;
        }
        else {
          iVar1 = FUN_00085a88(pbVar6,(byte *)"DMA_16_bit",0xb);
          if (iVar1 == 0) {
            iVar1 = FUN_0007e467(pcVar3,10,0);
            local_6e = (undefined2)iVar1;
          }
        }
      }
    }
  } while( true );
}

/* ---- FUN_0007e7e9 @ 0x0007e7e9  size=558 ---- */
int * FUN_0007e7e9(void)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  char *pcVar5;
  char *pcVar6;
  undefined4 *puVar7;
  void *in_stack_00000004;
  size_t in_stack_00000008;
  int iVar8;
  int iVar9;
  
  piVar1 = (int *)FUN_000667e0(0x2c);
  if (piVar1 == (int *)0x0) {
    pcVar5 = "Insufficient memory for driver descriptor\n";
    puVar7 = &DAT_00117cdc;
    for (iVar3 = 10; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar7 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      puVar7 = puVar7 + 1;
    }
    *(undefined2 *)puVar7 = *(undefined2 *)pcVar5;
    *(char *)((int)puVar7 + 2) = pcVar5[2];
    return (int *)0x0;
  }
  piVar1[3] = in_stack_00000008;
  iVar3 = FUN_00066840(in_stack_00000008 + 0xf >> 4,piVar1 + 2,piVar1,piVar1 + 1);
  if (iVar3 == 0) {
    pcVar5 = "Insufficient low memory\n";
    pcVar6 = (char *)&DAT_00117cdc;
    for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
      *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar6 = pcVar6 + 4;
    }
    *pcVar6 = *pcVar5;
    goto LAB_0007e8c4;
  }
  memmove((void *)piVar1[2],in_stack_00000004,in_stack_00000008);
  piVar1[4] = piVar1[2];
  iVar3 = FUN_00085a88((byte *)piVar1[2],(byte *)"AIL3DIG",7);
  if (iVar3 == 0) {
    piVar1[5] = 0;
LAB_0007e8d9:
    for (uVar4 = 0; uVar4 < 0x10; uVar4 = uVar4 + 1) {
      if ((&DAT_00117c84)[uVar4] == 0) {
        (&DAT_00117c84)[uVar4] = piVar1;
        *(short *)(piVar1[4] + 0x32) = (short)uVar4;
        break;
      }
    }
    if (uVar4 == 0x10) {
      pcVar5 = "Out of driver handles\n";
      puVar7 = &DAT_00117cdc;
      for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar7 = *(undefined4 *)pcVar5;
        pcVar5 = pcVar5 + 4;
        puVar7 = puVar7 + 1;
      }
      *(undefined2 *)puVar7 = *(undefined2 *)pcVar5;
      *(char *)((int)puVar7 + 2) = pcVar5[2];
      iVar3 = piVar1[1];
      iVar9 = *piVar1;
      iVar8 = piVar1[2];
    }
    else {
      *(undefined2 *)(piVar1[4] + 0x30) = 0;
      piVar1[6] = 0;
      piVar1[7] = -1;
      uVar2 = FUN_00070d8e();
      *(undefined4 *)(piVar1[4] + 0x36) = uVar2;
      AIL_set_real_vect(0x66,(uint)*(ushort *)(piVar1[4] + 0x34) + *piVar1);
      piVar1[9] = 0;
      piVar1[10] = 0;
      AIL_call_driver(piVar1,0x300,0,0);
      if (*(short *)(piVar1[4] + 0x2e) < 1) {
        piVar1[8] = -1;
        return piVar1;
      }
      uVar4 = AIL_register_timer(FUN_0007e418);
      piVar1[8] = uVar4;
      if (uVar4 != 0xffffffff) {
        AIL_set_timer_user(uVar4,piVar1);
        AIL_set_timer_frequency(piVar1[8],(int)*(short *)(piVar1[4] + 0x2e));
        AIL_start_timer(piVar1[8]);
        return piVar1;
      }
      pcVar5 = "Out of timer handles\n";
      puVar7 = &DAT_00117cdc;
      for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
        *puVar7 = *(undefined4 *)pcVar5;
        pcVar5 = pcVar5 + 4;
        puVar7 = puVar7 + 1;
      }
      *(undefined2 *)puVar7 = *(undefined2 *)pcVar5;
      AIL_set_real_vect(0x66,*(undefined4 *)(piVar1[4] + 0x36));
      iVar3 = piVar1[1];
      iVar9 = *piVar1;
      iVar8 = piVar1[2];
    }
  }
  else {
    iVar3 = FUN_00085a88((byte *)piVar1[4],(byte *)"AIL3MDI",7);
    if (iVar3 == 0) {
      piVar1[5] = 1;
      goto LAB_0007e8d9;
    }
    pcVar5 = "Invalid driver type\n";
    pcVar6 = (char *)&DAT_00117cdc;
    for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
      *(undefined4 *)pcVar6 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pcVar6 = pcVar6 + 4;
    }
    *pcVar6 = *pcVar5;
    iVar3 = piVar1[1];
    iVar9 = *piVar1;
    iVar8 = piVar1[2];
  }
  FUN_00066880(iVar8,iVar9,iVar3);
LAB_0007e8c4:
  FUN_00066810(piVar1,0x2c);
  return (int *)0x0;
}

/* ---- FUN_0007ea17 @ 0x0007ea17  size=163 ---- */
void FUN_0007ea17(void)

{
  int iVar1;
  undefined4 *in_stack_00000004;
  
  if (in_stack_00000004[9] != 0) {
    (*(code *)in_stack_00000004[9])();
  }
  if (in_stack_00000004[8] != -1) {
    AIL_release_timer_handle(in_stack_00000004[8]);
  }
  if (in_stack_00000004[6] != 0) {
    if (in_stack_00000004[7] != -1) {
      AIL_restore_USE16_ISR(in_stack_00000004[7]);
    }
    AIL_call_driver(in_stack_00000004,0x306,0,0);
  }
  AIL_set_real_vect(0x66,*(undefined4 *)(in_stack_00000004[4] + 0x36));
  FUN_00066880(in_stack_00000004[2],*in_stack_00000004,in_stack_00000004[1]);
  FUN_00066810(in_stack_00000004,0x2c);
  for (iVar1 = 0; iVar1 < 0x10; iVar1 = iVar1 + 1) {
    if (in_stack_00000004 == (undefined4 *)(&DAT_00117c84)[iVar1]) {
      (&DAT_00117c84)[iVar1] = 0;
    }
  }
  return;
}

/* ---- FUN_0007eaba @ 0x0007eaba  size=113 ---- */
undefined4 * __cdecl FUN_0007eaba(int param_1)

{
  byte *pbVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  pbVar1 = (byte *)((*(uint *)(*(int *)(param_1 + 0x10) + 0x12) & 0xffff) +
                   (*(uint *)(*(int *)(param_1 + 0x10) + 0x12) >> 0x10) * 0x10);
  puVar3 = (undefined4 *)0x0;
  if (pbVar1 != (byte *)0x0) {
    pbVar1 = FUN_0007cdca(pbVar1);
    puVar3 = (undefined4 *)0x0;
    if (pbVar1 != (byte *)0x0) {
      FUN_000707fa((char *)(*(int *)(param_1 + 0x10) + 0x3a),(char *)pbVar1,0x80);
      iVar2 = AIL_call_driver(param_1,0x303,0,0);
      if (iVar2 == -1) {
        return (undefined4 *)0x0;
      }
      puVar3 = (undefined4 *)(*(int *)(param_1 + 0x10) + 0x16);
      puVar4 = &DAT_00117e2c;
      for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
        *puVar4 = *puVar3;
        puVar3 = puVar3 + 1;
        puVar4 = puVar4 + 1;
      }
      puVar3 = &DAT_00117e2c;
    }
  }
  return puVar3;
}

/* ---- FUN_0007ec3d @ 0x0007ec3d  size=45 ---- */
void FUN_0007ec3d(void)

{
  int iVar1;
  
  for (iVar1 = 0xf; -1 < iVar1; iVar1 = iVar1 + -1) {
    if ((&DAT_00117c84)[iVar1] != 0) {
      AIL_uninstall_driver((&DAT_00117c84)[iVar1]);
    }
  }
  AIL_release_all_timers();
  FUN_0007dc8e();
  return;
}

/* ---- FUN_0007ec6a @ 0x0007ec6a  size=135 ---- */
void FUN_0007ec6a(void)

{
  if (DAT_000debcc != 0) {
    FUN_00066900(FUN_0007e38f,FUN_0007ec6a);
    FUN_00066990(&DAT_00117c84,0x40);
    FUN_00066990(&ail_preferences,0x4c);
    FUN_00066990(&DAT_00117cdc,0x100);
    FUN_00066990(&DAT_00117cc4,0x18);
    FUN_00066990(&DAT_000debc8,4);
    FUN_00066990(&DAT_00117ddc,4);
    DAT_000debcc = 0;
  }
  return;
}

/* ---- FUN_0007ed0e @ 0x0007ed0e  size=51 ---- */
void FUN_0007ed0e(int param_1,int param_2,int param_3)

{
  char local_14;
  char local_10;
  
  local_14 = (char)(param_1 / 10);
  *(char *)(param_3 + param_2) = local_14 + '0';
  local_10 = (char)(param_1 % 10);
  ((char *)(param_3 + param_2))[1] = local_10 + '0';
  return;
}

/* ---- FUN_0007ee48 @ 0x0007ee48  size=13 ---- */
void FUN_0007ee48(tm *param_1)

{
  _asctime(param_1);
  return;
}

/* ---- FUN_0007ee80 @ 0x0007ee80  size=191 ---- */
void FUN_0007ee80(void)

{
  if (DAT_000dec54 == 0) {
    FUN_00066890(FUN_0007ee80,FUN_00080970);
    FUN_00066970(&DAT_000debd0,0x80);
    FUN_00066970(&DAT_000dec50,4);
    FUN_00066970(&DAT_00117e74,4);
    FUN_00066970(&DAT_00117e60,0xc);
    FUN_00066970(&DAT_00117e7c,4);
    FUN_00066970(&DAT_00117e80,4);
    FUN_00066970(&DAT_00117e70,4);
    FUN_00066970(&DAT_00117e78,4);
    FUN_00066970(&DAT_00117e6c,4);
    FUN_0008e40e();
    DAT_000dec54 = 1;
  }
  return;
}

/* ---- FUN_0007efc0 @ 0x0007efc0  size=786 ---- */
void __cdecl FUN_0007efc0(int *param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int local_10;
  
  if (param_1[0x10] < 0x80) {
    if (param_1[0x10] < 0) {
      param_1[0x10] = 0;
    }
  }
  else {
    param_1[0x10] = 0x7f;
  }
  if (param_1[0x11] < 0x80) {
    if (param_1[0x11] < 0) {
      param_1[0x11] = 0;
    }
  }
  else {
    param_1[0x11] = 0x7f;
  }
  local_10 = (param_1[0x10] * *(int *)(*param_1 + 0x68)) / 0x7f;
  iVar3 = param_1[0x11];
  if (local_10 < 0) {
    local_10 = 0;
  }
  if (0x7f < local_10) {
    local_10 = 0x7f;
  }
  if ((param_1[0xd] == 1) || (param_1[0xd] == 3)) {
    param_1[0x12] = (int)((uint)(byte)(&DAT_000dec4f)[-iVar3] * local_10) / 0x7f;
    param_1[0x112] = (int)((uint)(byte)(&DAT_000debd0)[iVar3] * local_10) / 0x7f;
  }
  else {
    if (local_10 != 0) {
      local_10 = local_10 + 1;
    }
    iVar8 = *(int *)(*param_1 + 0x18);
    if (((iVar8 == 2) || (iVar8 == 3)) ||
       (((iVar8 == 0 || (iVar8 == 1)) && ((param_1[0xd] == 2 || (param_1[0xd] == 3)))))) {
      piVar2 = param_1 + 0x12;
      uVar5 = (uint)(byte)(&DAT_000dec4f)[-iVar3];
      uVar7 = (uint)(byte)(&DAT_000debd0)[iVar3];
      if ((*(byte *)(param_1 + 0xe) & 1) == 0) {
        iVar8 = -0x8000;
        iVar3 = local_10 * -0x8000;
        piVar1 = param_1 + 0x112;
        do {
          *piVar2 = (int)((iVar3 >> 7) * uVar5) >> 7;
          piVar2 = piVar2 + 1;
          *piVar1 = (int)((iVar3 >> 7) * uVar7) >> 7;
          iVar8 = iVar8 + 0x100;
          iVar3 = iVar3 + local_10 * 0x100;
          piVar1 = piVar1 + 1;
        } while (iVar8 < 0x8000);
      }
      else {
        iVar8 = 0;
        iVar3 = 0;
        piVar1 = param_1 + 0x112;
        do {
          *piVar2 = (int)((iVar3 >> 7) * uVar5) >> 7;
          piVar4 = piVar1 + 1;
          piVar2 = piVar2 + 1;
          *piVar1 = (int)((iVar3 >> 7) * uVar7) >> 7;
          iVar8 = iVar8 + 0x100;
          iVar3 = iVar3 + local_10 * 0x100;
          piVar1 = piVar4;
        } while (iVar8 < 0x8000);
        iVar8 = -0x8000;
        iVar3 = local_10 * -0x8000;
        do {
          *piVar2 = (int)((iVar3 >> 7) * uVar5) >> 7;
          piVar2 = piVar2 + 1;
          *piVar4 = (int)((iVar3 >> 7) * uVar7) >> 7;
          iVar8 = iVar8 + 0x100;
          iVar3 = iVar3 + local_10 * 0x100;
          piVar4 = piVar4 + 1;
        } while (iVar8 < 0);
      }
    }
    else if ((*(byte *)(param_1 + 0xe) & 1) == 0) {
      iVar3 = -0x8000;
      iVar8 = local_10 * -0x8000;
      piVar2 = param_1 + 0x12;
      do {
        iVar3 = iVar3 + 0x100;
        iVar6 = iVar8 >> 7;
        iVar8 = iVar8 + local_10 * 0x100;
        *piVar2 = iVar6;
        piVar2 = piVar2 + 1;
      } while (iVar3 < 0x8000);
    }
    else {
      iVar3 = 0;
      iVar8 = 0;
      piVar2 = param_1 + 0x12;
      do {
        piVar1 = piVar2 + 1;
        iVar3 = iVar3 + 0x100;
        iVar6 = iVar8 >> 7;
        iVar8 = iVar8 + local_10 * 0x100;
        *piVar2 = iVar6;
        piVar2 = piVar1;
      } while (iVar3 < 0x8000);
      iVar3 = local_10 * -0x8000;
      iVar8 = -0x8000;
      do {
        iVar8 = iVar8 + 0x100;
        iVar6 = iVar3 >> 7;
        iVar3 = iVar3 + local_10 * 0x100;
        *piVar1 = iVar6;
        piVar1 = piVar1 + 1;
      } while (iVar8 < 0);
    }
  }
  return;
}

/* ---- FUN_0007f2e0 @ 0x0007f2e0  size=520 ---- */
void FUN_0007f2e0(void)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *in_stack_00000004;
  
  if (DAT_000dec50 == 0) {
    DAT_000dec50 = 1;
    DAT_00117e74 = in_stack_00000004;
    if (DAT_00117e08 != 0) {
      DAT_00117e7c = thunk_FUN_0007dfcc();
    }
    puVar2 = DAT_00117e74;
    if (DAT_00117e74[0x15] == 0) {
      if (DAT_00117e08 != 0) {
        FUN_00070ff5(DAT_00117e7c);
      }
      DAT_000dec50 = 0;
    }
    else {
      DAT_00117e78 = (uint)*(short *)DAT_00117e74[0xd];
      if ((DAT_00117e78 == 0xffffffff) || (DAT_00117e78 == DAT_00117e74[0xe])) {
        if (DAT_00117e08 != 0) {
          FUN_00070ff5(DAT_00117e7c);
        }
        DAT_000dec50 = 0;
        return;
      }
      DAT_00117e74[0xe] = DAT_00117e78;
      FUN_0008e3e2(puVar2);
      DAT_00117e80 = 0;
      DAT_00117e6c = DAT_00117e74[0x17];
      puVar2 = DAT_00117e74;
      for (DAT_00117e70 = DAT_00117e74[0x18]; DAT_00117e74 = puVar2, DAT_00117e70 != 0;
          DAT_00117e70 = DAT_00117e70 + -1) {
        if (*(int *)(DAT_00117e6c + 4) == 4) {
          DAT_00117e80 = DAT_00117e80 + 1;
          FUN_0008e134(DAT_00117e6c);
        }
        DAT_00117e6c = DAT_00117e6c + 0x894;
        puVar2 = DAT_00117e74;
      }
      puVar2[0x19] = DAT_00117e80;
      FUN_0008e34f(puVar2,DAT_00117e78 ^ 1);
      if ((*(byte *)(DAT_00117e74 + 7) & 0x10) != 0) {
        _DAT_00117e66 = (ushort)DAT_00117e78 ^ 1;
        _DAT_00117e64 = 0;
        AIL_call_driver(*DAT_00117e74,0x405,&DAT_00117e60,0);
      }
      puVar2 = DAT_00117e74;
      if (DAT_00117e74[0x19] == 0) {
        iVar1 = DAT_00117e74[0x16];
        DAT_00117e74[0x16] = iVar1 + 1;
        if ((iVar1 == 2) && (puVar2[0x15] != 0)) {
          AIL_call_driver(*puVar2,0x402,0,0);
          puVar2[0x15] = 0;
        }
      }
      else {
        DAT_00117e74[0x16] = 0;
      }
      if (DAT_00117e08 != 0) {
        FUN_00070ff5(DAT_00117e7c);
      }
      DAT_000dec50 = 0;
    }
  }
  return;
}

/* ---- FUN_0007f510 @ 0x0007f510  size=1149 ---- */
undefined4 __cdecl FUN_0007f510(undefined4 *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  int unaff_EDI;
  undefined4 *puVar6;
  uint local_34 [4];
  undefined1 local_24 [4];
  undefined2 local_20;
  undefined2 local_1e;
  int local_18;
  uint local_14;
  int local_10;
  
  local_18 = param_1[0x15];
  if (param_1[0x15] != 0) {
    iVar4 = 0;
    if (0 < (int)param_1[0x18]) {
      iVar1 = 0;
      do {
        *(undefined4 *)(param_1[0x17] + 0x890 + iVar1) = *(undefined4 *)(param_1[0x17] + 4 + iVar1);
        if (*(int *)(param_1[0x17] + iVar1 + 4) == 4) {
          *(undefined4 *)(param_1[0x17] + iVar1 + 4) = 8;
        }
        iVar4 = iVar4 + 1;
        iVar1 = iVar1 + 0x894;
      } while (iVar4 < (int)param_1[0x18]);
    }
    if (param_1[0x15] != 0) {
      AIL_call_driver(*param_1,0x402,0,0);
      param_1[0x15] = 0;
    }
    FUN_0008e3e2(param_1);
    FUN_0008e34f(param_1,0);
    FUN_0008e34f(param_1,1);
  }
  switch(DAT_00117dfc * 2 | DAT_00117e00) {
  case 0:
    local_34[0] = 0;
    local_34[1] = 1;
    local_34[2] = 2;
    local_34[3] = 3;
    break;
  case 1:
    local_34[0] = 1;
    local_34[1] = 0;
    local_34[2] = 3;
    local_34[3] = 2;
    break;
  case 2:
    local_34[0] = 2;
    local_34[1] = 3;
    local_34[2] = 0;
    local_34[3] = 1;
    break;
  case 3:
    local_34[0] = 3;
    local_34[1] = 2;
    local_34[2] = 1;
    local_34[3] = 0;
  }
  iVar4 = 0;
  do {
    if (*(char *)(param_1[1] + *(int *)((int)local_34 + iVar4)) != '\0') {
      param_1[6] = *(int *)((int)local_34 + iVar4);
      break;
    }
    iVar4 = iVar4 + 4;
  } while (iVar4 < 0x10);
  param_1[7] = *(undefined4 *)(param_1[1] + 0x1a + param_1[6] * 0xe);
  if (DAT_00117de4 == 0) {
    uVar2 = (uint)*(ushort *)(param_1[1] + 0x10 + param_1[6] * 0xe);
  }
  else if (DAT_00117de4 < 2) {
    uVar2 = (uint)*(ushort *)(param_1[1] + 0x12 + param_1[6] * 0xe);
  }
  else if (DAT_00117de4 == 2) {
    uVar2 = (uint)*(ushort *)(param_1[1] + 0x14 + param_1[6] * 0xe);
  }
  else {
    local_34[0] = (uint)*(ushort *)(param_1[1] + param_1[6] * 0xe + 0x10);
    local_34[1] = (uint)*(ushort *)(param_1[1] + param_1[6] * 0xe + 0x12);
    iVar4 = 0;
    local_10 = 0x7fffffff;
    local_34[2] = (uint)*(ushort *)(param_1[1] + param_1[6] * 0xe + 0x14);
    iVar1 = 0;
    do {
      uVar2 = DAT_00117de4 - *(int *)((int)local_34 + iVar1);
      uVar3 = (int)uVar2 >> 0x1f;
      if ((int)((uVar2 ^ uVar3) - uVar3) <= local_10) {
        uVar2 = DAT_00117de4 - *(int *)((int)local_34 + iVar1);
        uVar3 = (int)uVar2 >> 0x1f;
        local_10 = (uVar2 ^ uVar3) - uVar3;
        unaff_EDI = iVar4;
      }
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + 4;
    } while (iVar4 < 3);
    uVar2 = local_34[unaff_EDI];
  }
  param_1[5] = uVar2;
  switch(param_1[6]) {
  case 0:
    param_1[0xf] = 1;
    param_1[0x10] = 1;
    break;
  case 1:
    param_1[0xf] = 1;
    goto LAB_0007f7c1;
  case 2:
    param_1[0xf] = 2;
    param_1[0x10] = 1;
    break;
  case 3:
    param_1[0xf] = 2;
LAB_0007f7c1:
    param_1[0x10] = 2;
  }
  param_1[4] = param_1[0x10] * ((param_1[5] * DAT_00117dec) / 1000) * param_1[0xf];
  iVar4 = param_1[1] + param_1[6] * 0xe;
  local_14 = (uint)*(ushort *)(iVar4 + 0x16);
  uVar2 = (uint)*(ushort *)(iVar4 + 0x18);
  if (DAT_00117e28 != 0) {
    if (0x800 < uVar2) {
      uVar2 = 0x800;
    }
    if (0x800 < local_14) {
      pcVar5 = "Minimum DMA buffer size too large for VDM\n";
      puVar6 = &DAT_00117cdc;
      for (iVar4 = 10; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = *(undefined4 *)pcVar5;
        pcVar5 = pcVar5 + 4;
        puVar6 = puVar6 + 1;
      }
      *(undefined2 *)puVar6 = *(undefined2 *)pcVar5;
      *(char *)((int)puVar6 + 2) = pcVar5[2];
      return 0;
    }
  }
  iVar1 = 0x7fffffff;
  for (iVar4 = 8; iVar4 <= DAT_00117de8 / 2; iVar4 = iVar4 * 2) {
    uVar3 = iVar4 - param_1[4] >> 0x1f;
    if ((int)((iVar4 - param_1[4] ^ uVar3) - uVar3) <= iVar1) {
      uVar3 = iVar4 - param_1[4] >> 0x1f;
      iVar1 = (iVar4 - param_1[4] ^ uVar3) - uVar3;
      unaff_EDI = iVar4;
    }
  }
  param_1[4] = unaff_EDI;
  if (unaff_EDI < (int)local_14) {
    param_1[4] = local_14;
  }
  if ((int)uVar2 < (int)param_1[4]) {
    param_1[4] = uVar2;
  }
  uVar2 = param_1[8];
  if (DAT_00117e28 != 0) {
    uVar2 = ((uVar2 >> 0xc) + 0xfff & 0xff000) << 0xc;
  }
  *(uint *)param_1[2] = uVar2;
  *(uint *)(param_1[2] + 4) = uVar2 + param_1[4];
  param_1[0xb] = (*(uint *)param_1[2] >> 0x10) * 0x10 + (*(uint *)param_1[2] & 0xffff);
  param_1[0xc] = (*(uint *)(param_1[2] + 4) >> 0x10) * 0x10 + (*(uint *)(param_1[2] + 4) & 0xffff);
  if (local_18 != 0) {
    iVar4 = 0;
    if (0 < (int)param_1[0x18]) {
      iVar1 = 0;
      do {
        *(undefined4 *)(param_1[0x17] + 4 + iVar1) = *(undefined4 *)(param_1[0x17] + 0x890 + iVar1);
        iVar4 = iVar4 + 1;
        iVar1 = iVar1 + 0x894;
      } while (iVar4 < (int)param_1[0x18]);
    }
    FUN_0008e3e2(param_1);
    FUN_0008e34f(param_1,0);
    FUN_0008e34f(param_1,1);
    if (param_1[0x15] == 0) {
      local_1e = *(undefined2 *)(param_1 + 6);
      local_20 = *(undefined2 *)(param_1 + 5);
      AIL_call_driver(*param_1,0x401,local_24,0);
      param_1[0x15] = 1;
    }
  }
  return 1;
}

/* ---- FUN_0007f990 @ 0x0007f990  size=249 ---- */
void __cdecl FUN_0007f990(int *param_1,undefined4 *param_2)

{
  int iVar1;
  short *psVar2;
  undefined4 *puVar3;
  int iVar4;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  int aiStack_28 [4];
  undefined1 local_18 [6];
  undefined2 local_12;
  
  iVar4 = DAT_00117e04;
  psVar2 = &local_30;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *(undefined4 *)psVar2 = *param_2;
    param_2 = param_2 + 1;
    psVar2 = (short *)((int)psVar2 + 4);
  }
  iVar1 = *(int *)(*param_1 + 0x10);
  if (*(short *)(iVar1 + 0x10) != 0) {
    psVar2 = (short *)((*(uint *)(iVar1 + 0xc) >> 0x10) * 0x10 + (*(uint *)(iVar1 + 0xc) & 0xffff));
    if (local_30 < 0) {
      local_30 = *psVar2;
    }
    if (local_2e < 0) {
      local_2e = psVar2[1];
    }
    if (local_2c < 0) {
      local_2c = psVar2[2];
    }
    if (local_2a < 0) {
      local_2a = psVar2[3];
    }
    iVar1 = 0;
    do {
      if (*(int *)((int)aiStack_28 + iVar1) < 0) {
        *(undefined4 *)((int)aiStack_28 + iVar1) = *(undefined4 *)((int)psVar2 + iVar1 + 8);
      }
      iVar1 = iVar1 + 4;
    } while (iVar1 != 0x10);
  }
  psVar2 = &local_30;
  puVar3 = (undefined4 *)(*(int *)(*param_1 + 0x10) + 0x16);
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar3 = *(undefined4 *)psVar2;
    psVar2 = (short *)((int)psVar2 + 4);
    puVar3 = puVar3 + 1;
  }
  if (iVar4 == 0) {
    local_12 = 1;
    iVar4 = *param_1;
  }
  else {
    local_12 = 3;
    iVar4 = *param_1;
  }
  AIL_call_driver(iVar4,0x304,local_18,0);
  return;
}

/* ---- FUN_0007fa90 @ 0x0007fa90  size=170 ---- */
void FUN_0007fa90(void)

{
  undefined4 *in_stack_00000004;
  
  if (in_stack_00000004[0x15] != 0) {
    AIL_call_driver(*in_stack_00000004,0x402,0,0);
    in_stack_00000004[0x15] = 0;
    FUN_0008e3e2(in_stack_00000004);
    FUN_0008e34f(in_stack_00000004,0);
    FUN_0008e34f(in_stack_00000004,1);
    AIL_delay(10);
  }
  AIL_release_timer_handle(in_stack_00000004[3]);
  FUN_00066880(in_stack_00000004[10],in_stack_00000004[8],in_stack_00000004[9]);
  FUN_00066810(in_stack_00000004[0x17],in_stack_00000004[0x18] * 0x894);
  FUN_00066810(in_stack_00000004[0x14],in_stack_00000004[0x13]);
  FUN_00066810(in_stack_00000004,0x8c);
  return;
}

/* ---- FUN_0007fb40 @ 0x0007fb40  size=1557 ---- */
int * __cdecl FUN_0007fb40(int param_1,undefined4 *param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  char *pcVar7;
  undefined4 *puVar8;
  char *pcVar9;
  undefined4 auStack_50 [6];
  ushort local_38;
  ushort local_36;
  ushort local_34;
  ushort local_32;
  int local_2c;
  uint local_28;
  int local_24;
  int local_20;
  undefined4 *local_1c;
  undefined4 *local_18;
  int local_14;
  int local_10;
  
  FUN_0007ee80();
  piVar1 = (int *)FUN_000667e0(0x8c);
  if (piVar1 == (int *)0x0) {
    pcVar7 = "Could not allocate memory for driver\n";
    puVar6 = &DAT_00117cdc;
    for (iVar4 = 9; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar6 = *(undefined4 *)pcVar7;
      pcVar7 = pcVar7 + 4;
      puVar6 = puVar6 + 1;
    }
    *(undefined2 *)puVar6 = *(undefined2 *)pcVar7;
  }
  else {
    *piVar1 = param_1;
    if (*(int *)(param_1 + 0x14) != 0) {
      pcVar7 = ".DIG driver required\n";
      puVar6 = &DAT_00117cdc;
      for (iVar4 = 5; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        puVar6 = puVar6 + 1;
      }
      *(undefined2 *)puVar6 = *(undefined2 *)pcVar7;
      FUN_00066810(piVar1,0x8c);
      return (int *)0x0;
    }
    AIL_call_driver(param_1,0x301,0,&local_38);
    piVar1[1] = (uint)local_32 * 0x10 + (uint)local_38;
    iVar4 = (uint)local_34 * 0x10 + (uint)local_36;
    piVar1[2] = iVar4;
    piVar1[0xe] = -1;
    piVar1[0x15] = 0;
    piVar1[0x16] = 0;
    piVar1[0x19] = 0;
    piVar1[0x1a] = 0x7f;
    piVar1[0xd] = iVar4 + 8;
    local_14 = 0;
    memset(&DAT_00117cc4,-1,0x18);
    if (param_2 != (undefined4 *)0x0) {
      puVar6 = param_2;
      puVar8 = &DAT_00117cc4;
      for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar8 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar8 = puVar8 + 1;
      }
      iVar4 = FUN_0007f990(piVar1,param_2);
      if (iVar4 != 0) {
        local_14 = 1;
        puVar6 = auStack_50;
        for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar6 = *param_2;
          param_2 = param_2 + 1;
          puVar6 = puVar6 + 1;
        }
      }
    }
    if (local_14 == 0) {
      local_18 = AIL_get_IO_environment();
      if (local_18 != (undefined4 *)0x0) {
        puVar6 = local_18;
        puVar8 = &DAT_00117cc4;
        for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar8 = *puVar6;
          puVar6 = puVar6 + 1;
          puVar8 = puVar8 + 1;
        }
        iVar4 = FUN_0007f990(piVar1,local_18);
        if (iVar4 != 0) {
          local_14 = 1;
          puVar6 = local_18;
          puVar8 = auStack_50;
          for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
            *puVar8 = *puVar6;
            puVar6 = puVar6 + 1;
            puVar8 = puVar8 + 1;
          }
        }
      }
    }
    if ((local_14 == 0) && (DAT_00117e24 == 1)) {
      local_10 = local_14;
      local_20 = local_14;
LAB_0007fd5b:
      iVar4 = *(int *)(*piVar1 + 0x10);
      if (local_10 < (int)(uint)*(ushort *)(iVar4 + 0x10)) {
        local_1c = (undefined4 *)
                   (local_20 +
                   (*(uint *)(iVar4 + 0xc) & 0xffff) + (*(uint *)(iVar4 + 0xc) >> 0x10) * 0x10);
        if (local_10 == 0) {
          puVar6 = local_1c;
          puVar8 = &DAT_00117cc4;
          for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
            *puVar8 = *puVar6;
            puVar6 = puVar6 + 1;
            puVar8 = puVar8 + 1;
          }
        }
        iVar4 = FUN_0007f990(piVar1,local_1c);
        if (iVar4 == 0) goto LAB_0007fd47;
        local_14 = 1;
        puVar6 = local_1c;
        puVar8 = auStack_50;
        for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar8 = *puVar6;
          puVar6 = puVar6 + 1;
          puVar8 = puVar8 + 1;
        }
      }
    }
    iVar4 = DAT_00117e28;
    if (local_14 == 0) {
      pcVar7 = "Digital sound hardware not found\n";
      puVar6 = &DAT_00117cdc;
      for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        puVar6 = puVar6 + 1;
      }
      *(undefined2 *)puVar6 = *(undefined2 *)pcVar7;
      FUN_00066810(piVar1,0x8c);
      return (int *)0x0;
    }
    puVar6 = auStack_50;
    puVar8 = &DAT_00117cc4;
    for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar8 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar8 = puVar8 + 1;
    }
    iVar5 = DAT_00117de8;
    if (iVar4 != 0) {
      iVar5 = 0x2000;
    }
    iVar4 = iVar5 + 0xf >> 0x1f;
    piVar1[10] = 0;
    do {
      iVar2 = FUN_00066840((int)((iVar5 + 0xf + iVar4 * -0x10) - (uint)(iVar4 << 3 < 0)) >> 4,
                           &local_24,&local_28,&local_2c);
      if (iVar2 == 0) {
        pcVar7 = "Could not allocate DMA buffers\n";
        puVar6 = &DAT_00117cdc;
        for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
          *puVar6 = *(undefined4 *)pcVar7;
          pcVar7 = pcVar7 + 4;
          puVar6 = puVar6 + 1;
        }
        FUN_00066810(piVar1,0x8c);
        return (int *)0x0;
      }
      if (piVar1[10] != 0) {
        FUN_00066880(piVar1[10],piVar1[8],piVar1[9]);
      }
      piVar1[10] = local_24;
      piVar1[8] = local_28;
      piVar1[9] = local_2c;
    } while ((local_28 >> 0xc & 0xf0000) != (((local_28 >> 0xc) + iVar5) - 1 & 0xf0000));
    iVar4 = FUN_0007f510(piVar1);
    if (iVar4 == 0) {
      FUN_00066880(piVar1[10],piVar1[8],piVar1[9]);
      FUN_00066810(piVar1,0x8c);
      return (int *)0x0;
    }
    AIL_call_driver(*piVar1,0x305,0,0);
    *(undefined4 *)(*piVar1 + 0x18) = 1;
    piVar1[0x12] = piVar1[4] / (piVar1[0xf] * piVar1[0x10]);
    piVar1[0x11] = piVar1[4] / piVar1[0x10];
    iVar4 = (piVar1[4] / piVar1[0x10]) * 4;
    piVar1[0x13] = iVar4;
    iVar5 = FUN_000667e0(iVar4);
    piVar1[0x14] = iVar5;
    iVar4 = DAT_00117df0;
    if (iVar5 == 0) {
      pcVar7 = "Could not allocate build buffer\n";
      pcVar9 = (char *)&DAT_00117cdc;
      for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
        *(undefined4 *)pcVar9 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        pcVar9 = pcVar9 + 4;
      }
      *pcVar9 = *pcVar7;
      if (*(int *)(param_1 + 0x1c) != -1) {
        AIL_restore_USE16_ISR(*(int *)(param_1 + 0x1c));
      }
      AIL_call_driver(*piVar1,0x306,0,0);
      *(undefined4 *)(*piVar1 + 0x18) = 0;
      FUN_00066880(piVar1[10],piVar1[8],piVar1[9]);
      FUN_00066810(piVar1,0x8c);
      return (int *)0x0;
    }
    piVar1[0x18] = DAT_00117df0;
    iVar4 = FUN_000667e0(iVar4 * 0x894);
    piVar1[0x17] = iVar4;
    if (iVar4 == 0) {
      pcVar7 = "Could not allocate SAMPLE structures\n";
      puVar6 = &DAT_00117cdc;
      for (iVar4 = 9; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        puVar6 = puVar6 + 1;
      }
      *(undefined2 *)puVar6 = *(undefined2 *)pcVar7;
      if (*(int *)(param_1 + 0x1c) != -1) {
        AIL_restore_USE16_ISR(*(int *)(param_1 + 0x1c));
      }
      AIL_call_driver(*piVar1,0x306,0,0);
      *(undefined4 *)(*piVar1 + 0x18) = 0;
      FUN_00066880(piVar1[10],piVar1[8],piVar1[9]);
      FUN_00066810(piVar1[0x14],piVar1[0x13]);
      FUN_00066810(piVar1,0x8c);
      return (int *)0x0;
    }
    iVar4 = 0;
    if (0 < piVar1[0x18]) {
      iVar5 = 0;
      do {
        *(undefined4 *)(piVar1[0x17] + 4 + iVar5) = 1;
        *(int **)(piVar1[0x17] + iVar5) = piVar1;
        iVar4 = iVar4 + 1;
        iVar5 = iVar5 + 0x894;
      } while (iVar4 < piVar1[0x18]);
    }
    uVar3 = AIL_register_timer(FUN_0007f2e0);
    piVar1[3] = uVar3;
    if (uVar3 == 0xffffffff) {
      pcVar7 = "Out of timer handles\n";
      puVar6 = &DAT_00117cdc;
      for (iVar4 = 5; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar6 = *(undefined4 *)pcVar7;
        pcVar7 = pcVar7 + 4;
        puVar6 = puVar6 + 1;
      }
      *(undefined2 *)puVar6 = *(undefined2 *)pcVar7;
      if (*(int *)(param_1 + 0x1c) != -1) {
        AIL_restore_USE16_ISR(*(int *)(param_1 + 0x1c));
      }
      AIL_call_driver(*piVar1,0x306,0,0);
      *(undefined4 *)(*piVar1 + 0x18) = 0;
      FUN_00066880(piVar1[10],piVar1[8],piVar1[9]);
      FUN_00066810(piVar1[0x17],piVar1[0x18] * 0x894);
      FUN_00066810(piVar1[0x14],piVar1[0x13]);
      FUN_00066810(piVar1,0x8c);
      return (int *)0x0;
    }
    AIL_set_timer_user(uVar3,piVar1);
    AIL_set_timer_frequency(piVar1[3],ail_preferences);
    AIL_start_timer(piVar1[3]);
    *(code **)(*piVar1 + 0x24) = FUN_0007fa90;
    *(int **)(*piVar1 + 0x28) = piVar1;
    FUN_0008e3e2(piVar1);
    FUN_0008e34f(piVar1,0);
    FUN_0008e34f(piVar1,1);
  }
  return piVar1;
LAB_0007fd47:
  local_20 = local_20 + 0x18;
  local_10 = local_10 + 1;
  goto LAB_0007fd5b;
}
