/* ==================================================================
 * src_reconstructed/game/misc/batch_049fd0_04b710.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00049fd0@00049fd0, FUN_0004a040@0004a040, FUN_0004a100@0004a100, FUN_0004a220@0004a220, FUN_0004a3d0@0004a3d0, FUN_0004a3e0@0004a3e0, FUN_0004a420@0004a420, FUN_0004a430@0004a430, FUN_0004a460@0004a460, FUN_0004a5e0@0004a5e0, FUN_0004a6d0@0004a6d0, FUN_0004a720@0004a720, FUN_0004aaa0@0004aaa0, FUN_0004abe0@0004abe0, FUN_0004ad80@0004ad80, FUN_0004add0@0004add0, FUN_0004ade0@0004ade0, FUN_0004ae40@0004ae40, FUN_0004af70@0004af70, FUN_0004afd0@0004afd0, FUN_0004afe0@0004afe0, FUN_0004b000@0004b000, FUN_0004b420@0004b420, FUN_0004b4f0@0004b4f0, FUN_0004b710@0004b710
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00049fd0 @ 0x00049fd0  size=112 ---- */
void FUN_00049fd0(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_2 + 0x3f);
  if (((((*(ushort *)(param_2 + 0x1c) & 4) != 0) && (*(short *)(param_2 + 0x20) != 0)) &&
      (*(char *)(param_1 + 0x1f) != '\0')) && ((*(ushort *)(iVar1 + 0x29) & 0x40) == 0)) {
    play_sfx(0xec2,1);
    ship_add_crew(iVar1,'\x01');
  }
  *(undefined1 *)(param_1 + 0x1f) = 0;
  *(undefined2 *)(param_1 + 0x20) = 0;
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0xd0;
  return;
}

/* ---- FUN_0004a040 @ 0x0004a040  size=190 ---- */
undefined4 FUN_0004a040(int param_1,undefined4 *param_2)

{
  byte bVar1;
  int iVar2;
  undefined4 *puVar3;
  int local_24;
  undefined4 local_20;
  uint local_1c;
  uint local_18;
  ushort local_14;
  undefined2 local_12;
  byte local_10 [4];
  
  bVar1 = *(byte *)(param_1 + 0x1e);
  local_10[0] = bVar1;
  iVar2 = FUN_00049660(param_1,(char *)local_10);
  if (0 < iVar2) {
    local_10[0] = bVar1 + (char)iVar2;
  }
  *(undefined4 *)(param_1 + 0x43) = 0;
  local_24 = *(int *)(param_1 + 0x37);
  local_20 = *(undefined4 *)(param_1 + 0x3b);
  local_1c = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_10[0] + 0x40) & 0xff) * 4) *
                   0x2940000) >> 0x10 |
             (int)((ulonglong)
                   ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_10[0] + 0x40) & 0xff) * 4) *
                   0x2940000) >> 0x20) << 0x10;
  local_18 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_10[0] * 4) * 0x2940000) >> 0x10 |
             (int)((ulonglong)
                   ((longlong)*(int *)(&DAT_000c2220 + (uint)local_10[0] * 4) * 0x2940000) >> 0x20)
             << 0x10;
  local_14 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_10[1] = 0xe;
  local_12 = 0xf;
  puVar3 = weapon_spawn_laser(&local_24);
  *param_2 = puVar3;
  return CONCAT31((int3)((uint)puVar3 >> 8),1);
}

/* ---- FUN_0004a100 @ 0x0004a100  size=28 ---- */
void FUN_0004a100(undefined4 *param_1,int param_2,int param_3)

{
  uint *puVar1;
  int iVar2;
  bool bVar3;
  uint uVar4;
  int iVar5;
  undefined2 uStack_10;
  
  iVar2 = *(int *)((int)param_1 + 0x3f);
  *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 4;
  *(undefined1 *)(param_2 + 7) = 2;
  FUN_00048c00(param_1,param_2,param_3);
  if (*(char *)(iVar2 + 0x1a) != '\0') goto LAB_0004a1fe;
  puVar1 = (uint *)(param_2 + 0x10);
  *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xef;
  uVar4 = *puVar1;
  if ((uVar4 == 0) || (6 < *(ushort *)(param_2 + 0x15))) goto LAB_0004a1fe;
  iVar5 = *(int *)(uVar4 + 0x3f);
  uStack_10 = *(ushort *)(iVar5 + 0x29) & 4;
  if (uStack_10 == 0) {
LAB_0004a170:
    if ((*(ushort *)(iVar5 + 0x29) & 8) != 0) {
      uVar4 = entity_get_sprite_set_idx(*puVar1);
      if ((char)uVar4 == *(char *)(iVar5 + 0x4d)) goto LAB_0004a18b;
    }
    bVar3 = false;
  }
  else {
    uVar4 = entity_get_sprite_set_idx(uVar4);
    if ((char)uVar4 != *(char *)(iVar5 + 0x4c)) goto LAB_0004a170;
LAB_0004a18b:
    bVar3 = true;
  }
  uStack_10 = *(ushort *)(*puVar1 + 0x1c) & 4;
  if ((uStack_10 == 0) &&
     ((!bVar3 ||
      ((*(short *)(param_2 + 0x15) != 1 && ((*(ushort *)(*puVar1 + 0x1c) >> 8 & 0x40) == 0)))))) {
    iVar5 = FUN_000480a0((undefined4 *)*puVar1,param_1,3,0);
    if ((short)iVar5 == 0) goto LAB_0004a1fe;
  }
  uVar4 = melee_rand('\0');
  if ((uVar4 & 3) == 0) {
    *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xe0 | 0x10;
  }
LAB_0004a1fe:
  if (*(char *)(iVar2 + 0x2d) < '\a') {
    *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xf7;
  }
  return;
}

/* ---- FUN_0004a220 @ 0x0004a220  size=431 ---- */
void FUN_0004a220(uint param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  char cVar4;
  ushort uVar5;
  uint uVar6;
  undefined4 uVar7;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(param_1 + 0x1c) & 0x40) == 0) {
    if (*(char *)(param_1 + 0x25) == '\0') {
      vec_zero((undefined1 *)(param_1 + 0x26));
      *(byte *)(iVar1 + 0x17) = *(byte *)(iVar1 + 0x17) & 0x7f;
    }
    if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
      cVar4 = ship_add_energy(iVar1,-3);
      if (cVar4 != '\0') {
        vec_zero((undefined1 *)(param_1 + 0x26));
        *(byte *)(iVar1 + 0x17) = *(byte *)(iVar1 + 0x17) & 0x70;
        *(undefined2 *)(param_1 + 0x20) = 5;
        *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) | 0x460;
        entity_set_sprite_set(param_1,(uint)*(byte *)(iVar1 + 0x4d));
        play_sfx(*(ushort *)(iVar1 + 0x54),1);
        *(undefined1 *)(iVar1 + 0x1a) = DAT_000c2dd7;
        return;
      }
    }
  }
  else {
    uVar6 = entity_get_sprite_set_idx(param_1);
    if ((char)uVar6 == *(char *)(iVar1 + 0x4d)) {
      *(char *)(iVar1 + 0x19) = *(char *)(iVar1 + 0x19) + '\x01';
      *(char *)(iVar1 + 0x1b) = *(char *)(iVar1 + 0x1b) + '\x01';
      *(char *)(iVar1 + 0x1a) = *(char *)(iVar1 + 0x1a) + '\x01';
      *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + '\x01';
      *(char *)(param_1 + 0x25) = *(char *)(param_1 + 0x25) + '\x01';
      if (*(short *)(param_1 + 0x20) == 1) {
        *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0xfbb7;
        *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 8;
        entity_set_sprite_set(param_1,(uint)*(byte *)(iVar1 + 0x4b));
      }
      else {
        uVar5 = *(short *)(param_1 + 0x20) - 1;
        if (uVar5 < 2) {
          entity_prev_frame(param_1);
          *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
          return;
        }
        if (2 < uVar5) {
          entity_next_frame(param_1);
          *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
          return;
        }
        uVar2 = *(undefined4 *)(param_1 + 0x2f);
        uVar3 = *(undefined4 *)(param_1 + 0x33);
        do {
          do {
            uVar6 = melee_rand('\x01');
            *(int *)(param_1 + 0x2f) = (int)(short)uVar6 % 10000 << 0x10;
            uVar6 = melee_rand('\x01');
            *(int *)(param_1 + 0x33) = (int)(short)uVar6 % 10000 << 0x10;
            uVar7 = FUN_00050550(param_1);
          } while ((char)uVar7 != '\0');
          uVar7 = FUN_00050700(param_1);
        } while ((char)uVar7 != '\0');
        *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(param_1 + 0x2f);
        *(undefined4 *)(param_1 + 0x2f) = uVar2;
        *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(param_1 + 0x33);
        *(undefined4 *)(param_1 + 0x33) = uVar3;
      }
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
    }
  }
  return;
}

/* ---- FUN_0004a3d0 @ 0x0004a3d0  size=16 ---- */
undefined4 FUN_0004a3d0(char param_1)

{
  if (param_1 != '\0') {
    return 0xc;
  }
  return 6;
}

/* ---- FUN_0004a3e0 @ 0x0004a3e0  size=36 ---- */
void FUN_0004a3e0(int param_1)

{
  undefined4 uVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x28) = 2;
  uVar1 = FUN_0004a3d0('\x01');
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2b) = (char)uVar1;
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2c) = (char)uVar1;
  return;
}

/* ---- FUN_0004a420 @ 0x0004a420  size=16 ---- */
void FUN_0004a420(int param_1,byte param_2,undefined4 param_3,char param_4)

{
  byte bVar1;
  char *pcVar3;
  int unaff_EBP;
  byte *unaff_EDI;
  byte in_CF;
  byte bVar2;
  
  bVar1 = *unaff_EDI;
  bVar2 = *unaff_EDI;
  *unaff_EDI = (bVar2 - param_2) - in_CF;
  pcVar3 = (char *)(param_1 + 0x808d14 + (uint)(bVar1 < param_2 || (byte)(bVar2 - param_2) < in_CF))
  ;
  *pcVar3 = *pcVar3 + (char)pcVar3;
  *(char *)(unaff_EBP + -0x2474ffae) = *(char *)(unaff_EBP + -0x2474ffae) + param_4;
  if (pcVar3[0x23] != '\0') {
    pcVar3[0x23] = pcVar3[0x23] + -1;
    return;
  }
  entity_next_frame((int)pcVar3);
  pcVar3[0x23] = pcVar3[0x25];
  pcVar3[0x1c] = pcVar3[0x1c] | 0x20;
  return;
}

/* ---- FUN_0004a430 @ 0x0004a430  size=41 ---- */
void FUN_0004a430(int param_1)

{
  if (*(char *)(param_1 + 0x23) != '\0') {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
    return;
  }
  entity_next_frame(param_1);
  *(undefined1 *)(param_1 + 0x23) = *(undefined1 *)(param_1 + 0x25);
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  return;
}

/* ---- FUN_0004a460 @ 0x0004a460  size=371 ---- */
void FUN_0004a460(int param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  undefined4 *puVar9;
  int iVar10;
  uint uVar11;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  iVar3 = *(int *)(iVar2 + 0x12);
  *(undefined1 *)(iVar2 + 0x1a) = *(undefined1 *)(param_1 + 0x23);
  if (iVar3 != 0) {
    uVar5 = coord_delta_wrap_x(*(int *)(param_1 + 0x2f) - *(int *)(iVar3 + 0x2f));
    uVar6 = coord_delta_wrap_y(*(int *)(param_1 + 0x33) - *(int *)(iVar3 + 0x33));
    iVar10 = (int)((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f)) >> 0x10;
    iVar7 = (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) >> 0x10;
    uVar11 = iVar10 * iVar10 + iVar7 * iVar7;
    uVar8 = melee_rand('\0');
    if (((uint)(int)(short)uVar8 / 0x147 < 0x59) && (0x30ff < uVar11)) {
      puVar9 = melee_object_new("CHMMR LASER ION SPOTS");
      uVar1 = *(ushort *)(param_1 + 0x1c);
      *(undefined1 *)((int)puVar9 + 0x23) = 0;
      *(undefined1 *)((int)puVar9 + 0x25) = 0;
      *(undefined2 *)(puVar9 + 8) = 9;
      *(ushort *)(puVar9 + 7) = uVar1 & 3 | 0x548;
      *(undefined1 *)((int)puVar9 + 0x22) = 3;
      uVar5 = vec_angle_from_xy(uVar6,uVar5);
      iVar7 = isqrt32(uVar11);
      uVar6 = melee_rand('\0');
      iVar7 = ((uint)(int)(short)uVar6 % (iVar7 - 0x6fU) + 0x70) * 0x10000;
      lVar4 = (longlong)iVar7 *
              (longlong)
              *(int *)(&DAT_000c2220 + ((ushort)(((ushort)uVar5 & 0xff) + 0x40) & 0xff) * 4);
      *(uint *)((int)puVar9 + 0x2f) =
           *(int *)(iVar3 + 0x2f) + ((uint)lVar4 >> 0x10 | (int)((ulonglong)lVar4 >> 0x20) << 0x10);
      lVar4 = (longlong)iVar7 * (longlong)*(int *)(&DAT_000c2220 + (uVar5 & 0xff) * 4);
      iVar3 = *(int *)(iVar3 + 0x33);
      puVar9[3] = FUN_0004a430;
      *(int *)((int)puVar9 + 0x3f) = iVar2;
      *(uint *)((int)puVar9 + 0x33) =
           iVar3 + ((uint)lVar4 >> 0x10 | (int)((ulonglong)lVar4 >> 0x20) << 0x10);
      entity_set_class((int)puVar9,4);
      entity_set_sprite_set((int)puVar9,0x12);
      melee_object_append((int)puVar9);
    }
  }
  return;
}

/* ---- FUN_0004a5e0 @ 0x0004a5e0  size=227 ---- */
undefined4 FUN_0004a5e0(int param_1,int *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int local_34;
  undefined4 local_30;
  uint local_2c;
  uint local_28;
  ushort local_24;
  undefined2 local_22;
  byte local_20;
  undefined1 local_1f;
  undefined4 local_1c;
  undefined1 uStack_18;
  
  local_1c = _FUN_0004a420;
  uStack_18 = uRam0004a424;
  iVar1 = *(int *)(param_1 + 0x3f);
  local_20 = *(byte *)(param_1 + 0x1e);
  local_34 = *(int *)(param_1 + 0x37);
  local_30 = *(undefined4 *)(param_1 + 0x3b);
  local_2c = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_20 + 0x40) & 0xff) * 4) *
                   0x3840000) >> 0x10 |
             (int)((ulonglong)
                   ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_20 + 0x40) & 0xff) * 4) *
                   0x3840000) >> 0x20) << 0x10;
  local_28 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_20 * 4) * 0x3840000) >> 0x10 |
             (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_20 * 4) * 0x3840000)
                  >> 0x20) << 0x10;
  local_24 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_22 = 0x1e;
  local_1f = *(undefined1 *)((int)&local_1c + (int)*(char *)(iVar1 + 0x1a));
  puVar2 = weapon_spawn_laser(&local_34);
  *param_2 = (int)puVar2;
  *(undefined1 *)((int)puVar2 + 0x22) = 2;
  *(code **)(*param_2 + 0x18) = FUN_0004a460;
  *(char *)(*param_2 + 0x23) = (char)((*(char *)(iVar1 + 0x1a) + 1) % 5);
  return 1;
}

/* ---- FUN_0004a6d0 @ 0x0004a6d0  size=11 ---- */
void FUN_0004a6d0(undefined4 *param_1,int *param_2,int param_3)

{
  int iVar1;
  
  FUN_00048c00(param_1,(int)param_2,param_3);
  iVar1 = *(int *)((int)param_1 + 0x3f);
  *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & 0xef;
  if ((((*(char *)(iVar1 + 0x1a) == '\0') && (*param_2 != 0)) &&
      ((*(byte *)(iVar1 + 0x16) & 8) == 0)) &&
     ((0xc < *(ushort *)((int)param_2 + 5) &&
      (0x80 < (byte)((*(char *)((int)param_1 + 0x26) - (*(char *)(*param_2 + 0x26) + -0x80)) + 0x40U
                    ))))) {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 0x10;
  }
  return;
}

/* ---- FUN_0004a720 @ 0x0004a720  size=888 ---- */
void FUN_0004a720(int param_1)

{
  ushort uVar1;
  longlong lVar2;
  longlong lVar3;
  char cVar4;
  int iVar5;
  undefined4 *puVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  uint local_3c;
  uint local_38;
  undefined4 local_34;
  int local_30;
  int local_2c;
  int local_28;
  char local_24 [4];
  byte local_20;
  char local_1c;
  
  local_28 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(local_28 + 0x17) & 8) != 0) {
    iVar5 = melee_object_last();
    if (((iVar5 != param_1) &&
        ((*(ushort *)(iVar5 + 0x1c) & 3) == (*(ushort *)(param_1 + 0x1c) & 3))) &&
       ((*(ushort *)(iVar5 + 0x1c) & 8) != 0)) {
      cVar4 = entity_get_class(iVar5);
      if ((cVar4 == '\x02') && ((*(byte *)(local_28 + 0x1a) & 1) == 0)) {
        puVar6 = melee_object_new("CHMMR MUZZLE FLASH");
        uVar1 = *(ushort *)(param_1 + 0x1c);
        *(undefined2 *)(puVar6 + 8) = 1;
        *(ushort *)(puVar6 + 7) = uVar1 & 3 | 0x548;
        *(undefined4 *)((int)puVar6 + 0x2f) = *(undefined4 *)(param_1 + 0x37);
        *(undefined4 *)((int)puVar6 + 0x33) = *(undefined4 *)(param_1 + 0x3b);
        entity_set_sprite_set((int)puVar6,0x11);
        *(undefined1 *)((int)puVar6 + 0x1e) = *(undefined1 *)(param_1 + 0x1e);
        *(int *)((int)puVar6 + 0x3f) = local_28;
        entity_set_class((int)puVar6,4);
        melee_object_append((int)puVar6);
      }
    }
  }
  if ((*(ushort *)(local_28 + 0x17) & 0x10) != 0) {
    cVar4 = ship_add_energy(local_28,-1);
    if (cVar4 != '\0') {
      play_sfx(0xe7e,1);
      local_24[0] = '\0';
      iVar5 = FUN_00049660(param_1,local_24);
      if ((-1 < iVar5) && (iVar5 = *(int *)(param_1 + 0x43), *(byte *)(iVar5 + 0x22) + 1 < 0x65)) {
        local_20 = *(byte *)(param_1 + 0x1e);
        local_38 = (((uint)((longlong)
                            *(int *)(&DAT_000c2220 + ((ushort)(local_20 + 0x40) & 0xff) * 4) *
                           0x1740000) >> 0x10 |
                    (int)((ulonglong)
                          ((longlong)
                           *(int *)(&DAT_000c2220 + ((ushort)(local_20 + 0x40) & 0xff) * 4) *
                          0x1740000) >> 0x20) << 0x10) + *(int *)(param_1 + 0x37)) -
                   *(int *)(iVar5 + 0x37);
        local_3c = (((uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_20 * 4) * 0x1740000) >>
                     0x10 | (int)((ulonglong)
                                  ((longlong)*(int *)(&DAT_000c2220 + (uint)local_20 * 4) *
                                  0x1740000) >> 0x20) << 0x10) + *(int *)(param_1 + 0x3b)) -
                   *(int *)(iVar5 + 0x3b);
        local_38 = coord_delta_wrap_x(local_38);
        local_3c = coord_delta_wrap_y(local_3c);
        uVar7 = vec_angle_from_xy(local_3c,local_38);
        local_20 = (byte)uVar7;
        iVar8 = (int)(0x18 / (ulonglong)(longlong)(int)(uint)*(byte *)(iVar5 + 0x22)) << 0x10;
        lVar2 = (longlong)iVar8 * (longlong)*(int *)(&DAT_000c2220 + (uVar7 & 0xff) * 4);
        lVar3 = (longlong)iVar8 *
                (longlong)
                *(int *)(&DAT_000c2220 + ((ushort)((short)(uVar7 & 0xff) + 0x40) & 0xff) * 4);
        vec_add((undefined1 *)(iVar5 + 0x26),
                (uint)lVar3 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10,
                (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10);
        vec_get(iVar5 + 0x26,&local_38,&local_3c);
        local_34 = *(undefined4 *)(iVar5 + 0x3f);
        local_2c = 0;
        local_1c = ' ';
        local_30 = 0;
        do {
          puVar6 = melee_object_new("CHMMR TRACTOR BEAM");
          uVar1 = *(ushort *)(iVar5 + 0x1c);
          *(undefined2 *)(puVar6 + 8) = 0;
          *(ushort *)(puVar6 + 7) = uVar1 & 3 | 0x1540;
          *(undefined4 *)((int)puVar6 + 0x2f) = *(undefined4 *)(iVar5 + 0x37);
          *(undefined4 *)((int)puVar6 + 0x33) = *(undefined4 *)(iVar5 + 0x3b);
          lVar2 = (longlong)((int)*(short *)(&DAT_000c2e66 + local_30) << 0x10) *
                  (longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_20 + 0x40) & 0xff) * 4);
          *(int *)((int)puVar6 + 0x2f) =
               *(int *)((int)puVar6 + 0x2f) +
               ((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10);
          lVar2 = (longlong)((int)*(short *)(&DAT_000c2e66 + local_30) << 0x10) *
                  (longlong)*(int *)(&DAT_000c2220 + (uint)local_20 * 4);
          *(int *)((int)puVar6 + 0x33) =
               *(int *)((int)puVar6 + 0x33) +
               ((uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10);
          *(undefined4 *)((int)puVar6 + 0x37) = *(undefined4 *)((int)puVar6 + 0x2f);
          *(undefined4 *)((int)puVar6 + 0x3b) = *(undefined4 *)((int)puVar6 + 0x33);
          *(undefined4 *)((int)puVar6 + 0x3f) = local_34;
          vec_set_xy((undefined1 *)((int)puVar6 + 0x26),local_38,local_3c);
          entity_set_class((int)puVar6,3);
          entity_set_color((int)puVar6,local_1c);
          puVar6[0x13] = *(undefined4 *)(iVar5 + 0x4c);
          iVar9 = local_30 + 2;
          *(undefined1 *)((int)puVar6 + 0x1e) = *(undefined1 *)(iVar5 + 0x1e);
          iVar8 = melee_object_first();
          local_30 = iVar9;
          melee_object_insert_before((int)puVar6,iVar8);
          local_1c = local_1c + '\x01';
          local_2c = local_2c + 1;
        } while (local_2c < 5);
      }
    }
  }
  *(undefined1 *)(local_28 + 0x1a) = 0;
  return;
}

/* ---- FUN_0004aaa0 @ 0x0004aaa0  size=313 ---- */
void FUN_0004aaa0(int param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  *(short *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) + 1;
  entity_next_frame(param_1);
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  iVar5 = *(int *)(param_1 + 0x3f);
  *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + '\x04';
  iVar6 = *(int *)(iVar5 + 0x12);
  if (iVar6 != 0) {
    *(byte *)(iVar5 + 0x29) = *(byte *)(iVar5 + 0x29) | 0x10;
    iVar5 = *(int *)(&DAT_000c2220 + (uint)*(byte *)(param_1 + 0x23) * 4);
    iVar1 = *(int *)(iVar6 + 0x3b);
    iVar2 = *(int *)(param_1 + 0x33);
    uVar3 = coord_delta_wrap_x((((uint)((longlong)
                                        *(int *)(&DAT_000c2220 +
                                                ((ushort)(*(byte *)(param_1 + 0x23) + 0x40) & 0xff)
                                                * 4) * 0x1000000) >> 0x10 |
                                (int)((ulonglong)
                                      ((longlong)
                                       *(int *)(&DAT_000c2220 +
                                               ((ushort)(*(byte *)(param_1 + 0x23) + 0x40) & 0xff) *
                                               4) * 0x1000000) >> 0x20) << 0x10) +
                               *(int *)(iVar6 + 0x37)) - *(int *)(param_1 + 0x2f));
    uVar4 = coord_delta_wrap_y((((uint)((longlong)iVar5 * 0x1000000) >> 0x10 |
                                (int)((ulonglong)((longlong)iVar5 * 0x1000000) >> 0x20) << 0x10) +
                               iVar1) - iVar2);
    iVar6 = (int)((uVar3 ^ (int)uVar3 >> 0x1f) - ((int)uVar3 >> 0x1f)) >> 0x10;
    iVar5 = (int)((uVar4 ^ (int)uVar4 >> 0x1f) - ((int)uVar4 >> 0x1f)) >> 0x10;
    if (0x6400 < (uint)(iVar5 * iVar5 + iVar6 * iVar6)) {
      uVar3 = vec_angle_from_xy(uVar4,uVar3);
      uVar4 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uVar3 & 0xff) * 4) * 0xa00000) >> 0x10 |
              (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uVar3 & 0xff) * 4) * 0xa00000)
                   >> 0x20) << 0x10;
      uVar3 = (uint)((longlong)
                     *(int *)(&DAT_000c2220 + ((ushort)((short)(uVar3 & 0xff) + 0x40) & 0xff) * 4) *
                    0xa00000) >> 0x10 |
              (int)((ulonglong)
                    ((longlong)
                     *(int *)(&DAT_000c2220 + ((ushort)((short)(uVar3 & 0xff) + 0x40) & 0xff) * 4) *
                    0xa00000) >> 0x20) << 0x10;
    }
    vec_set_xy((undefined1 *)(param_1 + 0x26),uVar3,uVar4);
  }
  return;
}

/* ---- FUN_0004abe0 @ 0x0004abe0  size=411 ---- */
void FUN_0004abe0(int param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  undefined4 *puVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int local_48;
  undefined4 local_44;
  int local_40;
  int local_3c;
  ushort local_38;
  undefined2 local_36;
  undefined1 local_34;
  undefined1 local_33;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  uint local_20;
  byte local_1c;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  local_24 = 0x181;
  local_28 = 0;
  local_1c = 0xff;
  local_30 = *(int *)(param_1 + 0x43);
  iVar3 = *(int *)(iVar2 + 0x12);
  iVar10 = *(int *)(param_1 + 4);
  while (iVar4 = iVar10, iVar4 != 0) {
    if (iVar4 == 0) {
      iVar10 = 0;
    }
    else {
      iVar10 = *(int *)(iVar4 + 4);
    }
    uVar1 = *(ushort *)(iVar4 + 0x1c);
    if (((uVar1 | *(ushort *)(iVar3 + 0x1c)) & 3) == 3) {
      local_20 = uVar1 & 0x50;
      if ((((((short)local_20 == 0) &&
            (uVar1 = *(ushort *)(iVar3 + 0x1c) & uVar1, (uVar1 & 0x80) == 0)) &&
           (((uVar1 & 0x100) == 0 || (*(int *)(iVar3 + 0x3f) != *(int *)(iVar4 + 0x3f))))) &&
          (((*(char *)(iVar3 + 0x22) != '\0' || (*(char *)(iVar4 + 0x22) != '\0')) &&
           (uVar8 = *(int *)(iVar4 + 0x37) - *(int *)(local_30 + 0x37),
           uVar5 = *(int *)(iVar4 + 0x3b) - *(int *)(local_30 + 0x3b), uVar9 = (int)uVar8 >> 0x1f,
           iVar11 = (int)((uVar8 ^ uVar9) - uVar9) >> 0x10, uVar8 = (int)uVar5 >> 0x1f,
           iVar6 = (int)((uVar5 ^ uVar8) - uVar8) >> 0x10, iVar6 = iVar6 * iVar6 + iVar11 * iVar11,
           iVar6 < 0x24001)))) &&
         ((*(byte *)(iVar4 + 0x1f) < local_1c ||
          ((*(byte *)(iVar4 + 0x1f) == local_1c && (iVar6 < local_24)))))) {
        local_1c = *(byte *)(iVar4 + 0x1f);
        local_24 = iVar6;
        local_28 = iVar4;
      }
    }
  }
  if (local_28 != 0) {
    local_48 = *(int *)(local_30 + 0x37);
    local_44 = *(undefined4 *)(local_30 + 0x3b);
    local_34 = 0;
    local_40 = *(int *)(local_28 + 0x37) - *(int *)(local_30 + 0x37);
    local_3c = *(int *)(local_28 + 0x3b) - *(int *)(local_30 + 0x3b);
    local_33 = 0x4d;
    local_38 = *(ushort *)(local_30 + 0x1c) & 3 | 0x100;
    local_36 = 0;
    local_2c = iVar2;
    puVar7 = weapon_spawn_laser(&local_48);
    *(undefined4 *)((int)puVar7 + 0x43) = 0;
    *(int *)((int)puVar7 + 0x3f) = iVar2;
    melee_object_append((int)puVar7);
    *(undefined1 *)(local_30 + 0x25) = 2;
  }
  return;
}

/* ---- FUN_0004ad80 @ 0x0004ad80  size=76 ---- */
void FUN_0004ad80(int param_1)

{
  ushort uVar1;
  undefined4 *puVar2;
  
  if ((*(char *)(param_1 + 0x25) == '\0') && (*(short *)(param_1 + 0x20) != 0)) {
    puVar2 = melee_object_new("CHMMR SPAWN POINT DEFENSE");
    melee_object_append((int)puVar2);
    uVar1 = *(ushort *)(param_1 + 0x1c);
    puVar2[6] = FUN_0004abe0;
    *(int *)((int)puVar2 + 0x43) = param_1;
    *(ushort *)(puVar2 + 7) = uVar1 & 3 | 0x448;
    *(undefined4 *)((int)puVar2 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
    return;
  }
  *(char *)(param_1 + 0x25) = *(char *)(param_1 + 0x25) + -1;
  return;
}

/* ---- FUN_0004add0 @ 0x0004add0  size=3 ---- */
void FUN_0004add0(void)

{
  return;
}

/* ---- FUN_0004ade0 @ 0x0004ade0  size=96 ---- */
void FUN_0004ade0(int param_1)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)(*(int *)(param_1 + 0x3f) + 0x29);
  *pbVar1 = *pbVar1 & 0xef;
  pbVar1 = (byte *)(*(int *)(param_1 + 0x3f) + 0x2a);
  *pbVar1 = *pbVar1 & 0xdf;
  *(undefined2 *)(param_1 + 0x20) = 4;
  *(undefined1 *)(param_1 + 0x23) = 1;
  *(undefined1 *)(param_1 + 0x25) = 0;
  *(ushort *)(param_1 + 0x1c) = *(ushort *)(param_1 + 0x1c) & 0xfb8f | 0x460;
  entity_set_class(param_1,0);
  *(code **)(param_1 + 0xc) = FUN_0004a430;
  *(undefined4 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined4 *)(param_1 + 0x14) = 0;
  return;
}

/* ---- FUN_0004ae40 @ 0x0004ae40  size=300 ---- */
void FUN_0004ae40(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  byte bVar5;
  undefined4 *puVar6;
  uint uVar7;
  int iVar8;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  iVar2 = *(int *)(iVar1 + 0x12);
  if (iVar2 != 0) {
    iVar8 = 1;
    do {
      puVar6 = melee_object_new("CHMMR ZAPSAT");
      *(ushort *)(puVar6 + 7) = *(ushort *)(iVar2 + 0x1c) & 3 | 0x508;
      *(undefined2 *)(puVar6 + 8) = 2;
      *(undefined1 *)((int)puVar6 + 0x1f) = 10;
      bVar5 = (byte)((longlong)iVar8 / 3);
      *(undefined1 *)((int)puVar6 + 0x22) = 10;
      *(byte *)((int)puVar6 + 0x23) = bVar5;
      *(uint *)((int)puVar6 + 0x2f) =
           *(int *)(iVar2 + 0x37) +
           ((uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar5 + 0x40) & 0xff) * 4) *
                  0x1000000) >> 0x10 |
           (int)((ulonglong)
                 ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar5 + 0x40) & 0xff) * 4) *
                 0x1000000) >> 0x20) << 0x10);
      iVar3 = *(int *)(&DAT_000c2220 + (uint)bVar5 * 4);
      iVar4 = *(int *)(iVar2 + 0x3b);
      puVar6[3] = FUN_0004aaa0;
      puVar6[4] = FUN_0004ad80;
      puVar6[6] = FUN_0004ade0;
      *(uint *)((int)puVar6 + 0x33) =
           iVar4 + ((uint)((longlong)iVar3 * 0x1000000) >> 0x10 |
                   (int)((ulonglong)((longlong)iVar3 * 0x1000000) >> 0x20) << 0x10);
      *(int *)((int)puVar6 + 0x3f) = iVar1;
      puVar6[5] = FUN_0004add0;
      entity_set_class((int)puVar6,4);
      entity_set_sprite_set((int)puVar6,0x13);
      bVar5 = *(byte *)(puVar6[0x13] + 5);
      uVar7 = melee_rand('\0');
      iVar8 = iVar8 + 0x100;
      *(char *)(puVar6 + 0x14) = (char)((int)(short)uVar7 % (int)(uint)bVar5);
      melee_object_append((int)puVar6);
    } while (iVar8 != 0x301);
  }
  return;
}

/* ---- FUN_0004af70 @ 0x0004af70  size=83 ---- */
void FUN_0004af70(int param_1)

{
  ushort uVar1;
  undefined4 *puVar2;
  
  puVar2 = melee_object_new("CHMMR SPAWN ZAPSATS");
  uVar1 = *(ushort *)(param_1 + 0x1c);
  *(undefined2 *)(puVar2 + 8) = 0x10;
  puVar2[6] = FUN_0004ae40;
  *(ushort *)(puVar2 + 7) = uVar1 & 3 | 0x548;
  *(undefined4 *)((int)puVar2 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
  entity_set_class((int)puVar2,0);
  melee_object_append((int)puVar2);
  *(undefined4 *)(*(int *)(param_1 + 0x3f) + 0x2f) = 0;
  return;
}

/* ---- FUN_0004afd0 @ 0x0004afd0  size=8 ---- */
void FUN_0004afd0(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x24) = 8;
  return;
}

/* ---- FUN_0004afe0 @ 0x0004afe0  size=3 ---- */
undefined1 FUN_0004afe0(void)

{
  return 0x2a;
}

/* ---- FUN_0004b000 @ 0x0004b000  size=1052 ---- */
undefined4 FUN_0004b000(int param_1,undefined4 *param_2)

{
  int *piVar1;
  uint uVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  ushort uVar6;
  int local_58;
  int local_54;
  ushort local_50;
  undefined2 local_4e;
  undefined2 local_4c;
  undefined2 local_4a;
  undefined2 local_48;
  byte local_46;
  undefined2 local_45;
  undefined4 local_43;
  undefined2 local_3f;
  undefined1 local_3d;
  undefined1 local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  byte local_18;
  
  vec_get(param_1 + 0x26,&local_34,&local_38);
  local_4e = 0;
  local_50 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_4c = 0x50;
  local_4a = 4;
  local_48 = 5;
  if (*(char *)(*(int *)(param_1 + 0x3f) + 0x1c) == '\0') {
    local_45 = 8;
  }
  else {
    local_45 = 0xc;
  }
  local_43 = 0;
  local_3f = 1;
  local_3d = 0x15;
  local_3c = 0;
  local_46 = *(char *)(param_1 + 0x1e);
  local_18 = local_46 + 0x40;
  local_28 = 0;
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_18 * 4) * -0xbfe2c6);
  local_2c = (uVar2 >> 0x10 |
             (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_18 * 4) * -0xbfe2c6)
                  >> 0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  local_30 = 0;
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_18 + 0x40) & 0xff) * 4) *
                -0xbfe2c6);
  local_58 = *(int *)(param_1 + 0x37) - local_2c;
  local_54 = *(int *)(param_1 + 0x3b) +
             (uVar2 >> 0x10 |
             (int)((ulonglong)
                   ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_18 + 0x40) & 0xff) * 4) *
                   -0xbfe2c6) >> 0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  puVar3 = weapon_spawn_missile(&local_58);
  *param_2 = puVar3;
  local_46 = *(char *)(param_1 + 0x1e) + 0x40;
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_46 + 0x40) & 0xff) * 4) *
                0x682aa6);
  iVar4 = (uVar2 >> 0x10 |
          (int)((ulonglong)
                ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_46 + 0x40) & 0xff) * 4) *
                0x682aa6) >> 0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_46 * 4) * -0x4487d9);
  local_2c = (uVar2 >> 0x10 |
             (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_46 * 4) * -0x4487d9)
                  >> 0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_46 * 4) * 0x682aa6);
  local_28 = (uVar2 >> 0x10 |
             (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_46 * 4) * 0x682aa6) >>
                  0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_46 + 0x40) & 0xff) * 4) *
                -0x4487d9);
  iVar5 = (uVar2 >> 0x10 |
          (int)((ulonglong)
                ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_46 + 0x40) & 0xff) * 4) *
                -0x4487d9) >> 0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  local_58 = *(int *)(param_1 + 0x37) + (iVar4 - local_2c);
  local_54 = *(int *)(param_1 + 0x3b) + local_28 + iVar5;
  local_30 = iVar4;
  local_18 = local_46;
  puVar3 = weapon_spawn_missile(&local_58);
  param_2[1] = puVar3;
  local_46 = *(char *)(param_1 + 0x1e) + -0x40;
  local_58 = *(int *)(param_1 + 0x37) + (-local_2c - iVar4);
  local_54 = *(int *)(param_1 + 0x3b) + (iVar5 - local_28);
  puVar3 = weapon_spawn_missile(&local_58);
  param_2[2] = puVar3;
  local_28 = 0xfff7c6bd;
  local_46 = *(char *)(param_1 + 0x1e) + 0x40;
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_46 + 0x40) & 0xff) * 4) *
                0x682aa6);
  iVar4 = (uVar2 >> 0x10 |
          (int)((ulonglong)
                ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_46 + 0x40) & 0xff) * 4) *
                0x682aa6) >> 0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_46 * 4) * -0x83943);
  local_20 = (uVar2 >> 0x10 |
             (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_46 * 4) * -0x83943) >>
                  0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + (uint)local_46 * 4) * 0x682aa6);
  local_1c = (uVar2 >> 0x10 |
             (int)((ulonglong)((longlong)*(int *)(&DAT_000c2220 + (uint)local_46 * 4) * 0x682aa6) >>
                  0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  uVar2 = (uint)((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_46 + 0x40) & 0xff) * 4) *
                -0x83943);
  iVar5 = (uVar2 >> 0x10 |
          (int)((ulonglong)
                ((longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_46 + 0x40) & 0xff) * 4) *
                -0x83943) >> 0x20) << 0x10) + (uint)((uVar2 >> 0xf & 1) != 0);
  local_58 = *(int *)(param_1 + 0x37) + (iVar4 - local_20);
  local_54 = *(int *)(param_1 + 0x3b) + local_1c + iVar5;
  local_24 = iVar4;
  local_18 = local_46;
  puVar3 = weapon_spawn_missile(&local_58);
  param_2[3] = puVar3;
  local_46 = *(char *)(param_1 + 0x1e) + -0x40;
  local_58 = *(int *)(param_1 + 0x37) + (-local_20 - iVar4);
  local_54 = *(int *)(param_1 + 0x3b) + (iVar5 - local_1c);
  puVar3 = weapon_spawn_missile(&local_58);
  param_2[4] = puVar3;
  for (uVar6 = 0; uVar6 < 5; uVar6 = uVar6 + 1) {
    piVar1 = param_2 + uVar6;
    vec_add((undefined1 *)(*piVar1 + 0x26),local_34,local_38);
    *(int *)(*piVar1 + 0x2f) = *(int *)(*piVar1 + 0x2f) - local_34;
    *(int *)(*piVar1 + 0x33) = *(int *)(*piVar1 + 0x33) - local_38;
  }
  return CONCAT31((uint3)(byte)(uVar6 >> 8),5);
}

/* ---- FUN_0004b420 @ 0x0004b420  size=200 ---- */
void FUN_0004b420(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int local_3c;
  undefined4 local_38;
  ushort local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  char local_2a;
  undefined2 local_29;
  code *local_27;
  undefined2 local_23;
  undefined1 local_21;
  undefined1 local_20;
  int local_1c;
  int local_18;
  
  uVar1 = *(undefined4 *)(param_1 + 0x3f);
  local_3c = *(int *)(param_1 + 0x37);
  local_38 = *(undefined4 *)(param_1 + 0x3b);
  local_2a = *(char *)(param_1 + 0x1e) + -0x80;
  local_32 = 0x4e;
  local_30 = 0x1e;
  local_2e = 2;
  local_34 = *(ushort *)(param_1 + 0x1c) & 3;
  local_29 = 0x40;
  local_23 = 0;
  local_2c = 0;
  local_27 = FUN_0004b720;
  local_21 = 0x16;
  local_20 = 0;
  puVar2 = weapon_spawn_missile(&local_3c);
  *(undefined4 *)((int)puVar2 + 0x3f) = uVar1;
  vec_get(param_1 + 0x26,&local_1c,&local_18);
  vec_add((undefined1 *)((int)puVar2 + 0x26),local_1c,local_18);
  *(int *)((int)puVar2 + 0x2f) = *(int *)((int)puVar2 + 0x2f) - local_1c;
  *(int *)((int)puVar2 + 0x33) = *(int *)((int)puVar2 + 0x33) - local_18;
  melee_object_append((int)puVar2);
  return;
}

/* ---- FUN_0004b4f0 @ 0x0004b4f0  size=530 ---- */
undefined4 FUN_0004b4f0(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  undefined4 *puVar4;
  short sVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  
  piVar1 = param_2 + 4;
  iVar3 = *(int *)((int)param_1 + 0x3f);
  sVar5 = -1;
  if ((*piVar1 == 0) || (*(char *)((int)param_2 + 0x17) != '\x02')) {
    puVar4 = (undefined4 *)*piVar1;
    if ((puVar4 != (undefined4 *)0x0) && ((*(ushort *)(puVar4 + 7) >> 8 & 0x40) != 0)) {
      if ((*(byte *)(iVar3 + 0x16) & 0x10) == 0) {
LAB_0004b5d7:
        iVar6 = FUN_000480a0((undefined4 *)*piVar1,param_1,
                             (byte)(*(ushort *)((undefined4 *)*piVar1 + 8) / 2),0);
        if ((short)iVar6 != 0) {
          *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) | 0x10;
        }
      }
      else {
        iVar6 = FUN_000480a0(puVar4,param_1,2,0);
        if ((short)iVar6 == 0) goto LAB_0004b5d7;
        *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef;
      }
      uVar2 = *(ushort *)((int)param_2 + 0x15);
      *(ushort *)((int)param_2 + 0x15) = uVar2 >> 1;
      if (uVar2 >> 1 == 0) {
        *(undefined2 *)((int)param_2 + 0x15) = 1;
      }
      sVar5 = 0;
    }
  }
  else {
    iVar6 = *piVar1;
    sVar5 = 0;
    if ((*(ushort *)(iVar6 + 0x1c) >> 8 & 4) == 0) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else if ((*(char *)(iVar6 + 0x22) != '\0') || ((*(ushort *)(iVar6 + 0x1c) >> 8 & 0x40) != 0)) {
      uVar2 = *(ushort *)((int)param_2 + 0x15);
      *(ushort *)((int)param_2 + 0x15) = uVar2 >> 1;
      if (uVar2 >> 1 == 0) {
        *(undefined2 *)((int)param_2 + 0x15) = 1;
      }
      if (*(char *)(*piVar1 + 0x22) == '\0') {
        *(undefined1 *)((int)param_2 + 0x17) = 0;
      }
      else {
        *piVar1 = 0;
      }
      sVar5 = 1;
    }
  }
  if ((*(byte *)(iVar3 + 0x16) & 0x10) == 0) {
    if (*(char *)(iVar3 + 0x1a) == '\0') {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) | 0x10;
    }
    goto LAB_0004b6af;
  }
  if (sVar5 == 0) goto LAB_0004b6af;
  if ((*(ushort *)(param_1 + 8) < 3) &&
     (((0 < sVar5 || (*piVar1 != 0)) && (*(ushort *)((int)param_2 + 0x15) < 3)))) {
    if ((sVar5 < 1) && ((*(ushort *)((undefined4 *)*piVar1 + 7) & 4) == 0)) {
      iVar6 = FUN_000480a0((undefined4 *)*piVar1,param_1,2,0);
      if ((short)iVar6 == 0) goto LAB_0004b69d;
    }
    uVar7 = melee_rand('\0');
    if ((uint)(int)(short)uVar7 / 0x147 < 0x33) {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef;
    }
  }
LAB_0004b69d:
  *piVar1 = 0;
LAB_0004b6af:
  if (((*param_2 != 0) && (iVar3 = *(int *)(*param_2 + 0x3f), iVar3 != 0)) &&
     ((*(ushort *)(iVar3 + 0x29) & 0x20) == 0)) {
    if ((*(ushort *)(iVar3 + 0x29) >> 8 & 0x20) == 0) {
      *(undefined1 *)((int)param_2 + 7) = 0;
    }
    else {
      *(undefined1 *)((int)param_2 + 7) = 2;
    }
  }
  uVar8 = FUN_00048c00(param_1,(int)param_2,param_3);
  return uVar8;
}

/* ---- FUN_0004b710 @ 0x0004b710  size=1 ---- */
void FUN_0004b710(void)

{
  return;
}
