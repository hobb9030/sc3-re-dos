/* ==================================================================
 * src_reconstructed/game/misc/batch_04c9f0_04e350.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_0004c9f0@0004c9f0, FUN_0004ca30@0004ca30, FUN_0004ca90@0004ca90, FUN_0004cab0@0004cab0, FUN_0004cad0@0004cad0, FUN_0004cb90@0004cb90, FUN_0004cc80@0004cc80, FUN_0004cc90@0004cc90, FUN_0004d1c0@0004d1c0, FUN_0004d560@0004d560, FUN_0004d750@0004d750, FUN_0004d760@0004d760, FUN_0004d7a0@0004d7a0, FUN_0004d860@0004d860, FUN_0004d8a0@0004d8a0, FUN_0004d960@0004d960, FUN_0004da80@0004da80, FUN_0004db30@0004db30, FUN_0004dba0@0004dba0, FUN_0004dbb0@0004dbb0, FUN_0004dbd0@0004dbd0, FUN_0004dd70@0004dd70, FUN_0004e030@0004e030, FUN_0004e1f0@0004e1f0, FUN_0004e350@0004e350
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_0004c9f0 @ 0x0004c9f0  size=59 ---- */
void FUN_0004c9f0(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) &&
      (*(char *)(iVar1 + 0x2b) < *(char *)(iVar1 + 0x2c))) || ('\0' < *(char *)(iVar1 + 0x1a))) {
    *(byte *)(iVar1 + 0x17) = *(byte *)(iVar1 + 0x17) & 0xf7;
    *(byte *)(iVar1 + 0x16) = *(byte *)(iVar1 + 0x16) & 0xf7;
  }
  return;
}

/* ---- FUN_0004ca30 @ 0x0004ca30  size=89 ---- */
void FUN_0004ca30(int param_1)

{
  int iVar1;
  char cVar2;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) &&
     (*(char *)(iVar1 + 0x2b) < *(char *)(iVar1 + 0x2c))) {
    cVar2 = ship_add_energy(iVar1,-2);
    if (cVar2 != '\0') {
      play_sfx(*(ushort *)(iVar1 + 0x54),1);
      ship_add_crew(iVar1,'\x01');
      *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
    }
  }
  return;
}

/* ---- FUN_0004ca90 @ 0x0004ca90  size=26 ---- */
void FUN_0004ca90(int param_1)

{
  int iVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x22) = 5;
  iVar1 = *(int *)(param_1 + 0x3f);
  *(undefined1 *)(iVar1 + 0x2d) = 0x14;
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x2e) = *(undefined1 *)(iVar1 + 0x2d);
  return;
}

/* ---- FUN_0004cab0 @ 0x0004cab0  size=3 ---- */
undefined1 FUN_0004cab0(void)

{
  return 0x28;
}

/* ---- FUN_0004cad0 @ 0x0004cad0  size=191 ---- */
undefined4 FUN_0004cad0(int param_1,int *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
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
  
  iVar1 = *(int *)(param_1 + 0x3f);
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  local_1e = *(undefined1 *)(param_1 + 0x1e);
  local_24 = 0x23;
  local_22 = 2;
  local_26 = 0x50;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_1d = 0x40;
  local_20 = 1;
  local_1b = FUN_0004cc90;
  local_17 = 1;
  local_15 = 0x25;
  local_14 = 0;
  puVar2 = weapon_spawn_missile(&local_30);
  *param_2 = (int)puVar2;
  *(int *)((int)puVar2 + 0x3f) = iVar1;
  *(code **)(*param_2 + 0x14) = FUN_0004d1c0;
  *(undefined1 *)(*param_2 + 0x25) = 0;
  uVar3 = melee_rand('\0');
  iVar4 = ((uVar3 & 1) != 0) + 0xe8a;
  *(short *)(iVar1 + 0x50) = (short)iVar4;
  return CONCAT31((int3)((uint)iVar4 >> 8),1);
}

/* ---- FUN_0004cb90 @ 0x0004cb90  size=144 ---- */
void FUN_0004cb90(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  byte bVar6;
  
  iVar4 = *(int *)((int)param_1 + 0x3f);
  piVar1 = param_2 + 4;
  if ((*piVar1 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    iVar5 = *piVar1;
    if ((*(ushort *)(iVar5 + 0x1c) >> 8 & 4) == 0) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else if ((*(char *)(iVar5 + 0x22) != '\0') || ((*(ushort *)(iVar5 + 0x1c) >> 8 & 0x40) != 0)) {
      uVar3 = *(ushort *)((int)param_2 + 0x15);
      *(ushort *)((int)param_2 + 0x15) = uVar3 >> 1;
      if (uVar3 >> 1 == 0) {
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
  *(undefined1 *)((int)param_2 + 7) = 2;
  FUN_00048c00(param_1,(int)param_2,param_3);
  if (((*(char *)(iVar4 + 0x1a) == '\0') &&
      (*(byte *)(iVar4 + 0x16) = *(byte *)(iVar4 + 0x16) & 0xef, *param_2 != 0)) &&
     (*(ushort *)((int)param_2 + 5) < 0x16)) {
    *(byte *)(iVar4 + 0x16) = *(byte *)(iVar4 + 0x16) | 0x10;
  }
  if (*(char *)(iVar4 + 0x19) == '\0') {
    bVar2 = *(byte *)(iVar4 + 0x16);
    bVar6 = *(byte *)(iVar4 + 0x16) & 0xf7;
    *(byte *)(iVar4 + 0x16) = bVar6;
    if (((bVar2 & 0x10) == 0) && (*(char *)(iVar4 + 0x27) < '\x10')) {
      *(byte *)(iVar4 + 0x16) = bVar6 | 8;
    }
  }
  return;
}

/* ---- FUN_0004cc80 @ 0x0004cc80  size=8 ---- */
void FUN_0004cc80(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x27) = 0;
  return;
}

/* ---- FUN_0004cc90 @ 0x0004cc90  size=1320 ---- */
void FUN_0004cc90(int param_1)

{
  longlong lVar1;
  bool bVar2;
  ushort uVar3;
  short sVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  char cVar12;
  int iVar13;
  int local_44;
  int local_38;
  uint local_34;
  byte local_30;
  ushort local_2c;
  byte local_24;
  byte local_20;
  byte local_1c;
  
  iVar9 = *(int *)(param_1 + 0x3f);
  *(short *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) + 1;
  if ((iVar9 != 0) && (*(char *)(iVar9 + 0x2b) != '\0')) {
    cVar12 = *(char *)(iVar9 + 0x27) + '\x01';
    *(char *)(iVar9 + 0x27) = cVar12;
    if (cVar12 < '\x11') {
      if (*(char *)(param_1 + 0x25) != '\0') {
        *(char *)(param_1 + 0x25) = *(char *)(param_1 + 0x25) + -1;
        return;
      }
      local_44 = 0;
      local_20 = 0;
      local_38 = 0;
      local_34 = 0xffffffff;
      local_2c = *(ushort *)(param_1 + 0x1c) & 3;
      iVar13 = melee_object_first();
      local_1c = 0;
      local_24 = local_1c;
      while (iVar13 != 0) {
        uVar3 = *(ushort *)(iVar13 + 0x1c) & 3;
        local_1c = local_24;
        if (*(byte *)(iVar13 + 0x22) < 0x65) {
          if ((((uVar3 != 0) && (uVar3 != local_2c)) &&
              ((*(char *)(iVar13 + 0x22) != '\0' || ((*(ushort *)(iVar13 + 0x1c) >> 8 & 0x40) != 0))
              )) && (((*(ushort *)(iVar13 + 0x1c) & 4) == 0 ||
                     ((*(ushort *)(iVar13 + 0x1c) >> 8 & 4) == 0)))) {
            cVar12 = entity_get_class(iVar13);
            if ((cVar12 == '\x03') && (cVar12 = entity_get_color(iVar13), cVar12 == '\0')) {
              bVar2 = false;
            }
            else {
              bVar2 = true;
            }
            if (bVar2) {
              uVar5 = coord_delta_wrap_x(*(int *)(iVar13 + 0x37) -
                                         *(int *)(*(int *)(iVar9 + 0x12) + 0x37));
              uVar6 = coord_delta_wrap_y(*(int *)(iVar13 + 0x3b) -
                                         *(int *)(*(int *)(iVar9 + 0x12) + 0x3b));
              uVar8 = vec_angle_from_xy(uVar6,uVar5);
              iVar7 = (int)((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f)) >> 0x10;
              iVar11 = (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) >> 0x10;
              uVar5 = iVar7 * iVar7 + iVar11 * iVar11;
              if (((0x3200 < uVar5) && (uVar5 < local_34)) &&
                 (((*(ushort *)(iVar13 + 0x1c) & 0xc004) != 0 ||
                  (uVar6 = (int)*(uint *)(iVar13 + 0x27) >> 0x1f,
                  iVar11 = (int)((*(uint *)(iVar13 + 0x27) ^ uVar6) - uVar6) >> 0x10,
                  uVar6 = (int)*(uint *)(iVar13 + 0x2b) >> 0x1f,
                  iVar7 = (int)((*(uint *)(iVar13 + 0x2b) ^ uVar6) - uVar6) >> 0x10,
                  (uint)(iVar11 * iVar11 + iVar7 * iVar7) < 0x396c)))) {
                local_30 = (byte)uVar8;
                local_1c = local_30;
                local_38 = iVar13;
                local_34 = uVar5;
              }
            }
          }
        }
        else {
          uVar5 = coord_delta_wrap_x(*(int *)(iVar13 + 0x37) - *(int *)(param_1 + 0x37));
          uVar6 = coord_delta_wrap_y(*(int *)(iVar13 + 0x3b) - *(int *)(param_1 + 0x3b));
          vec_angle_from_xy(uVar6,uVar5);
          iVar11 = (int)((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f)) >> 0x10;
          iVar7 = (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) >> 0x10;
          if ((uint)(iVar7 * iVar7 + iVar11 * iVar11) < 90000) {
            uVar5 = vec_angle_from_xy(uVar6,uVar5);
            local_20 = (byte)uVar5;
            local_44 = iVar13;
          }
        }
        local_24 = local_1c;
        if (iVar13 == 0) {
          iVar13 = 0;
        }
        else {
          iVar13 = *(int *)(iVar13 + 8);
        }
      }
      if (local_38 == 0) {
        local_24 = (char)((*(char *)(iVar9 + 0x27) * 0x20 + -0x20) / 2) +
                   *(char *)(*(int *)(iVar9 + 0x12) + 0x1e);
        uVar5 = coord_delta_wrap_x(((uint)((longlong)
                                           *(int *)(&DAT_000c2220 +
                                                   ((ushort)(local_24 + 0x40) & 0xff) * 4) *
                                          0x1c20000) >> 0x10 |
                                   (int)((ulonglong)
                                         ((longlong)
                                          *(int *)(&DAT_000c2220 +
                                                  ((ushort)(local_24 + 0x40) & 0xff) * 4) *
                                         0x1c20000) >> 0x20) << 0x10) +
                                   (*(int *)(*(int *)(iVar9 + 0x12) + 0x37) -
                                   *(int *)(param_1 + 0x37)));
        iVar11 = *(int *)(*(int *)(iVar9 + 0x12) + 0x3b) - *(int *)(param_1 + 0x3b);
        iVar9 = *(int *)(&DAT_000c2220 + (uint)local_24 * 4);
        iVar13 = 0x1c20000;
      }
      else {
        uVar6 = isqrt32(local_34);
        if (uVar6 < 0x1131) {
          if (0x898 < uVar6) {
            uVar6 = 0x898;
          }
        }
        else {
          uVar6 = uVar6 >> 1;
        }
        iVar13 = ((int)*(char *)(iVar9 + 0x27) / 2) * 0x3c *
                 ((char)(*(byte *)(iVar9 + 0x27) & 1) * 2 + -1) * 0x10000;
        lVar1 = (longlong)(int)(uVar6 << 0x10) *
                (longlong)*(int *)(&DAT_000c2220 + ((ushort)(local_24 + 0x40) & 0xff) * 4);
        uVar5 = coord_delta_wrap_x(((*(int *)(*(int *)(iVar9 + 0x12) + 0x37) -
                                    *(int *)(param_1 + 0x37)) +
                                   ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10))
                                   - ((uint)((longlong)iVar13 *
                                            (longlong)*(int *)(&DAT_000c2220 + (uint)local_24 * 4))
                                      >> 0x10 |
                                     (int)((ulonglong)
                                           ((longlong)iVar13 *
                                           (longlong)*(int *)(&DAT_000c2220 + (uint)local_24 * 4))
                                          >> 0x20) << 0x10));
        lVar1 = (longlong)(int)(uVar6 << 0x10) *
                (longlong)*(int *)(&DAT_000c2220 + (uint)local_24 * 4);
        iVar11 = (*(int *)(*(int *)(iVar9 + 0x12) + 0x3b) - *(int *)(param_1 + 0x3b)) +
                 ((uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10);
        iVar9 = *(int *)(&DAT_000c2220 + ((ushort)(local_24 + 0x40) & 0xff) * 4);
      }
      uVar6 = coord_delta_wrap_y(((uint)((longlong)iVar13 * (longlong)iVar9) >> 0x10 |
                                 (int)((ulonglong)((longlong)iVar13 * (longlong)iVar9) >> 0x20) <<
                                 0x10) + iVar11);
      uVar8 = vec_angle_from_xy(uVar6,uVar5);
      if (((local_44 != 0) &&
          (sVar4 = (short)((int)(((uVar8 & 0xff) - (uint)local_20) + 0x140) % 0x100), 0 < sVar4)) &&
         (sVar4 < 0x80)) {
        if ((int)((uint)local_20 - (uVar8 & 0xff)) < 0x80) {
          cVar12 = local_20 - 0x40;
        }
        else {
          cVar12 = local_20 + 0x40;
        }
        *(char *)(param_1 + 0x1e) = cVar12;
        vec_set_polar((byte *)(param_1 + 0x26),0x460000,*(byte *)(param_1 + 0x1e));
        return;
      }
      iVar9 = (int)((uVar5 ^ (int)uVar5 >> 0x1f) - ((int)uVar5 >> 0x1f)) >> 0x10;
      iVar13 = (int)((uVar6 ^ (int)uVar6 >> 0x1f) - ((int)uVar6 >> 0x1f)) >> 0x10;
      uVar10 = isqrt32(iVar13 * iVar13 + iVar9 * iVar9);
      if (0x46 < uVar10) {
        *(byte *)(param_1 + 0x1e) = (byte)uVar8;
        vec_set_polar((byte *)(param_1 + 0x26),0x460000,(byte)uVar8);
        return;
      }
      *(byte *)(param_1 + 0x1e) = local_24;
      *(uint *)(param_1 + 0x37) = *(int *)(param_1 + 0x37) + uVar5;
      *(uint *)(param_1 + 0x3b) = *(int *)(param_1 + 0x3b) + uVar6;
      vec_zero((byte *)(param_1 + 0x26));
    }
    else {
      iVar11 = 0;
      iVar13 = *(int *)(param_1 + 4);
      while (iVar13 != 0) {
        if (((*(ushort *)(iVar13 + 0x1c) & 4) == 0) && (iVar9 == *(int *)(iVar13 + 0x3f))) {
          iVar11 = iVar13;
        }
        if (iVar13 == 0) {
          iVar13 = 0;
        }
        else {
          iVar13 = *(int *)(iVar13 + 4);
        }
      }
      if (iVar11 != 0) {
        *(undefined2 *)(iVar11 + 0x20) = 0;
        *(byte *)(iVar11 + 0x1c) = *(byte *)(iVar11 + 0x1c) | 0x10;
      }
    }
  }
  return;
}

/* ---- FUN_0004d1c0 @ 0x0004d1c0  size=916 ---- */
void FUN_0004d1c0(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  byte *pbVar1;
  byte bVar2;
  byte bVar3;
  longlong lVar4;
  longlong lVar5;
  byte bVar6;
  ushort uVar7;
  uint uVar8;
  uint uVar9;
  undefined4 *puVar10;
  int iVar11;
  ushort local_28;
  ushort local_24;
  
  if ((*(int *)(param_1 + 0x3f) != *(int *)(param_2 + 0x3f)) ||
     ((*(ushort *)(param_2 + 0x1c) & 4) != 0)) {
    if (((*(ushort *)(param_2 + 0x1c) >> 8 & 4) != 0) || (*(short *)(param_2 + 0x20) == 1)) {
      entity_take_damage(param_2,'\x01');
      if (*(char *)(param_2 + 0x1f) != '\0') {
        *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x80;
      }
      play_sfx(0xe76,1);
    }
    *(undefined1 *)(param_1 + 0x22) = 10;
    uVar8 = coord_delta_wrap_x(*(int *)(param_1 + 0x37) - *(int *)(param_2 + 0x37));
    uVar9 = coord_delta_wrap_y(*(int *)(param_1 + 0x3b) - *(int *)(param_2 + 0x3b));
    uVar8 = vec_angle_from_xy(uVar9,uVar8);
    bVar6 = (char)uVar8 + 0x80;
    bVar2 = *(byte *)(param_1 + 0x22);
    bVar3 = *(byte *)(param_2 + 0x22);
    iVar11 = (int)(short)(((uint)bVar3 * 0x78) / ((uint)bVar3 + (uint)*(byte *)(param_1 + 0x22))) <<
             0x10;
    lVar4 = (longlong)iVar11 * (longlong)*(int *)(&DAT_000c2220 + (uVar8 & 0xff) * 4);
    lVar5 = (longlong)iVar11 *
            (longlong)*(int *)(&DAT_000c2220 + ((ushort)((short)(uVar8 & 0xff) + 0x40) & 0xff) * 4);
    vec_set_xy((undefined1 *)(param_1 + 0x26),
               (uint)lVar5 >> 0x10 | (int)((ulonglong)lVar5 >> 0x20) << 0x10,
               (uint)lVar4 >> 0x10 | (int)((ulonglong)lVar4 >> 0x20) << 0x10);
    if ((*(byte *)(param_2 + 0x22) + 1 < 0x65) && (*(char *)(param_2 + 0x4b) != '\x02')) {
      if ((*(ushort *)(param_2 + 0x1c) & 4) != 0) {
        pbVar1 = (byte *)(*(int *)(param_2 + 0x3f) + 0x17);
        *pbVar1 = *pbVar1 & 0x3f;
        if ((*(ushort *)(param_2 + 0x1c) >> 8 & 2) == 0) {
          if ((CONCAT11((char)(*(ushort *)(param_2 + 0x1c) >> 8),*(char *)(param_2 + 0x23)) & 0x2ff)
              == 0) {
            *(char *)(param_2 + 0x23) = *(char *)(param_2 + 0x23) + '\x01';
          }
          if (*(byte *)(param_2 + 0x25) < 3) {
            *(byte *)(param_2 + 0x25) = *(byte *)(param_2 + 0x25) + 3;
          }
        }
      }
      local_28 = (ushort)bVar2;
      local_24 = (ushort)bVar3;
      iVar11 = (int)(short)((uint)((short)local_28 * 0x78) /
                           (uint)((int)(short)local_24 + (int)(short)local_28)) << 0x10;
      lVar4 = (longlong)iVar11 * (longlong)*(int *)(&DAT_000c2220 + (uint)bVar6 * 4);
      lVar5 = (longlong)iVar11 *
              (longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar6 + 0x40) & 0xff) * 4);
      vec_set_xy((undefined1 *)(param_2 + 0x26),
                 (uint)lVar5 >> 0x10 | (int)((ulonglong)lVar5 >> 0x20) << 0x10,
                 (uint)lVar4 >> 0x10 | (int)((ulonglong)lVar4 >> 0x20) << 0x10);
      if ((*(ushort *)(param_2 + 0x1c) & 4) == 0) {
        *(undefined1 *)(param_2 + 0x1e) = *(undefined1 *)(param_2 + 0x26);
      }
    }
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x80;
    *(byte *)(param_2 + 0x1c) = *(byte *)(param_2 + 0x1c) | 0x80;
    *(undefined1 *)(param_1 + 0x22) = 1;
    if ((*(ushort *)(param_2 + 0x1c) >> 8 & 4) == 0) {
      play_sfx(0xe76,1);
      *(char *)(param_1 + 0x1f) = *(char *)(param_1 + 0x1f) + -2;
    }
    else {
      uVar8 = *(byte *)(param_2 + 0x22) / 2 + 0xe76;
      uVar7 = (ushort)uVar8;
      if (0xe78 < uVar8) {
        uVar7 = 0xe79;
      }
      play_sfx(uVar7,1);
      if (*(byte *)(param_2 + 0x22) < *(byte *)(param_1 + 0x1f)) {
        *(byte *)(param_1 + 0x1f) = *(byte *)(param_1 + 0x1f) - *(byte *)(param_2 + 0x22);
      }
      else {
        *(undefined1 *)(param_1 + 0x1f) = 0;
      }
    }
    if (*(char *)(param_1 + 0x1f) == '\0') {
      *(undefined2 *)(param_1 + 0x20) = 0;
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0xd0;
      puVar10 = melee_object_new("WEAPON BLAST");
      melee_object_append((int)puVar10);
      *(ushort *)(puVar10 + 7) = *(ushort *)(param_1 + 0x1c) & 3 | 0x448;
      entity_set_class((int)puVar10,4);
      *(undefined4 *)((int)puVar10 + 0x2f) = param_5;
      *(undefined4 *)((int)puVar10 + 0x33) = param_6;
      bVar2 = *(byte *)(param_1 + 0x26);
      if (*(byte *)(param_1 + 0x25) != 0) {
        iVar11 = (int)(short)(ushort)*(byte *)(param_1 + 0x25) << 0x10;
        lVar4 = (longlong)iVar11 *
                (longlong)*(int *)(&DAT_000c2220 + ((ushort)(bVar2 + 0x40) & 0xff) * 4);
        *(uint *)((int)puVar10 + 0x2f) =
             *(int *)((int)puVar10 + 0x2f) +
             ((uint)lVar4 >> 0x10 | (int)((ulonglong)lVar4 >> 0x20) << 0x10);
        lVar4 = (longlong)iVar11 * (longlong)*(int *)(&DAT_000c2220 + (uint)(ushort)bVar2 * 4);
        *(int *)((int)puVar10 + 0x33) =
             *(int *)((int)puVar10 + 0x33) +
             ((uint)lVar4 >> 0x10 | (int)((ulonglong)lVar4 >> 0x20) << 0x10);
      }
      *(byte *)((int)puVar10 + 0x1e) = bVar2;
      entity_set_sprite_set((int)puVar10,(uint)*(byte *)(param_1 + 0x47));
      bVar2 = *(byte *)(puVar10[0x13] + 5);
      if (bVar2 < 2) {
        *(undefined2 *)(puVar10 + 8) = 1;
      }
      else {
        puVar10[3] = entity_play_animation;
        *(ushort *)(puVar10 + 8) = (ushort)bVar2;
        *(undefined1 *)((int)puVar10 + 0x25) = 0;
        *(undefined1 *)((int)puVar10 + 0x23) = 0;
      }
    }
  }
  return;
}

/* ---- FUN_0004d560 @ 0x0004d560  size=490 ---- */
void FUN_0004d560(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  longlong lVar4;
  longlong lVar5;
  bool bVar6;
  char cVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  undefined4 uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((*(ushort *)(iVar1 + 0x17) & 0x10) == 0) {
    return;
  }
  if (*(char *)(iVar1 + 0x1a) != '\0') {
    return;
  }
  iVar8 = melee_get_other_ship(param_1);
  if (iVar8 == 0) {
    return;
  }
  cVar7 = entity_get_class(iVar8);
  if ((cVar7 == '\x03') && (cVar7 = entity_get_color(iVar8), cVar7 == '\0')) {
    bVar6 = false;
  }
  else {
    bVar6 = true;
  }
  if ((bVar6) && (cVar7 = ship_add_energy(iVar1,-5), cVar7 != '\0')) {
    iVar15 = *(int *)(iVar8 + 0x3b);
    iVar16 = *(int *)(param_1 + 0x3b);
    uVar9 = coord_delta_wrap_x(*(int *)(iVar8 + 0x37) - *(int *)(param_1 + 0x37));
    uVar10 = coord_delta_wrap_y(iVar15 - iVar16);
    iVar17 = (int)((uVar9 ^ (int)uVar9 >> 0x1f) - ((int)uVar9 >> 0x1f)) >> 0x10;
    iVar15 = (int)((uVar10 ^ (int)uVar10 >> 0x1f) - ((int)uVar10 >> 0x1f)) >> 0x10;
    uVar9 = vec_angle_from_xy(uVar10,uVar9);
    uVar2 = *(undefined4 *)(iVar8 + 0x2f);
    iVar16 = 0;
    uVar3 = *(undefined4 *)(iVar8 + 0x33);
LAB_0004d652:
    do {
      uVar10 = melee_rand('\x01');
      iVar11 = isqrt32(iVar17 * iVar17 + iVar15 * iVar15);
      iVar11 = iVar11 * 0x10000 + ((int)(short)uVar10 << 0x10) % 0x9c40000;
      lVar4 = (longlong)iVar11 *
              (longlong)*(int *)(&DAT_000c2220 + ((ushort)((byte)uVar9 + 0x40) & 0xff) * 4);
      uVar10 = (uint)lVar4;
      lVar5 = (longlong)iVar11 * (longlong)*(int *)(&DAT_000c2220 + (uVar9 & 0xff) * 4);
      uVar12 = (uint)lVar5;
      iVar11 = *(int *)(param_1 + 0x3b);
      iVar13 = coord_wrap_x(*(int *)(param_1 + 0x37) +
                            (uVar10 >> 0x10 | (int)((ulonglong)lVar4 >> 0x20) << 0x10) +
                            (uint)((uVar10 >> 0xf & 1) != 0));
      *(int *)(iVar8 + 0x2f) = iVar13;
      iVar16 = iVar16 + 1;
      iVar11 = coord_wrap_y(iVar11 + (uVar12 >> 0x10 | (int)((ulonglong)lVar5 >> 0x20) << 0x10) +
                                     (uint)((uVar12 >> 0xf & 1) != 0));
      *(int *)(iVar8 + 0x33) = iVar11;
      if (iVar16 < 0x100) {
        uVar14 = FUN_00050550(iVar8);
        if ((char)uVar14 != '\0') goto LAB_0004d652;
      }
      uVar14 = FUN_00050700(iVar8);
    } while ((char)uVar14 != '\0');
    *(undefined4 *)(iVar8 + 0x37) = *(undefined4 *)(iVar8 + 0x2f);
    *(undefined4 *)(iVar8 + 0x3b) = *(undefined4 *)(iVar8 + 0x33);
    *(undefined4 *)(iVar8 + 0x2f) = uVar2;
    *(undefined4 *)(iVar8 + 0x33) = uVar3;
    play_sfx(*(ushort *)(iVar1 + 0x54),1);
    *(undefined1 *)(iVar1 + 0x1a) = 0xb;
  }
  return;
}

/* ---- FUN_0004d750 @ 0x0004d750  size=16 ---- */
undefined4 FUN_0004d750(char param_1)

{
  if (param_1 != '\0') {
    return 0x18;
  }
  return 0x14;
}

/* ---- FUN_0004d760 @ 0x0004d760  size=36 ---- */
void FUN_0004d760(int param_1)

{
  undefined4 uVar1;
  
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x28) = 6;
  uVar1 = FUN_0004d750('\x01');
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2c) = (char)uVar1;
  *(char *)(*(int *)(param_1 + 0x3f) + 0x2b) = (char)uVar1;
  return;
}

/* ---- FUN_0004d7a0 @ 0x0004d7a0  size=190 ---- */
void FUN_0004d7a0(int param_1)

{
  int iVar1;
  byte local_10 [4];
  
  if (*(byte *)(param_1 + 0x1f) < *(byte *)(param_1 + 0x22)) {
    *(ushort *)(param_1 + 0x20) = (ushort)*(byte *)(param_1 + 0x1f) * 0xd;
  }
  else {
    *(char *)(param_1 + 0x1f) =
         (char)((ulonglong)(longlong)(int)((uint)*(ushort *)(param_1 + 0x20) * 10 + 0x81) / 0x82);
  }
  *(undefined1 *)(param_1 + 0x22) = *(undefined1 *)(param_1 + 0x1f);
  iVar1 = 10 - (*(ushort *)(param_1 + 0x20) + 0xc) / 0xd;
  if ((short)iVar1 != (short)*(char *)(param_1 + 0x50)) {
    *(char *)(param_1 + 0x50) = (char)iVar1;
    *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  }
  if (*(char *)(param_1 + 0x23) == '\0') {
    local_10[0] = *(byte *)(param_1 + 0x26);
    iVar1 = FUN_00049660(param_1,(char *)local_10);
    if (0 < iVar1) {
      vec_set_polar((byte *)(param_1 + 0x26),0x400000,local_10[0]);
    }
    *(undefined1 *)(param_1 + 0x23) = 1;
  }
  else {
    *(char *)(param_1 + 0x23) = *(char *)(param_1 + 0x23) + -1;
  }
  return;
}

/* ---- FUN_0004d860 @ 0x0004d860  size=63 ---- */
void FUN_0004d860(int param_1)

{
  int iVar1;
  
  if (*(ushort *)(param_1 + 0x20) < (ushort)*(byte *)(param_1 + 0x25)) {
    entity_prev_frame(param_1);
  }
  else {
    entity_next_frame(param_1);
  }
  iVar1 = *(int *)(param_1 + 0x43);
  if (iVar1 != 0) {
    *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(iVar1 + 0x37);
    *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(iVar1 + 0x3b);
  }
  *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
  return;
}

/* ---- FUN_0004d8a0 @ 0x0004d8a0  size=185 ---- */
void FUN_0004d8a0(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  byte bVar1;
  short sVar2;
  undefined4 *puVar3;
  ushort local_14;
  
  bVar1 = *(byte *)(param_1 + 0x22);
  if ((*(int *)(param_2 + 0x3f) != *(int *)(param_1 + 0x3f)) ||
     ((*(ushort *)(param_2 + 0x1c) & 4) != 0)) {
    puVar3 = projectile_impact(param_1,param_2,param_6,param_1,param_5,param_6);
    if (puVar3 != (undefined4 *)0x0) {
      *(undefined4 *)((int)puVar3 + 0x3f) = *(undefined4 *)(param_1 + 0x3f);
      if ((*(ushort *)(param_2 + 0x1c) & 4) == 0) {
        *(uint *)((int)puVar3 + 0x43) = (*(ushort *)(param_2 + 0x1c) & 0xff) & 0xffffff04;
      }
      else {
        *(int *)((int)puVar3 + 0x43) = param_2;
      }
      local_14 = (ushort)bVar1;
      sVar2 = (short)((ulonglong)(longlong)((short)local_14 * 8 + 9) / 10);
      *(undefined4 *)((int)puVar3 + 0x2f) = *(undefined4 *)(param_2 + 0x2f);
      *(undefined4 *)((int)puVar3 + 0x33) = *(undefined4 *)(param_2 + 0x33);
      if (sVar2 == 0) {
        sVar2 = 1;
      }
      *(char *)((int)puVar3 + 0x25) = (char)sVar2;
      *(short *)(puVar3 + 8) = sVar2 * 2 + -1;
      puVar3[3] = FUN_0004d860;
      entity_set_sprite_set((int)puVar3,0x3a);
    }
  }
  return;
}

/* ---- FUN_0004d960 @ 0x0004d960  size=90 ---- */
void FUN_0004d960(undefined4 *param_1,int *param_2,int param_3)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  ushort local_18;
  
  if ((param_2[4] != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    iVar2 = param_2[4];
    local_18 = *(ushort *)(iVar2 + 0x1c) & 0x400;
    if ((local_18 == 0) || ((*(ushort *)(iVar2 + 0x1c) >> 8 & 0x40) != 0)) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else {
      *(undefined1 *)((int)param_2 + 0x17) = 1;
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  iVar2 = *(int *)((int)param_1 + 0x3f);
  if (*(char *)((int)param_2 + 0x17) == '\0') {
    *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xfb;
  }
  if (((*(char *)(iVar2 + 0x19) == '\0') && (*param_2 != 0)) &&
     ((*(ushort *)((int)param_2 + 5) < 0x11 || (*(char *)(iVar2 + 0x2b) == *(char *)(iVar2 + 0x2c)))
     )) {
    cVar1 = *(char *)((int)param_1 + 0x26);
    uVar3 = vec_angle_from_xy(*(int *)(*param_2 + 0x33) - *(int *)((int)param_1 + 0x33),
                              *(int *)(*param_2 + 0x2f) - *(int *)((int)param_1 + 0x2f));
    if (((byte)(((char)uVar3 - *(char *)((int)param_1 + 0x1e)) + 0x40U) < 0x81) &&
       (((*(ushort *)(iVar2 + 0x17) & 0x140) == 0 ||
        ((byte)(((char)uVar3 - (cVar1 + -0x80)) + 0x20U) < 0x41)))) {
      *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 8;
    }
  }
  if (*(char *)(iVar2 + 0x1a) == '\0') {
    *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) & 0xef;
    *(undefined2 *)(iVar2 + 0x49) = 0xc80;
    if (((*(char *)(iVar2 + 0x2b) < *(char *)(iVar2 + 0x2c)) &&
        (*(undefined2 *)(iVar2 + 0x49) = 0x1040, '\'' < *(char *)(iVar2 + 0x2d))) &&
       ((*(byte *)(iVar2 + 0x16) & 8) == 0)) {
      *(byte *)(iVar2 + 0x16) = *(byte *)(iVar2 + 0x16) | 0x10;
    }
  }
  return;
}

/* ---- FUN_0004da80 @ 0x0004da80  size=167 ---- */
undefined4 FUN_0004da80(int param_1,int *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int local_2c;
  undefined4 local_28;
  ushort local_24;
  undefined2 local_22;
  undefined2 local_20;
  undefined2 local_1e;
  undefined2 local_1c;
  undefined1 local_1a;
  undefined2 local_19;
  code *local_17;
  undefined2 local_13;
  undefined1 local_11;
  undefined1 local_10;
  
  local_2c = *(int *)(param_1 + 0x37);
  local_28 = *(undefined4 *)(param_1 + 0x3b);
  local_1a = *(undefined1 *)(param_1 + 0x1e);
  local_24 = *(ushort *)(param_1 + 0x1c) & 3 | 0x8000;
  local_1e = 10;
  local_1c = 10;
  local_19 = 0x82;
  local_22 = 0x57;
  local_20 = 0x20;
  local_17 = FUN_0004d7a0;
  local_13 = 0;
  local_11 = 0x39;
  local_10 = 0;
  puVar2 = weapon_spawn_missile(&local_2c);
  *param_2 = (int)puVar2;
  puVar2[5] = FUN_0004d8a0;
  iVar1 = *param_2;
  *(undefined1 *)(iVar1 + 0x23) = 3;
  return CONCAT31((int3)((uint)iVar1 >> 8),1);
}

/* ---- FUN_0004db30 @ 0x0004db30  size=110 ---- */
void FUN_0004db30(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_1 + 0x3f);
  if ((((*(ushort *)(iVar1 + 0x17) & 0x10) != 0) && (*(char *)(iVar1 + 0x1a) == '\0')) &&
     (*(char *)(iVar1 + 0x2b) < *(char *)(iVar1 + 0x2c))) {
    cVar2 = ship_add_energy(iVar1,-0x28);
    if (cVar2 != '\0') {
      play_sfx(0xe9d,1);
      iVar3 = (int)*(char *)(iVar1 + 0x2c) - (int)*(char *)(iVar1 + 0x2b);
      cVar2 = (char)iVar3;
      if (3 < iVar3) {
        cVar2 = '\x04';
      }
      ship_add_crew(iVar1,cVar2);
      *(undefined1 *)(iVar1 + 0x1a) = *(undefined1 *)(iVar1 + 0x27);
    }
  }
  return;
}

/* ---- FUN_0004dba0 @ 0x0004dba0  size=8 ---- */
void FUN_0004dba0(int param_1)

{
  *(undefined1 *)(*(int *)(param_1 + 0x3f) + 0x20) = 10;
  return;
}

/* ---- FUN_0004dbb0 @ 0x0004dbb0  size=3 ---- */
undefined1 FUN_0004dbb0(void)

{
  return 0x14;
}

/* ---- FUN_0004dbd0 @ 0x0004dbd0  size=412 ---- */
undefined4 FUN_0004dbd0(int param_1,int *param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int local_30;
  undefined4 local_2c;
  ushort local_28;
  undefined2 local_26;
  undefined2 local_24;
  undefined2 local_22;
  undefined2 local_20;
  char local_1e;
  undefined2 local_1d;
  undefined4 local_1b;
  undefined2 local_17;
  undefined1 local_15;
  undefined1 local_14;
  
  local_30 = *(int *)(param_1 + 0x37);
  local_2c = *(undefined4 *)(param_1 + 0x3b);
  local_26 = 100;
  local_24 = 0x28;
  local_22 = 1;
  local_17 = 1;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3;
  local_1d = 0x1e;
  local_20 = 2;
  local_1b = 0;
  local_15 = 0x27;
  local_14 = 0;
  local_1e = *(char *)(param_1 + 0x1e) + -8;
  puVar1 = weapon_spawn_missile(&local_30);
  *param_2 = (int)puVar1;
  *(undefined1 *)((int)puVar1 + 0x23) = 0;
  *(code **)(*param_2 + 0x14) = FUN_0004e660;
  *(code **)(*param_2 + 0x10) = FUN_0004e030;
  local_1e = *(char *)(param_1 + 0x1e) + '\b';
  puVar1 = weapon_spawn_missile(&local_30);
  param_2[1] = (int)puVar1;
  *(undefined1 *)((int)puVar1 + 0x23) = 1;
  *(code **)(param_2[1] + 0x14) = FUN_0004e660;
  *(code **)(param_2[1] + 0x10) = FUN_0004e030;
  local_28 = *(ushort *)(param_1 + 0x1c) & 3 | 0x100;
  local_26 = 99;
  local_20 = 4;
  local_1e = *(undefined1 *)(param_1 + 0x1e);
  puVar1 = weapon_spawn_missile(&local_30);
  param_2[2] = (int)puVar1;
  *(undefined1 *)((int)puVar1 + 0x23) = 0;
  *(code **)(param_2[2] + 0x14) = FUN_0004e6c0;
  entity_set_class(param_2[2],1);
  entity_set_color(param_2[2],0xff);
  local_1e = *(char *)(param_1 + 0x1e) + -4;
  puVar1 = weapon_spawn_missile(&local_30);
  param_2[3] = (int)puVar1;
  *(undefined1 *)((int)puVar1 + 0x23) = 0;
  *(code **)(param_2[3] + 0x14) = FUN_0004e6c0;
  entity_set_class(param_2[3],1);
  entity_set_color(param_2[3],0xff);
  local_1e = *(char *)(param_1 + 0x1e) + '\x04';
  puVar1 = weapon_spawn_missile(&local_30);
  param_2[4] = (int)puVar1;
  *(undefined1 *)((int)puVar1 + 0x23) = 0;
  *(code **)(param_2[4] + 0x14) = FUN_0004e6c0;
  entity_set_class(param_2[4],1);
  uVar2 = entity_set_color(param_2[4],0xff);
  return CONCAT31((int3)((uint)uVar2 >> 8),5);
}

/* ---- FUN_0004dd70 @ 0x0004dd70  size=222 ---- */
void FUN_0004dd70(undefined4 *param_1,int *param_2,int param_3)

{
  int *piVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  
  iVar5 = *(int *)((int)param_1 + 0x3f);
  piVar1 = param_2 + 4;
  if ((*piVar1 != 0) && (*(char *)((int)param_2 + 0x17) == '\x02')) {
    iVar6 = *piVar1;
    if ((*(ushort *)(iVar6 + 0x1c) >> 8 & 4) == 0) {
      *(undefined1 *)((int)param_2 + 0x17) = 0;
    }
    else if ((*(char *)(iVar6 + 0x22) != '\0') || ((*(ushort *)(iVar6 + 0x1c) >> 8 & 0x40) != 0)) {
      uVar4 = *(ushort *)((int)param_2 + 0x15);
      *(ushort *)((int)param_2 + 0x15) = uVar4 >> 1;
      if (uVar4 >> 1 == 0) {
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
  if (((*param_2 != 0) && (iVar6 = *(int *)(*param_2 + 0x3f), iVar6 != 0)) &&
     ((*(ushort *)(iVar6 + 0x29) & 0x20) == 0)) {
    if (*(char *)(iVar5 + 0x2b) < '\x06') {
LAB_0004de3b:
      *(undefined1 *)((int)param_2 + 7) = 1;
      *(byte *)(iVar5 + 0x16) = *(byte *)(iVar5 + 0x16) | 0x10;
    }
    else if ((*(ushort *)(iVar6 + 0x29) >> 8 & 0x20) == 0) {
      if (*(char *)(iVar5 + 0x2b) < '\v') goto LAB_0004de3b;
      *(undefined1 *)((int)param_2 + 7) = 0;
    }
    else {
      *(undefined1 *)((int)param_2 + 7) = 2;
    }
  }
  FUN_00048c00(param_1,(int)param_2,param_3);
  if ((((*(byte *)(iVar5 + 0x16) & 8) != 0) &&
      ((byte)((*(char *)((int)param_1 + 0x1e) - *(char *)((int)param_1 + 0x26)) + 0x20U) < 0x41)) &&
     (uVar8 = (int)*(uint *)((int)param_1 + 0x27) >> 0x1f,
     iVar9 = (int)((*(uint *)((int)param_1 + 0x27) ^ uVar8) - uVar8) >> 0x10,
     uVar8 = (int)*(uint *)((int)param_1 + 0x2b) >> 0x1f,
     iVar6 = (int)((*(uint *)((int)param_1 + 0x2b) ^ uVar8) - uVar8) >> 0x10,
     0x12bf < (uint)(iVar6 * iVar6 + iVar9 * iVar9))) {
    *(byte *)(iVar5 + 0x16) = *(byte *)(iVar5 + 0x16) & 0xf7;
  }
  if (*(char *)(iVar5 + 0x1a) != '\0') {
    return;
  }
  bVar2 = *(byte *)(iVar5 + 0x16);
  *(byte *)(iVar5 + 0x16) = bVar2 & 0xef;
  if ((param_2[4] == 0) || (*(char *)((int)param_2 + 0x17) != '\x02')) {
    if (*param_2 == 0) goto LAB_0004dfff;
    if (*(char *)((int)param_2 + 7) == '\0') {
      if (((*(char *)(iVar5 + 0x2d) < '\x05') ||
          ((cVar3 = *(char *)(iVar5 + 0x2b), uVar8 = melee_rand('\0'),
           (uint)((int)cVar3 / 5) < (uint)(int)(short)uVar8 / 0x147 ||
           (*(char *)(iVar5 + 0x23) != '\0')))) ||
         (((*(ushort *)(iVar5 + 0x17) & 0x10) != 0 && ((*(ushort *)(iVar5 + 0x17) & 0xc0) != 0))))
      goto LAB_0004dfff;
    }
    else {
      if (*(char *)((int)param_2 + 7) != '\x02') goto LAB_0004dfff;
      uVar8 = coord_delta_wrap_x(*(int *)(*param_2 + 0x37) - *(int *)((int)param_1 + 0x37));
      uVar7 = coord_delta_wrap_y(*(int *)(*param_2 + 0x3b) - *(int *)((int)param_1 + 0x3b));
      uVar8 = vec_angle_from_xy(uVar7,uVar8);
      cVar3 = *(char *)(iVar5 + 0x2b);
      iVar6 = (int)cVar3 >> 0x1f;
      uVar7 = melee_rand('\0');
      if ((((((uint)((int)(((int)cVar3 + iVar6 * -4) - (uint)(iVar6 << 1 < 0)) >> 2) <
              (uint)(int)(short)uVar7 / 0x147) ||
            (uVar4 = *(ushort *)((int)param_2 + 5), uVar4 < 0x19)) || (0x10 < uVar4)) ||
          (0x80 < (byte)(((char)uVar8 - (*(char *)((int)param_1 + 0x1e) + -0x80)) + 0x40U))) ||
         ((0xb < uVar4 &&
          (0x50 < (byte)(((char)uVar8 - (*(char *)(*param_2 + 0x26) + -0x80)) + 0x28U)))))
      goto LAB_0004dfff;
    }
  }
  else if ((((bVar2 & 4) == 0) && (*(char *)(iVar5 + 0x23) != '\0')) &&
          ((byte)((*(char *)(param_2[4] + 0x26) + -0x60) - *(char *)((int)param_1 + 0x1e)) < 0x41))
  goto LAB_0004dfff;
  *(byte *)(iVar5 + 0x16) = *(byte *)(iVar5 + 0x16) | 0x10;
LAB_0004dfff:
  if ((((*(byte *)(iVar5 + 0x16) & 0x10) != 0) && (-1 < *(char *)(iVar5 + 0x2d))) &&
     ('\x01' < *(char *)(iVar5 + 0x2b))) {
    *(byte *)(iVar5 + 0x16) = *(byte *)(iVar5 + 0x16) & 0xfb;
  }
  return;
}

/* ---- FUN_0004e030 @ 0x0004e030  size=444 ---- */
void FUN_0004e030(int param_1)

{
  char cVar1;
  undefined4 uVar2;
  ushort uVar3;
  undefined4 *puVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  byte bVar9;
  
  if (*(char *)(param_1 + 0x23) == '\x01') {
    iVar7 = *(int *)(param_1 + 4);
    if (iVar7 != 0) {
      puVar4 = melee_object_new("Harika Tether");
      if (puVar4 != (undefined4 *)0x0) {
        *(undefined1 *)((int)puVar4 + 0x1f) = 1;
        *(undefined1 *)((int)puVar4 + 0x22) = 4;
        uVar3 = *(ushort *)(param_1 + 0x1c);
        *(undefined2 *)(puVar4 + 8) = 1;
        puVar4[5] = FUN_0004e610;
        *(ushort *)(puVar4 + 7) = uVar3 & 3 | 0x408;
        uVar2 = *(undefined4 *)(param_1 + 0x3f);
        *(undefined1 *)((int)puVar4 + 0x1e) = 0;
        *(undefined4 *)((int)puVar4 + 0x3f) = uVar2;
        uVar3 = (ushort)(byte)(*(char *)(param_1 + 0x1e) - 0x40);
        iVar5 = coord_wrap_x(((uint)((longlong)
                                     *(int *)(&DAT_000c2220 + ((ushort)(uVar3 + 0x40) & 0xff) * 4) *
                                    0x280000) >> 0x10 |
                             (int)((ulonglong)
                                   ((longlong)
                                    *(int *)(&DAT_000c2220 + ((ushort)(uVar3 + 0x40) & 0xff) * 4) *
                                   0x280000) >> 0x20) << 0x10) + *(int *)(param_1 + 0x37));
        *(int *)((int)puVar4 + 0x2f) = iVar5;
        iVar5 = coord_wrap_y(((uint)((longlong)*(int *)(&DAT_000c2220 + (uint)uVar3 * 4) * 0x280000)
                              >> 0x10 |
                             (int)((ulonglong)
                                   ((longlong)*(int *)(&DAT_000c2220 + (uint)uVar3 * 4) * 0x280000)
                                  >> 0x20) << 0x10) + *(int *)(param_1 + 0x3b));
        *(int *)((int)puVar4 + 0x33) = iVar5;
        entity_set_class((int)puVar4,2);
        entity_set_color((int)puVar4,*(char *)(param_1 + 0x25) + '\x14');
        if (*(char *)(iVar7 + 0x25) == '\0') {
          bVar9 = *(char *)(param_1 + 0x25) + 1;
          *(byte *)(param_1 + 0x25) = bVar9;
          if (9 < bVar9) {
            *(undefined1 *)(param_1 + 0x25) = 8;
            *(undefined1 *)(iVar7 + 0x25) = 1;
          }
        }
        else {
          cVar1 = *(char *)(param_1 + 0x25);
          *(char *)(param_1 + 0x25) = cVar1 + -1;
          if (cVar1 == '\0') {
            *(undefined1 *)(param_1 + 0x25) = 1;
            *(undefined1 *)(iVar7 + 0x25) = 0;
          }
        }
        bVar9 = *(char *)(iVar7 + 0x1e) + 0x40;
        iVar5 = coord_wrap_x(((uint)((longlong)
                                     *(int *)(&DAT_000c2220 + ((ushort)(bVar9 + 0x40) & 0xff) * 4) *
                                    0x280000) >> 0x10 |
                             (int)((ulonglong)
                                   ((longlong)
                                    *(int *)(&DAT_000c2220 + ((ushort)(bVar9 + 0x40) & 0xff) * 4) *
                                   0x280000) >> 0x20) << 0x10) + *(int *)(iVar7 + 0x2f));
        uVar6 = coord_delta_wrap_x(iVar5 - *(int *)((int)puVar4 + 0x2f));
        iVar7 = coord_wrap_y(((uint)((longlong)*(int *)(&DAT_000c2220 + (uint)bVar9 * 4) * 0x280000)
                              >> 0x10 |
                             (int)((ulonglong)
                                   ((longlong)*(int *)(&DAT_000c2220 + (uint)bVar9 * 4) * 0x280000)
                                  >> 0x20) << 0x10) + *(int *)(iVar7 + 0x33));
        uVar8 = coord_delta_wrap_y(iVar7 - *(int *)((int)puVar4 + 0x33));
        vec_set_xy((undefined1 *)((int)puVar4 + 0x26),uVar6,uVar8);
        melee_object_insert_before((int)puVar4,*(int *)(param_1 + 8));
      }
    }
  }
  return;
}

/* ---- FUN_0004e1f0 @ 0x0004e1f0  size=351 ---- */
void FUN_0004e1f0(int param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  ushort uVar4;
  undefined4 *puVar5;
  uint uVar6;
  
  iVar3 = *(int *)(param_1 + 0x3f);
  if (((*(ushort *)(iVar3 + 0x17) & 0x10) != 0) && (*(char *)(iVar3 + 0x1a) == '\0')) {
    if (*(char *)(iVar3 + 0x2d) < '\0') {
      ship_add_energy(iVar3,'\0');
    }
    else if ('\x01' < *(char *)(iVar3 + 0x2b)) {
      ship_add_energy(iVar3,'\0');
      ship_add_crew(iVar3,-1);
      *(byte *)(iVar3 + 0x17) = *(byte *)(iVar3 + 0x17) & 0x3f;
      if (*(char *)(param_1 + 0x25) == '\0') {
        *(undefined1 *)(param_1 + 0x25) = 1;
      }
      uVar1 = *(undefined1 *)(iVar3 + 0x1e);
      *(undefined1 *)(iVar3 + 0x1e) = 0xc;
      uVar2 = *(undefined1 *)(iVar3 + 0x1d);
      *(undefined1 *)(iVar3 + 0x1d) = 0x48;
      uVar4 = ship_apply_thrust(param_1);
      *(undefined1 *)(iVar3 + 0x1e) = uVar1;
      *(undefined1 *)(iVar3 + 0x1d) = uVar2;
      *(ushort *)(iVar3 + 0x17) = *(ushort *)(iVar3 + 0x17) & 0xfe3f | uVar4;
      puVar5 = (undefined4 *)melee_object_first();
      while ((puVar5 != (undefined4 *)0x0 &&
             ((uVar6 = entity_get_sprite_set_idx((uint)puVar5), (char)uVar6 != '(' ||
              ((*(ushort *)(puVar5 + 7) & 3) != (*(ushort *)(param_1 + 0x1c) & 3)))))) {
        if (puVar5 == (undefined4 *)0x0) {
          puVar5 = (undefined4 *)0x0;
        }
        else {
          puVar5 = (undefined4 *)puVar5[2];
        }
      }
      if (puVar5 == (undefined4 *)0x0) {
        puVar5 = melee_object_new("Harika Flame");
        *(ushort *)(puVar5 + 7) = *(ushort *)(param_1 + 0x1c) & 3 | 0x540;
        *(undefined4 *)((int)puVar5 + 0x37) = *(undefined4 *)(param_1 + 0x37);
        *(undefined4 *)((int)puVar5 + 0x3b) = *(undefined4 *)(param_1 + 0x3b);
        *(int *)((int)puVar5 + 0x3f) = iVar3;
        uVar1 = *(undefined1 *)(param_1 + 0x1e);
        puVar5[3] = FUN_0004e350;
        *(undefined1 *)((int)puVar5 + 0x1e) = uVar1;
        entity_set_class((int)puVar5,4);
        entity_set_sprite_set((int)puVar5,0x28);
        melee_object_append((int)puVar5);
      }
      *(undefined2 *)(puVar5 + 8) = 0x14;
      play_sfx(*(ushort *)(iVar3 + 0x54),1);
      *(undefined1 *)(iVar3 + 0x1a) = 7;
    }
  }
  return;
}

/* ---- FUN_0004e350 @ 0x0004e350  size=53 ---- */
void FUN_0004e350(int param_1)

{
  int iVar1;
  
  if ((*(int *)(param_1 + 0x3f) != 0) &&
     (iVar1 = *(int *)(*(int *)(param_1 + 0x3f) + 0x12), iVar1 != 0)) {
    if (*(char *)(param_1 + 0x1e) != *(char *)(iVar1 + 0x1e)) {
      *(char *)(param_1 + 0x1e) = *(char *)(iVar1 + 0x1e);
      *(byte *)(param_1 + 0x1c) = *(byte *)(param_1 + 0x1c) | 0x20;
    }
    *(undefined4 *)(param_1 + 0x37) = *(undefined4 *)(iVar1 + 0x37);
    *(undefined4 *)(param_1 + 0x3b) = *(undefined4 *)(iVar1 + 0x3b);
  }
  return;
}
