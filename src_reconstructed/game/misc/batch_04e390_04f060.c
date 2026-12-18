/* ==================================================================
 * src_reconstructed/game/misc/batch_04e390_04f060.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0004e390@0004e390, FUN_0004e610@0004e610, FUN_0004e660@0004e660, FUN_0004e6c0@0004e6c0, FUN_0004e6d0@0004e6d0, FUN_0004e720@0004e720, FUN_0004e740@0004e740, FUN_0004e760@0004e760, FUN_0004e7f0@0004e7f0, FUN_0004e8f0@0004e8f0, FUN_0004ea20@0004ea20, FUN_0004ea30@0004ea30, FUN_0004ea50@0004ea50, FUN_0004ea70@0004ea70, FUN_0004eaf0@0004eaf0, FUN_0004ecd0@0004ecd0, FUN_0004eda0@0004eda0, FUN_0004ee10@0004ee10, FUN_0004ee40@0004ee40, FUN_0004ee70@0004ee70, FUN_0004ee90@0004ee90, FUN_0004eef0@0004eef0, FUN_0004efd0@0004efd0, FUN_0004f050@0004f050, FUN_0004f060@0004f060
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0004e390 @ 0x0004e390  size=627 ---- */
void FUN_0004e390(int param_1,int param_2)

{
  ushort uVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  ushort uVar8;
  int iVar9;
  int local_54 [4];
  undefined4 local_44;
  int local_40;
  int local_3c;
  uint local_30;
  uint local_28;
  int local_1c;
  
  cVar2 = entity_get_class(param_1);
  if (cVar2 == '\x02') {
    if (param_1 == 0) {
      local_54[1] = 0;
    }
    else {
      local_54[1] = *(int *)(param_1 + 4);
    }
    local_54[0] = 0;
    if (local_54[1] != 0) {
      local_54[0] = *(int *)(local_54[1] + 4);
    }
  }
  else {
    if (*(char *)(param_1 + 0x23) == '\0') {
      local_54[0] = param_1;
      local_54[1] = *(int *)(param_1 + 8);
    }
    else {
      local_54[0] = *(int *)(param_1 + 4);
      local_54[1] = param_1;
    }
    param_1 = 0;
    if (local_54[1] != 0) {
      param_1 = *(int *)(local_54[1] + 8);
    }
  }
  if (param_1 == 0) {
    local_54[2] = 0;
  }
  else {
    local_54[2] = *(int *)(param_1 + 8);
  }
  local_54[3] = 0;
  if (local_54[2] != 0) {
    local_54[3] = *(int *)(local_54[2] + 8);
  }
  local_44 = 0;
  if (local_54[3] != 0) {
    local_44 = *(undefined4 *)(local_54[3] + 8);
  }
  uVar1 = 0;
  do {
    if (4 < uVar1) {
      return;
    }
    if (uVar1 < 2) {
      if (param_2 != 0) {
        iVar3 = local_54[uVar1];
        if ((*(ushort *)(iVar3 + 0x1c) >> 8 & 8) == 0) {
          iVar7 = *(int *)(iVar3 + 0x2f);
          iVar3 = *(int *)(iVar3 + 0x33);
        }
        else {
          iVar7 = *(int *)(iVar3 + 0x37);
          iVar3 = *(int *)(iVar3 + 0x3b);
        }
        if ((*(ushort *)(param_2 + 0x1c) >> 8 & 8) == 0) {
          local_1c = *(int *)(param_2 + 0x33);
          iVar4 = *(int *)(param_2 + 0x2f);
        }
        else {
          local_1c = *(int *)(param_2 + 0x3b);
          iVar4 = *(int *)(param_2 + 0x37);
        }
        vec_get(param_2 + 0x26,&local_3c,&local_40);
        for (uVar8 = 1; uVar8 < 0x41; uVar8 = uVar8 + 1) {
          iVar4 = coord_wrap_x(local_3c + iVar4);
          local_1c = coord_wrap_y(local_1c + local_40);
          local_28 = coord_delta_wrap_x(iVar4 - iVar7);
          local_30 = coord_delta_wrap_y(local_1c - iVar3);
          iVar9 = (int)((local_28 ^ (int)local_28 >> 0x1f) - ((int)local_28 >> 0x1f)) >> 0x10;
          iVar5 = (int)((local_30 ^ (int)local_30 >> 0x1f) - ((int)local_30 >> 0x1f)) >> 0x10;
          if ((uint)(iVar9 * iVar9 + iVar5 * iVar5) <= (uint)uVar8 * (uint)uVar8 * 0x3840) break;
        }
        uVar6 = vec_angle_from_xy(local_30,local_28);
        *(char *)(local_54[uVar1] + 0x1e) = (char)uVar6;
        vec_set_polar((byte *)(local_54[uVar1] + 0x26),0x780000,*(byte *)(local_54[uVar1] + 0x1e));
        *(byte *)(local_54[uVar1] + 0x1c) = *(byte *)(local_54[uVar1] + 0x1c) | 0x20;
      }
      *(undefined4 *)(local_54[uVar1] + 0x10) = 0;
      *(code **)(local_54[uVar1] + 0x14) = projectile_impact;
      play_sfx(0xe8e,1);
    }
    else if (local_54[uVar1] != 0) {
      entity_set_class(local_54[uVar1],0);
      *(undefined4 *)(local_54[uVar1] + 0x10) = 0;
      *(undefined4 *)(local_54[uVar1] + 0x14) = 0;
      *(byte *)(local_54[uVar1] + 0x1c) = *(byte *)(local_54[uVar1] + 0x1c) | 0x40;
      *(undefined1 *)(local_54[uVar1] + 0x1f) = 0;
      *(undefined2 *)(local_54[uVar1] + 0x20) = 0;
    }
    uVar1 = uVar1 + 1;
  } while( true );
}

/* ---- FUN_0004e610 @ 0x0004e610  size=69 ---- */
undefined4 FUN_0004e610(int param_1,int param_2)

{
  char cVar1;
  
  if (((param_2 != 0) && (cVar1 = entity_get_class(param_2), cVar1 == '\x01')) &&
     ((int)((*(ushort *)(param_1 + 0x1c) & 0xff) & 0xffffff02) >> 1 ==
      (int)((*(ushort *)(param_2 + 0x1c) & 0xff) & 0xffffff02) >> 1)) {
    return 0;
  }
  FUN_0004e390(param_1,param_2);
  return 0;
}

/* ---- FUN_0004e660 @ 0x0004e660  size=96 ---- */
undefined4 *
FUN_0004e660(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
            undefined4 param_6)

{
  char cVar1;
  uint uVar2;
  undefined4 *puVar3;
  uint uVar4;
  
  if ((param_2 != 0) && (cVar1 = entity_get_class(param_2), cVar1 == '\x01')) {
    uVar2 = (*(ushort *)(param_1 + 0x1c) & 0xff) & 0xffffff02;
    uVar4 = (*(ushort *)(param_2 + 0x1c) & 0xff) & 0xffffff02;
    if ((int)uVar2 >> 1 == (int)uVar4 >> 1) {
      return (undefined4 *)((int)(uVar2 ^ uVar4) >> 1);
    }
  }
  FUN_0004e390(param_1,param_2);
  puVar3 = projectile_impact(param_1,param_2,param_2,param_1,param_5,param_6);
  return puVar3;
}

/* ---- FUN_0004e6c0 @ 0x0004e6c0  size=9 ---- */
undefined4 FUN_0004e6c0(int param_1)

{
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x80;
  return 0;
}

/* ---- FUN_0004e6d0 @ 0x0004e6d0  size=70 ---- */
void FUN_0004e6d0(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if (*(char *)(iVar1 + 0x2b) < *(char *)(iVar1 + 0x2c)) {
    if (*(char *)(iVar1 + 0x27) != '\0') {
      *(char *)(iVar1 + 0x27) = *(char *)(iVar1 + 0x27) + -1;
      return;
    }
    ship_add_crew(iVar1,'\x01');
    play_sfx(*(ushort *)(iVar1 + 0x56),1);
  }
  *(undefined1 *)(iVar1 + 0x27) = 0x4a;
  return;
}

/* ---- FUN_0004e720 @ 0x0004e720  size=24 ---- */
void FUN_0004e720(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1e) = 4;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x24) = 0xc;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x26) = 7;
  return;
}

/* ---- FUN_0004e740 @ 0x0004e740  size=3 ---- */
undefined1 FUN_0004e740(void)

{
  return 0x14;
}

/* ---- FUN_0004e760 @ 0x0004e760  size=142 ---- */
undefined4 FUN_0004e760(int param_1,undefined4 *param_2)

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
  undefined4 local_1b;
  undefined2 local_17;
  undefined1 local_15;
  undefined1 local_14;
  
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  local_1e = *(undefined1 *)(param_1 + 0x1e);
  local_24 = 0x78;
  local_22 = 0xc;
  local_20 = 4;
  local_26 = 0x50;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_1b = 0;
  local_1d = 0xf;
  local_17 = 1;
  local_15 = 0x2a;
  local_14 = 0;
  puVar1 = weapon_spawn_missile(&local_30);
  *param_2 = puVar1;
  return CONCAT31((int3)((uint)puVar1 >> 8),1);
}

/* ---- FUN_0004e7f0 @ 0x0004e7f0  size=183 ---- */
void FUN_0004e7f0(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  char cVar7;
  ushort local_14;
  
  iVar4 = *(int *)((int)param_1 + 0x3f);
  piVar1 = param_2 + 4;
  if ((*piVar1 == 0) || (*(char *)((int)param_2 + 0x17) != '\x02')) goto LAB_0004e866;
  iVar5 = *piVar1;
  local_14 = *(ushort *)(iVar5 + 0x1c) & 0x400;
  if (local_14 != 0) {
    if ((*(char *)(iVar5 + 0x22) == '\0') && ((*(ushort *)(iVar5 + 0x1c) >> 8 & 0x40) == 0))
    goto LAB_0004e866;
    uVar3 = *(ushort *)((int)param_2 + 0x15);
    *(ushort *)((int)param_2 + 0x15) = uVar3 >> 1;
    if (uVar3 >> 1 == 0) {
      *(undefined2 *)((int)param_2 + 0x15) = 1;
    }
    if (*(char *)(*piVar1 + 0x22) != '\0') {
      *piVar1 = 0;
      goto LAB_0004e866;
    }
  }
  *(undefined1 *)((int)param_2 + 0x17) = 0;
LAB_0004e866:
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
  if (*(char *)(iVar4 + 0x1a) == '\0') {
    bVar2 = *(byte *)(iVar4 + 0x16);
    *(byte *)(iVar4 + 0x16) = *(byte *)(iVar4 + 0x16) & 0xef;
    if ((bVar2 & 8) == 0) {
      cVar7 = entity_get_class((int)param_1);
      if ((cVar7 == '\x03') && (cVar7 = entity_get_color((int)param_1), cVar7 == '\0')) {
        bVar6 = false;
      }
      else {
        bVar6 = true;
      }
      if (bVar6) {
        *(byte *)(iVar4 + 0x16) = *(byte *)(iVar4 + 0x16) | 0x10;
      }
      return;
    }
    return;
  }
  return;
}

/* ---- FUN_0004e8f0 @ 0x0004e8f0  size=304 ---- */
byte FUN_0004e8f0(int param_1)

{
  ushort uVar1;
  int iVar2;
  char cVar3;
  byte bVar4;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  uVar1 = *(ushort *)(iVar2 + 0x17);
  cVar3 = entity_get_class(param_1);
  if (cVar3 == '\x03') {
    cVar3 = entity_get_color(param_1);
    if ((((uVar1 & 8) == 0) || (*(char *)(iVar2 + 0x2d) < '\n')) &&
       ((*(char *)(iVar2 + 0x1a) != '\0' ||
        (((*(ushort *)(iVar2 + 0x17) & 0x10) == 0 && (cVar3 == '\0')))))) {
      if (cVar3 != '\0') {
        bVar4 = cVar3 + 1;
        if (0x24 < bVar4) {
          melee_object_clear_owner(param_1);
          bVar4 = 0;
        }
        entity_set_color(param_1,bVar4);
      }
    }
    else {
      if (cVar3 == '\0') {
        bVar4 = 0x24;
      }
      else {
        bVar4 = cVar3 - 1;
        if (bVar4 < 0x21) {
          entity_set_class(param_1,4);
          bVar4 = 0;
        }
      }
      entity_set_color(param_1,bVar4);
      uVar1 = 0;
      *(undefined1 *)(iVar2 + 0x1a) = 0;
      play_sfx(*(ushort *)(iVar2 + 0x54),1);
    }
  }
  bVar4 = (byte)uVar1 & 0x10;
  if (((uVar1 & 0x10) != 0) && (*(char *)(iVar2 + 0x1a) == '\0')) {
    cVar3 = ship_add_energy(iVar2,-5);
    bVar4 = 0;
    if (cVar3 != '\0') {
      entity_set_color(param_1,0x20);
      entity_set_class(param_1,3);
      *(undefined1 *)(iVar2 + 0x1a) = *(undefined1 *)(iVar2 + 0x27);
      bVar4 = play_sfx(*(ushort *)(iVar2 + 0x54),1);
    }
  }
  return bVar4;
}

/* ---- FUN_0004ea20 @ 0x0004ea20  size=1 ---- */
void FUN_0004ea20(void)

{
  return;
}

/* ---- FUN_0004ea30 @ 0x0004ea30  size=17 ---- */
void FUN_0004ea30(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1e) = 6;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x23) = 0;
  return;
}

/* ---- FUN_0004ea50 @ 0x0004ea50  size=3 ---- */
undefined1 FUN_0004ea50(void)

{
  return 0x2a;
}

/* ---- FUN_0004ea70 @ 0x0004ea70  size=120 ---- */
void FUN_0004ea70(int param_1)

{
  short sVar1;
  int iVar2;
  byte local_10 [4];
  
  local_10[0] = *(byte *)(param_1 + 0x1e);
  if (*(char *)(param_1 + 0x23) == '\0') {
    iVar2 = FUN_00049660(param_1,(char *)local_10);
    if (0 < iVar2) {
      *(byte *)(param_1 + 0x1e) = local_10[0];
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
    }
    *(undefined1 *)(param_1 + 0x23) = 0;
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  sVar1 = (0x3c - *(short *)(param_1 + 0x20)) * 4 + 0x28;
  if (0x4f < sVar1) {
    sVar1 = 0x50;
  }
  vec_set_polar((byte *)(param_1 + 0x26),(int)sVar1 << 0x11,local_10[0]);
  return;
}

/* ---- FUN_0004eaf0 @ 0x0004eaf0  size=469 ---- */
void FUN_0004eaf0(int param_1)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  char cVar5;
  undefined4 *puVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int local_40;
  undefined4 local_3c;
  uint local_38;
  uint local_34;
  ushort local_30;
  undefined2 local_2e;
  undefined1 local_2c;
  undefined1 local_2b;
  uint local_28;
  undefined4 local_24;
  uint local_20;
  char local_1c;
  
  iVar2 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(param_1 + 0x1c) & 4) == 0) {
    iVar3 = *(int *)(iVar2 + 0x12);
    local_1c = '\0';
    iVar7 = melee_object_last();
    while (iVar9 = iVar7, iVar9 != 0) {
      if (iVar9 == 0) {
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)(iVar9 + 4);
      }
      if ((iVar2 != *(int *)(iVar9 + 0x3f)) && ((*(ushort *)(iVar9 + 0x1c) & 0x50) == 0)) {
        cVar5 = entity_get_class(iVar9);
        if ((cVar5 == '\x03') && (cVar5 = entity_get_color(iVar9), cVar5 == '\0')) {
          bVar4 = false;
        }
        else {
          bVar4 = true;
        }
        if (bVar4) {
          uVar8 = coord_delta_wrap_x(*(int *)(iVar9 + 0x37) - *(int *)(iVar3 + 0x37));
          local_20 = uVar8;
          local_28 = coord_delta_wrap_y(*(int *)(iVar9 + 0x3b) - *(int *)(iVar3 + 0x3b));
          iVar9 = (int)((uVar8 ^ (int)uVar8 >> 0x1f) - ((int)uVar8 >> 0x1f)) >> 0x10;
          iVar10 = (int)((local_28 ^ (int)local_28 >> 0x1f) - ((int)local_28 >> 0x1f)) >> 0x10;
          local_24 = 0x2ad;
          if ((uint)(iVar9 * iVar9 + iVar10 * iVar10) < 0x728ea) {
            if (local_1c == '\0') {
              cVar5 = ship_add_energy(iVar2,-2);
              if (cVar5 == '\0') {
                return;
              }
              play_sfx(0xe94,1);
              local_1c = '\x01';
              *(undefined1 *)(iVar2 + 0x1a) = *(undefined1 *)(iVar2 + 0x27);
            }
            local_40 = *(int *)(iVar3 + 0x37);
            local_3c = *(undefined4 *)(iVar3 + 0x3b);
            local_38 = local_20;
            local_2c = 0;
            local_34 = local_28;
            local_30 = *(ushort *)(iVar3 + 0x1c) & 3 | 0x100;
            local_2e = 0;
            local_2b = 0xf;
            puVar6 = weapon_spawn_laser(&local_40);
            *(undefined4 *)((int)puVar6 + 0x43) = 0;
            *(int *)((int)puVar6 + 0x3f) = iVar2;
            melee_object_append((int)puVar6);
          }
        }
      }
    }
  }
  else {
    puVar6 = melee_object_new("HUMAN POINT DEFENSE");
    uVar1 = *(ushort *)(param_1 + 0x1c);
    puVar6[6] = FUN_0004eaf0;
    *(int *)((int)puVar6 + 0x3f) = iVar2;
    *(ushort *)(puVar6 + 7) = uVar1 & 3 | 0x448;
    melee_object_append((int)puVar6);
  }
  return;
}

/* ---- FUN_0004ecd0 @ 0x0004ecd0  size=199 ---- */
undefined4 FUN_0004ecd0(int param_1,int *param_2)

{
  int iVar1;
  undefined4 *puVar2;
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
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x8000;
  local_22 = 1;
  local_20 = 4;
  local_26 = 0x83;
  local_24 = 0x28;
  local_1b = FUN_0004ea70;
  local_1d = 0x3c;
  local_17 = 10;
  local_15 = 0x2c;
  local_14 = 0x2d;
  puVar2 = weapon_spawn_missile(&local_30);
  *param_2 = (int)puVar2;
  *puVar2 = "Human Missile";
  *(undefined1 *)(*param_2 + 0x23) = 0;
  iVar1 = *param_2;
  *(undefined1 *)(iVar1 + 0x24) = 4;
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

/* ---- FUN_0004eda0 @ 0x0004eda0  size=70 ---- */
void FUN_0004eda0(undefined4 *param_1,int *param_2,int param_3)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x3f);
  if ((*(char *)(iVar1 + 0x1a) == '\0') &&
     (((param_2[4] != 0 && (*(ushort *)((int)param_2 + 0x15) < 3)) ||
      ((*param_2 != 0 && (*(ushort *)((int)param_2 + 5) < 5)))))) {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 0x10;
  }
  else {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & 0xef;
  }
  param_2[4] = 0;
  FUN_00048c00(param_1,(int)param_2,param_3);
  if (((*(char *)(iVar1 + 0x19) == '\0') && (*param_2 != 0)) &&
     (((*(byte *)(iVar1 + 0x16) & 3) == 0 || (*(ushort *)((int)param_2 + 5) < 0xd)))) {
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) | 8;
  }
  return;
}

/* ---- FUN_0004ee10 @ 0x0004ee10  size=36 ---- */
void FUN_0004ee10(int param_1)

{
  if (((*(ushort *)(*(int *)(param_1 + 0x3f) + 0x17) & 0x10) != 0) &&
     (*(char *)(*(int *)(param_1 + 0x3f) + 0x1a) == '\0')) {
    FUN_0004eaf0(param_1);
  }
  return;
}

/* ---- FUN_0004ee40 @ 0x0004ee40  size=33 ---- */
void FUN_0004ee40(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x1d) = 0x1c;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x22) = 5;
  iVar1 = *(int *)(param_1 + 0x3f);
  *(undefined1 *)(iVar1 + 0x2e) = 0x18;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x2d) = *(undefined1 *)(iVar1 + 0x2e);
  return;
}

/* ---- FUN_0004ee70 @ 0x0004ee70  size=3 ---- */
undefined1 FUN_0004ee70(void)

{
  return 0x12;
}

/* ---- FUN_0004ee90 @ 0x0004ee90  size=94 ---- */
void FUN_0004ee90(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((*(char *)(iVar1 + 0x2b) != '\0') &&
     (cVar2 = *(char *)(iVar1 + 0x27) + '\x01', *(char *)(iVar1 + 0x27) = cVar2, '\b' < cVar2)) {
    *(undefined2 *)(param_1 + 0x20) = 1;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x10;
    return;
  }
  *(short *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) + 1;
  if (*(char *)(param_1 + 0x23) != '\0') {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
    return;
  }
  entity_next_frame(param_1);
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  *(undefined1 *)(param_1 + 0x23) = 0;
  return;
}

/* ---- FUN_0004eef0 @ 0x0004eef0  size=209 ---- */
void FUN_0004eef0(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  byte local_18 [4];
  
  if (*(char *)(param_1 + 0x25) == '\0') {
    if (*(int *)(param_1 + 0x43) == 0) {
      iVar1 = FUN_00049660(param_1,(char *)local_18);
      if (iVar1 < 0) {
        vec_zero((undefined1 *)(param_1 + 0x26));
        FUN_0004ee90(param_1);
        return;
      }
    }
    iVar1 = *(int *)(param_1 + 0x33);
    iVar5 = *(int *)(*(int *)(param_1 + 0x43) + 0x33);
    uVar2 = coord_delta_wrap_x(*(int *)(*(int *)(param_1 + 0x43) + 0x2f) - *(int *)(param_1 + 0x2f))
    ;
    uVar3 = coord_delta_wrap_y(iVar5 - iVar1);
    uVar4 = vec_angle_from_xy(uVar3,uVar2);
    local_18[0] = (byte)uVar4;
    iVar5 = (int)((uVar2 ^ (int)uVar2 >> 0x1f) - ((int)uVar2 >> 0x1f)) >> 0x10;
    iVar1 = (int)((uVar3 ^ (int)uVar3 >> 0x1f) - ((int)uVar3 >> 0x1f)) >> 0x10;
    if (0xfffff < (uint)(iVar5 * iVar5 + iVar1 * iVar1)) {
      vec_zero((byte *)(param_1 + 0x26));
      FUN_0004ee90(param_1);
      return;
    }
    *(undefined1 *)(param_1 + 0x25) = 4;
    vec_set_polar((byte *)(param_1 + 0x26),0x80000,local_18[0]);
  }
  else {
    *(char *)(param_1 + 0x25) = *(char *)(param_1 + 0x25) + -1;
  }
  FUN_0004ee90(param_1);
  return;
}

/* ---- FUN_0004efd0 @ 0x0004efd0  size=123 ---- */
void FUN_0004efd0(int param_1)

{
  uint local_18;
  uint local_14;
  
  vec_get(param_1 + 0x26,&local_14,&local_18);
  local_14 = (int)local_14 / 2;
  local_18 = (int)local_18 / 2;
  vec_set_xy((undefined1 *)(param_1 + 0x26),local_14,local_18);
  if (((int)((local_14 ^ (int)local_14 >> 0x1f) - ((int)local_14 >> 0x1f)) < 0x10000) &&
     ((int)((local_18 ^ (int)local_18 >> 0x1f) - ((int)local_18 >> 0x1f)) < 0x10000)) {
    *(code **)(param_1 + 0xc) = FUN_0004eef0;
  }
  FUN_0004ee90(param_1);
  return;
}

/* ---- FUN_0004f050 @ 0x0004f050  size=14 ---- */
void FUN_0004f050(int param_1)

{
  entity_next_frame(param_1);
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  return;
}

/* ---- FUN_0004f060 @ 0x0004f060  size=94 ---- */
void FUN_0004f060(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  projectile_impact(param_1,param_2,param_1,param_6,param_5,param_6);
  if ((*(ushort *)(param_1 + 0x1c) & 0x10) != 0) {
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) & 0x8f | 0x60;
    *(undefined2 *)(param_1 + 0x20) = 5;
    entity_set_class(param_1,4);
    entity_set_sprite_set(param_1,0x30);
    *(code **)(param_1 + 0xc) = FUN_0004f050;
  }
  return;
}
