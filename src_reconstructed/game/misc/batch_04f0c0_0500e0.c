/* ==================================================================
 * src_reconstructed/game/misc/batch_04f0c0_0500e0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0004f0c0@0004f0c0, FUN_0004f0f0@0004f0f0, FUN_0004f160@0004f160, FUN_0004f210@0004f210, FUN_0004f3a0@0004f3a0, FUN_0004f3d0@0004f3d0, FUN_0004f410@0004f410, FUN_0004f500@0004f500, FUN_0004f570@0004f570, FUN_0004f5b0@0004f5b0, FUN_0004f5c0@0004f5c0, FUN_0004f5e0@0004f5e0, FUN_0004f760@0004f760, FUN_0004f830@0004f830, FUN_0004f9a0@0004f9a0, FUN_0004fae0@0004fae0, FUN_0004faf0@0004faf0, FUN_0004fc60@0004fc60, FUN_0004fcb0@0004fcb0, FUN_0004fd20@0004fd20, FUN_0004fd40@0004fd40, FUN_0004fd60@0004fd60, FUN_0004fe10@0004fe10, FUN_0004ff90@0004ff90, FUN_000500e0@000500e0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0004f0c0 @ 0x0004f0c0  size=46 ---- */
void FUN_0004f0c0(int param_1)

{
  if ((*(ushort *)(*(int *)(param_1 + 0x3f) + 0x17) & 8) == 0) {
    *(code **)(param_1 + 0xc) = FUN_0004efd0;
    *(ushort *)(param_1 + 0x20) = *(ushort *)(param_1 + 0x20) >> 1;
  }
  FUN_0004ee90(param_1);
  return;
}

/* ---- FUN_0004f0f0 @ 0x0004f0f0  size=101 ---- */
void FUN_0004f0f0(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  param_1[4] = 0;
  puVar1 = melee_object_new("KOHRAH BUZZSAW GHOST");
  puVar3 = param_1;
  puVar4 = puVar1;
  for (iVar2 = 0x14; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  *(undefined1 *)puVar4 = *(undefined1 *)puVar3;
  *(undefined4 *)((int)puVar1 + 0x2f) = *(undefined4 *)((int)puVar1 + 0x37);
  *(undefined4 *)((int)puVar1 + 0x33) = *(undefined4 *)((int)puVar1 + 0x3b);
  *(ushort *)(puVar1 + 7) = *(ushort *)(puVar1 + 7) & 0xf7d7 | 0x1000;
  iVar2 = *(int *)(*(int *)((int)param_1 + 0x3f) + 0x12);
  if (iVar2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)(iVar2 + 8);
  }
  melee_object_insert_before((int)puVar1,iVar2);
  *(undefined2 *)(param_1 + 8) = 0;
  return;
}

/* ---- FUN_0004f160 @ 0x0004f160  size=176 ---- */
undefined4 FUN_0004f160(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  int local_30;
  undefined4 local_2c;
  ushort local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined1 local_1e;
  undefined2 local_1d;
  code *local_1b;
  undefined2 local_17;
  undefined1 local_15;
  undefined1 local_14;
  
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  local_1e = *(undefined1 *)(param_1 + 0x1e);
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_26 = 0x50;
  local_24 = 0x40;
  local_22 = 10;
  local_20 = 4;
  local_1b = FUN_0004f0c0;
  local_14 = 0;
  local_1d = 0x40;
  local_17 = 9;
  local_15 = 0x2f;
  puVar1 = weapon_spawn_missile(&local_30);
  *param_2 = puVar1;
  if (puVar1 != (undefined4 *)0x0) {
    puVar1[4] = FUN_0004f0f0;
    puVar1[5] = FUN_0004f060;
    *(undefined1 *)((int)puVar1 + 0x23) = 0;
    *(undefined1 *)((int)puVar1 + 0x25) = 0;
  }
  return CONCAT31((int3)((uint)puVar1 >> 8),1);
}

/* ---- FUN_0004f210 @ 0x0004f210  size=66 ---- */
void FUN_0004f210(undefined4 *param_1,int *param_2,int param_3)

{
  byte bVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 uVar6;
  
  iVar2 = param_2[4];
  if ((((iVar2 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) &&
      ((*(ushort *)(iVar2 + 0x1c) >> 8 & 0x40) != 0)) && (*(ushort *)((int)param_2 + 0x15) < 9)) {
    *(undefined1 *)((int)param_2 + 0x17) = 0;
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  iVar2 = *(int *)((int)param_1 + 0x3f);
  bVar1 = *(byte *)(iVar2 + 0x16);
  *(byte *)(iVar2 + 0x16) = bVar1 & 0xef;
  if (((*(char *)(iVar2 + 0x1a) == '\0') && ('\x14' < *(char *)(iVar2 + 0x2d))) &&
     ((param_2[4] != 0 && (*(ushort *)((int)param_2 + 0x15) < 9)))) {
    *(byte *)(iVar2 + 0x16) = bVar1 & 0xef | 0x10;
  }
  if (*param_2 != 0) {
    puVar4 = (undefined4 *)((*(ushort *)(iVar2 + 0x17) & 0xff) & 0xffffff08);
    if ((*(ushort *)(iVar2 + 0x17) & 8) != 0) {
      puVar4 = (undefined4 *)param_1[2];
    }
    do {
      puVar3 = puVar4;
      if (puVar3 == (undefined4 *)0x0) goto LAB_0004f318;
      if (puVar3 == (undefined4 *)0x0) {
        puVar4 = (undefined4 *)0x0;
      }
      else {
        puVar4 = (undefined4 *)puVar3[2];
      }
    } while ((*(ushort *)(puVar3 + 8) < 0x31) ||
            ((*(ushort *)(puVar3 + 7) & 3) != (*(ushort *)(param_1 + 7) & 3)));
    iVar5 = FUN_000480a0(puVar3,(undefined4 *)*param_2,*(byte *)(puVar3 + 8),0x140);
    if ((short)iVar5 == 0) {
      *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xf7;
    }
    else if (*(char *)(iVar2 + 0x19) == '\0') {
      *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 8;
    }
LAB_0004f318:
    if (puVar3 == (undefined4 *)0x0) {
      if ((*(ushort *)(iVar2 + 0x17) & 8) == 0) {
        if ((*(char *)(iVar2 + 0x19) == '\0') &&
           (uVar6 = FUN_00048ad0(param_1,(undefined4 *)*param_2,0x140), (char)uVar6 != '\0')) {
          *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 8;
        }
      }
      else {
        *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xf7;
      }
      if ((((*(char *)(iVar2 + 0x1a) == '\0') && ((*(byte *)(iVar2 + 0x16) & 8) == 0)) &&
          (*(ushort *)((int)param_2 + 5) < 9)) &&
         (((*(byte *)(iVar2 + 0x16) & 3) != 0 && ('\x14' < *(char *)(iVar2 + 0x2d))))) {
        *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 0x10;
      }
    }
  }
  return;
}

/* ---- FUN_0004f3a0 @ 0x0004f3a0  size=39 ---- */
void FUN_0004f3a0(int param_1)

{
  if (*(char *)(param_1 + 0x23) != '\0') {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
    return;
  }
  entity_next_frame(param_1);
  *(undefined1 *)(param_1 + 0x23) = 2;
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  return;
}

/* ---- FUN_0004f3d0 @ 0x0004f3d0  size=49 ---- */
void FUN_0004f3d0(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  if ((*(ushort *)(param_2 + 0x1c) & 4) == 0) {
    *(undefined1 *)(param_1 + 0x22) = 0x32;
  }
  else {
    *(undefined1 *)(param_1 + 0x22) = 3;
  }
  projectile_impact(param_1,param_2,param_6,param_5,param_5,param_6);
  return;
}

/* ---- FUN_0004f410 @ 0x0004f410  size=231 ---- */
void FUN_0004f410(int param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  short sVar3;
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
  local_32 = 0x14;
  local_30 = 0x10;
  local_34 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_20 = 0;
  local_23 = 2;
  local_29 = 0x17;
  local_2c = 3;
  local_27 = FUN_0004f3a0;
  local_21 = 0x31;
  local_2e = 100;
  vec_get(param_1 + 0x26,&local_18,&local_1c);
  local_2a = '\0';
  for (sVar3 = 0; sVar3 < 0x10; sVar3 = sVar3 + 1) {
    puVar2 = weapon_spawn_missile(&local_3c);
    *(undefined4 *)((int)puVar2 + 0x43) = 0;
    *(undefined1 *)((int)puVar2 + 0x23) = 1;
    puVar2[5] = FUN_0004f3d0;
    *(undefined4 *)((int)puVar2 + 0x3f) = uVar1;
    vec_add((undefined1 *)((int)puVar2 + 0x26),local_18,local_1c);
    melee_object_append((int)puVar2);
    local_2a = local_2a + '\x10';
  }
  return;
}

/* ---- FUN_0004f500 @ 0x0004f500  size=106 ---- */
void FUN_0004f500(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-0x15);
    if (cVar2 != '\0') {
      FUN_0004f410(param_1);
      play_sfx(0xe96,1);
      *(undefined1 *)(iVar1 + 0x1a) = 9;
    }
  }
  if ((*(ushort *)(iVar1 + 0x17) & 8) != 0) {
    *(byte *)(iVar1 + 0x18) = *(byte *)(iVar1 + 0x18) | 8;
    return;
  }
  *(byte *)(iVar1 + 0x18) = *(byte *)(iVar1 + 0x18) & 0xf7;
  return;
}

/* ---- FUN_0004f570 @ 0x0004f570  size=54 ---- */
void FUN_0004f570(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  *(undefined1 *)(iVar1 + 0x27) = 0;
  if (((*(char *)(iVar1 + 0x19) == '\0') && ((*(ushort *)(iVar1 + 0x17) & 8) != 0)) &&
     ((*(ushort *)(iVar1 + 0x17) >> 8 & 8) != 0)) {
    *(char *)(iVar1 + 0x19) = *(char *)(iVar1 + 0x19) + '\x01';
  }
  return;
}

/* ---- FUN_0004f5b0 @ 0x0004f5b0  size=8 ---- */
void FUN_0004f5b0(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1d) = 0x24;
  return;
}

/* ---- FUN_0004f5c0 @ 0x0004f5c0  size=3 ---- */
undefined1 FUN_0004f5c0(void)

{
  return 0x2a;
}

/* ---- FUN_0004f5e0 @ 0x0004f5e0  size=379 ---- */
undefined4 FUN_0004f5e0(int param_1,int param_2)

{
  byte bVar1;
  longlong lVar2;
  longlong lVar3;
  undefined4 *puVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int local_48;
  int local_44;
  ushort local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  undefined2 local_3a;
  short local_38;
  byte local_36;
  undefined2 local_35;
  undefined4 local_33;
  undefined2 local_2f;
  undefined1 local_2d;
  undefined1 local_2c;
  uint local_1c;
  
  bVar1 = *(byte *)(param_1 + 0x1e);
  local_40 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_3e = 0;
  local_3c = 0x50;
  local_3a = 1;
  local_2f = 1;
  local_38 = (*(char *)(*(int *)(param_1 + 0x3f) + 0x1c) != '\0') + 2;
  local_35 = 0xc;
  local_33 = 0;
  local_2c = 0;
  puVar4 = (undefined4 *)0x0;
  local_2d = 0x35;
  local_1c = 0;
  local_36 = bVar1;
  while (uVar7 = local_1c & 0xffff, uVar7 < 4) {
    lVar2 = (longlong)*(int *)(&DAT_000c3264 + uVar7 * 8) *
            (longlong)*(int *)(&DAT_000c2220 + (uint)(byte)(bVar1 + 0x40) * 4);
    uVar5 = (uint)lVar2;
    lVar3 = (longlong)*(int *)(&DAT_000c3268 + uVar7 * 8) *
            (longlong)*(int *)(&DAT_000c2220 + (uint)bVar1 * 4);
    uVar6 = (uint)lVar3;
    local_48 = (*(int *)(param_1 + 0x37) +
               (uVar5 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) +
               (uint)((uVar5 >> 0xf & 1) != 0)) -
               ((uVar6 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10) +
               (uint)((uVar6 >> 0xf & 1) != 0));
    lVar2 = (longlong)*(int *)(&DAT_000c3264 + uVar7 * 8) *
            (longlong)*(int *)(&DAT_000c2220 + (uint)bVar1 * 4);
    uVar5 = (uint)lVar2;
    lVar3 = (longlong)*(int *)(&DAT_000c3268 + uVar7 * 8) *
            (longlong)*(int *)(&DAT_000c2220 + (uint)(byte)(bVar1 + 0x40) * 4);
    uVar6 = (uint)lVar3;
    local_44 = *(int *)(param_1 + 0x3b) +
               (uVar5 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10) +
               (uint)((uVar5 >> 0xf & 1) != 0) +
               (uVar6 >> 0x10 | (int)((ulonglong)lVar3 >> 0x20) << 0x10) +
               (uint)((uVar6 >> 0xf & 1) != 0);
    local_1c = local_1c + 1;
    puVar4 = weapon_spawn_missile(&local_48);
    *(undefined4 **)(uVar7 * 4 + param_2) = puVar4;
  }
  return CONCAT31((int3)((uint)puVar4 >> 8),4);
}

/* ---- FUN_0004f760 @ 0x0004f760  size=195 ---- */
void FUN_0004f760(int param_1)

{
  undefined4 *puVar1;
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
  
  local_3c = *(int *)(param_1 + 0x37);
  local_38 = *(undefined4 *)(param_1 + 0x3b);
  local_2a = *(char *)(param_1 + 0x1e) + -0x80;
  local_32 = 0x6e;
  local_30 = 0x32;
  local_2e = 4;
  local_2c = 0;
  local_23 = 0;
  local_34 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_27 = FUN_0004faf0;
  local_29 = 0x40;
  local_21 = 0x33;
  local_20 = 0;
  puVar1 = weapon_spawn_missile(&local_3c);
  if (puVar1 != (undefined4 *)0x0) {
    vec_get(param_1 + 0x26,&local_1c,&local_18);
    vec_add((undefined1 *)((int)puVar1 + 0x26),local_1c,local_18);
    *(undefined4 *)((int)puVar1 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
    puVar1[4] = FUN_0004fcb0;
    melee_object_append((int)puVar1);
  }
  return;
}

/* ---- FUN_0004f830 @ 0x0004f830  size=367 ---- */
void FUN_0004f830(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  undefined4 *puVar3;
  ushort uVar4;
  int local_3c;
  undefined4 local_38;
  ushort local_34;
  undefined2 local_32;
  undefined2 local_30;
  undefined2 local_2e;
  undefined2 local_2c;
  char local_2a;
  undefined2 local_29;
  undefined4 local_27;
  undefined2 local_23;
  undefined1 local_21;
  undefined1 local_20;
  uint local_1c;
  uint local_18;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  local_3c = *(int *)(param_1 + 0x37);
  local_38 = *(undefined4 *)(param_1 + 0x3b);
  local_32 = 10;
  local_34 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_30 = 0x3c;
  local_2e = 1;
  local_2c = 1;
  local_29 = 6;
  local_21 = 0x34;
  local_20 = 0;
  local_23 = 1;
  local_27 = 0;
  if ((param_2 == 0) &&
     ((*(int *)(param_1 + 0x3f) == 0 || (*(int *)(*(int *)(param_1 + 0x3f) + 0x12) == 0)))) {
    uVar2 = melee_rand('\0');
    local_2a = (char)uVar2;
  }
  else {
    if (param_2 == 0) {
      local_18 = *(int *)(param_1 + 0x37) -
                 *(int *)(*(int *)(*(int *)(param_1 + 0x3f) + 0x12) + 0x37);
      local_1c = *(int *)(param_1 + 0x3b) -
                 *(int *)(*(int *)(*(int *)(param_1 + 0x3f) + 0x12) + 0x3b);
    }
    else {
      local_18 = *(int *)(param_2 + 0x37) - *(int *)(param_1 + 0x37);
      local_1c = *(int *)(param_2 + 0x3b) - *(int *)(param_1 + 0x3b);
    }
    local_18 = coord_delta_wrap_x(local_18);
    local_1c = coord_delta_wrap_x(local_1c);
    uVar2 = vec_angle_from_xy(local_1c,local_18);
    local_2a = (char)uVar2 + -0x20;
  }
  vec_get(param_1 + 0x26,&local_18,&local_1c);
  *(undefined2 *)(param_1 + 0x20) = 0;
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
  for (uVar4 = 0; uVar4 < 8; uVar4 = uVar4 + 1) {
    local_2a = local_2a + '\b';
    puVar3 = weapon_spawn_missile(&local_3c);
    if (puVar3 != (undefined4 *)0x0) {
      *(int *)((int)puVar3 + 0x3f) = iVar1;
      vec_add((undefined1 *)((int)puVar3 + 0x26),local_18,local_1c);
      melee_object_append((int)puVar3);
    }
  }
  play_sfx(*(ushort *)(iVar1 + 0x56),1);
  return;
}

/* ---- FUN_0004f9a0 @ 0x0004f9a0  size=183 ---- */
void FUN_0004f9a0(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  iVar3 = *(int *)((int)param_1 + 0x3f);
  piVar1 = param_2 + 4;
  if ((*piVar1 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    iVar4 = *piVar1;
    if ((*(ushort *)(iVar4 + 0x1c) >> 8 & 4) == 0) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else if ((*(char *)(iVar4 + 0x22) != '\0') || ((*(ushort *)(iVar4 + 0x1c) >> 8 & 0x40) != 0)) {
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
    }
  }
  if ((*param_2 != 0) && ((*(ushort *)(*(int *)(*param_2 + 0x3f) + 0x29) & 0x20) == 0)) {
    if (*(char *)(iVar3 + 0x2b) < '\v') {
      *(undefined1 *)((int)param_2 + 7) = 1;
    }
    else {
      *(undefined1 *)((int)param_2 + 7) = 2;
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef;
  if (((*(char *)(iVar3 + 0x1a) == '\0') && (*param_2 != 0)) &&
     (*(ushort *)((int)param_2 + 5) < 0x32)) {
    uVar5 = coord_delta_wrap_x(*(int *)((int)param_1 + 0x37) - *(int *)(*param_2 + 0x37));
    uVar6 = coord_delta_wrap_y(*(int *)((int)param_1 + 0x3b) - *(int *)(*param_2 + 0x3b));
    uVar5 = vec_angle_from_xy(uVar6,uVar5);
    if (((*(ushort *)((int)param_2 + 5) < 0xf) ||
        ((int)(((uVar5 & 0xff) - (uint)*(byte *)(*param_2 + 0x26)) + 0x20) < 0x40)) &&
       ((int)(((uVar5 & 0xff) - (uint)*(byte *)((int)param_1 + 0x1e)) + 0x20) < 0x40)) {
      *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) | 0x10;
    }
  }
  return;
}

/* ---- FUN_0004fae0 @ 0x0004fae0  size=8 ---- */
void FUN_0004fae0(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x27) = 0;
  return;
}

/* ---- FUN_0004faf0 @ 0x0004faf0  size=362 ---- */
void FUN_0004faf0(int param_1)

{
  bool bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint local_1c;
  uint local_18;
  
  iVar3 = *(int *)(param_1 + 0x3f);
  if ((*(char *)(iVar3 + 0x2b) == '\0') ||
     (cVar2 = *(char *)(iVar3 + 0x27) + '\x01', *(char *)(iVar3 + 0x27) = cVar2, cVar2 < '\t')) {
    *(short *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) + 1;
    vec_get(param_1 + 0x26,&local_18,&local_1c);
    if ((local_18 == 0) && (local_1c == 0)) {
      uVar6 = 0x42040;
    }
    else {
      iVar4 = (int)(local_18 * 3) >> 0x1f;
      iVar4 = (local_18 * 3 + iVar4 * -4) - (uint)(iVar4 << 1 < 0);
      local_18 = iVar4 >> 2;
      iVar5 = (int)(local_1c * 3) >> 0x1f;
      iVar5 = (local_1c * 3 + iVar5 * -4) - (uint)(iVar5 << 1 < 0);
      local_1c = iVar5 >> 2;
      uVar6 = iVar4 >> 0x1f;
      if (((int)((local_18 ^ uVar6) - uVar6) < 0x10000) &&
         (uVar6 = iVar5 >> 0x1f, (int)((local_1c ^ uVar6) - uVar6) < 0x10000)) {
        local_18 = 0;
        local_1c = 0;
      }
      uVar6 = 0x10810;
      vec_set_xy((undefined1 *)(param_1 + 0x26),local_18,local_1c);
    }
    iVar3 = melee_get_other_ship(*(int *)(iVar3 + 0x12));
    if (iVar3 == 0) {
      return;
    }
    cVar2 = entity_get_class(iVar3);
    if ((cVar2 == '\x03') && (cVar2 = entity_get_color(iVar3), cVar2 == '\0')) {
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
    if (!bVar1) {
      return;
    }
    local_18 = *(int *)(iVar3 + 0x37) - *(int *)(param_1 + 0x37);
    local_1c = *(int *)(iVar3 + 0x3b) - *(int *)(param_1 + 0x3b);
    local_18 = coord_delta_wrap_x(local_18);
    local_1c = coord_delta_wrap_y(local_1c);
    iVar5 = (int)((local_18 ^ (int)local_18 >> 0x1f) - ((int)local_18 >> 0x1f)) >> 0x10;
    iVar4 = (int)((local_1c ^ (int)local_1c >> 0x1f) - ((int)local_1c >> 0x1f)) >> 0x10;
    if (uVar6 < (uint)(iVar4 * iVar4 + iVar5 * iVar5)) {
      return;
    }
  }
  else {
    iVar3 = 0;
  }
  FUN_0004f830(param_1,iVar3);
  return;
}

/* ---- FUN_0004fc60 @ 0x0004fc60  size=76 ---- */
void FUN_0004fc60(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) {
    cVar2 = ship_add_energy(iVar1,-5);
    if (cVar2 != '\0') {
      FUN_0004f760(param_1);
      *(undefined1 *)(iVar1 + 0x1a) = 4;
      play_sfx(*(ushort *)(iVar1 + 0x54),1);
    }
  }
  return;
}

/* ---- FUN_0004fcb0 @ 0x0004fcb0  size=101 ---- */
void FUN_0004fcb0(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  iVar3 = *(int *)((int)param_1 + 0x3f);
  param_1[4] = 0;
  puVar1 = melee_object_new("K\'TANG MINE GHOST");
  puVar4 = param_1;
  puVar5 = puVar1;
  for (iVar2 = 0x14; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  *(undefined1 *)puVar5 = *(undefined1 *)puVar4;
  *(undefined4 *)((int)puVar1 + 0x2f) = *(undefined4 *)((int)puVar1 + 0x37);
  *(undefined4 *)((int)puVar1 + 0x33) = *(undefined4 *)((int)puVar1 + 0x3b);
  *(ushort *)(puVar1 + 7) = *(ushort *)(puVar1 + 7) & 0xf7d7 | 0x1000;
  iVar3 = *(int *)(iVar3 + 0x12);
  if (iVar3 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = *(int *)(iVar3 + 8);
  }
  melee_object_insert_before((int)puVar1,iVar3);
  *(undefined2 *)(param_1 + 8) = 0;
  return;
}

/* ---- FUN_0004fd20 @ 0x0004fd20  size=17 ---- */
void FUN_0004fd20(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1e) = 2;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x24) = 8;
  return;
}

/* ---- FUN_0004fd40 @ 0x0004fd40  size=3 ---- */
undefined1 FUN_0004fd40(void)

{
  return 0x14;
}

/* ---- FUN_0004fd60 @ 0x0004fd60  size=174 ---- */
undefined4 FUN_0004fd60(int param_1,undefined4 *param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  int local_30;
  undefined4 local_2c;
  ushort uStack_28;
  undefined2 uStack_26;
  undefined2 uStack_24;
  undefined2 uStack_22;
  short sStack_20;
  char cStack_1e;
  undefined2 uStack_1d;
  undefined4 uStack_1b;
  undefined2 uStack_17;
  undefined1 uStack_15;
  undefined1 uStack_14;
  
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  uVar1 = melee_rand('\0');
  cStack_1e = (char)((int)(short)uVar1 % 4) + *(char *)(param_1 + 0x1e) + -2;
  uStack_26 = 0x3c;
  uStack_24 = 0x3c;
  uStack_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  uStack_22 = 1;
  uStack_17 = 1;
  sStack_20 = (*(char *)(*(int *)(param_1 + 0x3f) + 0x1c) != '\0') + 1;
  uStack_1b = 0;
  uStack_14 = 0;
  uStack_1d = 0xf;
  uStack_15 = 0x37;
  puVar2 = weapon_spawn_missile(&local_30);
  *param_2 = puVar2;
  return CONCAT31((int3)((uint)puVar2 >> 8),1);
}

/* ---- FUN_0004fe10 @ 0x0004fe10  size=341 ---- */
void FUN_0004fe10(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  ushort uVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  uint uVar6;
  
  piVar1 = param_2 + 4;
  iVar3 = *(int *)((int)param_1 + 0x3f);
  sVar4 = -1;
  if ((*piVar1 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    iVar5 = *piVar1;
    sVar4 = 0;
    if ((*(ushort *)(iVar5 + 0x1c) >> 8 & 4) == 0) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else if ((*(char *)(iVar5 + 0x22) != '\0') || ((*(ushort *)(iVar5 + 0x1c) >> 8 & 0x40) != 0)) {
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
      sVar4 = 1;
    }
  }
  if ((*(char *)(iVar3 + 0x1a) != '\0') || (sVar4 == 0)) goto LAB_0004ff20;
  if ((*(ushort *)(param_1 + 8) < 3) &&
     (((0 < sVar4 || (*piVar1 != 0)) && (*(ushort *)((int)param_2 + 0x15) < 3)))) {
    if ((sVar4 < 1) && ((*(ushort *)((undefined4 *)*piVar1 + 7) & 4) == 0)) {
      iVar5 = FUN_000480a0((undefined4 *)*piVar1,param_1,2,0);
      if ((short)iVar5 == 0) goto LAB_0004ff16;
    }
    uVar6 = melee_rand('\0');
    if ((uVar6 & 3) == 0) goto LAB_0004ff16;
    *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) | 0x10;
  }
  else {
LAB_0004ff16:
    *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xef;
  }
  *piVar1 = 0;
LAB_0004ff20:
  if (((*param_2 != 0) && (iVar5 = *(int *)(*param_2 + 0x3f), iVar5 != 0)) &&
     ((*(ushort *)(iVar5 + 0x29) & 0x20) == 0)) {
    if ((*(ushort *)(iVar5 + 0x29) >> 8 & 0x20) == 0) {
      *(undefined1 *)((int)param_2 + 7) = 0;
    }
    else {
      *(undefined1 *)((int)param_2 + 7) = 2;
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  if (((*(byte *)(iVar3 + 0x16) & 0x10) != 0) || (*(char *)(iVar3 + 0x2d) < '\x03')) {
    *(byte *)(iVar3 + 0x16) = *(byte *)(iVar3 + 0x16) & 0xf7;
  }
  return;
}

/* ---- FUN_0004ff90 @ 0x0004ff90  size=336 ---- */
uint FUN_0004ff90(int param_1)

{
  ushort uVar1;
  int iVar2;
  undefined1 uVar3;
  char cVar4;
  uint uVar5;
  undefined4 uVar6;
  undefined3 extraout_var;
  byte bVar7;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  uVar5 = (*(ushort *)(param_1 + 0x1c) & 0xff) & 0xffffff08;
  if ((*(ushort *)(param_1 + 0x1c) & 8) == 0) {
    uVar1 = *(ushort *)(param_1 + 0x20);
    if (1 < uVar1) {
      *(ushort *)(param_1 + 0x20) = uVar1 - 1;
      if (uVar1 == 2) {
        entity_set_class(param_1,4);
        bVar7 = *(byte *)(param_1 + 0x1c) & 0x9f;
        *(byte *)(param_1 + 0x1c) = bVar7;
        *(undefined2 *)(param_1 + 0x20) = 1;
        *(byte *)(param_1 + 0x1c) = bVar7 | 0x20;
      }
      else {
        cVar4 = entity_get_color(param_1);
        if (*(char *)(iVar2 + 0x27) == '\0') {
          bVar7 = cVar4 + 1;
          if (0x1d < bVar7) {
            bVar7 = 0x1c;
            *(undefined1 *)(iVar2 + 0x27) = 1;
          }
        }
        else {
          bVar7 = cVar4 - 1;
          if (bVar7 < 0x18) {
            bVar7 = 0x19;
            *(undefined1 *)(iVar2 + 0x27) = 0;
          }
        }
        entity_set_color(param_1,bVar7);
      }
    }
    uVar5 = 0;
    if (((*(byte *)(iVar2 + 0x16) & 8) != 0) &&
       (uVar5 = (uint)*(char *)(iVar2 + 0x2d), 0 < (int)uVar5)) {
      uVar6 = entity_set_class(param_1,4);
      uVar5 = CONCAT31((int3)((uint)uVar6 >> 8),*(undefined1 *)(param_1 + 0x1c)) & 0xffffff9f;
      uVar3 = (undefined1)uVar5;
      *(undefined1 *)(param_1 + 0x1c) = uVar3;
      *(undefined2 *)(param_1 + 0x20) = 1;
      uVar5 = CONCAT22((short)(uVar5 >> 0x10),CONCAT11(uVar3,uVar3)) | 0x2000;
      *(char *)(param_1 + 0x1c) = (char)(uVar5 >> 8);
      return uVar5;
    }
    if ((*(char *)(iVar2 + 0x1a) == '\0') &&
       ((uVar5 = 0, (*(byte *)(iVar2 + 0x16) & 0x10) != 0 &&
        (uVar5 = (uint)*(ushort *)(param_1 + 0x20), uVar5 < 3)))) {
      cVar4 = ship_add_energy(iVar2,-2);
      uVar5 = CONCAT31(extraout_var,cVar4);
      if (cVar4 != '\0') {
        uVar5 = (uint)*(ushort *)(param_1 + 0x20);
        if (uVar5 == 1) {
          *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x60;
          entity_set_color(param_1,0x18);
          entity_set_class(param_1,3);
          uVar5 = play_sfx(*(ushort *)(iVar2 + 0x54),1);
        }
        *(undefined2 *)(param_1 + 0x20) = 6;
        *(undefined1 *)(iVar2 + 0x1a) = 2;
      }
    }
  }
  return uVar5;
}

/* ---- FUN_000500e0 @ 0x000500e0  size=1 ---- */
void FUN_000500e0(void)

{
  return;
}
