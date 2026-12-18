/* ==================================================================
 * src_reconstructed/game/misc/batch_015fd0_029980.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00015fd0@00015fd0, FUN_00016b10@00016b10, FUN_00016b90@00016b90, FUN_000192b0@000192b0, FUN_00019420@00019420, FUN_00019430@00019430, FUN_0001d8c0@0001d8c0, FUN_0001da50@0001da50, FUN_0001e660@0001e660, FUN_0001e670@0001e670, FUN_0001e680@0001e680, FUN_00024900@00024900, FUN_00028040@00028040, FUN_00028f10@00028f10, FUN_00028fa0@00028fa0, FUN_00028fc0@00028fc0, FUN_00029060@00029060, FUN_000290a0@000290a0, FUN_000293b0@000293b0, FUN_000294f0@000294f0, FUN_000295d0@000295d0, FUN_000296b0@000296b0, FUN_000297d0@000297d0, FUN_00029950@00029950, FUN_00029980@00029980
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00015fd0 @ 0x00015fd0  size=97 ---- */
undefined4 FUN_00015fd0(int param_1)

{
  int iVar1;
  int iVar2;
  int local_20;
  undefined4 local_1c;
  
  iVar1 = get_ticks();
  if (param_1 == 0) {
    set_cursor_shape4();
  }
  else {
    set_cursor_shape3();
  }
  local_20 = 0;
  do {
    if ((param_1 != 0) && (iVar2 = get_ticks(), iVar1 + param_1 <= iVar2)) break;
    iVar2 = ui_get_event(5,&local_20);
  } while (iVar2 == 0);
  ui_wait_event();
  set_cursor_arrow();
  if (local_20 != 1) {
    local_1c = 0;
  }
  return local_1c;
}

/* ---- FUN_00016b10 @ 0x00016b10  size=119 ---- */
void FUN_00016b10(void)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  byte local_54 [80];
  
  voice_volume();
  sound_volume();
  bVar1 = music_volume();
  uVar2 = (uint)bVar1;
  bVar1 = dialog_text_mode_get();
  uVar3 = (uint)bVar1;
  bVar1 = voice_enabled();
  uVar4 = (uint)bVar1;
  bVar1 = sound_enabled();
  uVar5 = (uint)bVar1;
  bVar1 = music_enabled();
  sprintf((char *)local_54,"CONFIG=%d %d %d %d %d %d %d\r\n",(uint)bVar1,uVar5,uVar4,uVar3,uVar2);
  FUN_000628a0((byte *)0xa1134);
  FUN_00062960(1,local_54);
  return;
}

/* ---- FUN_00016b90 @ 0x00016b90  size=68 ---- */
void FUN_00016b90(uint param_1)

{
  undefined1 uVar1;
  undefined3 extraout_var;
  ushort *puVar2;
  undefined4 uVar3;
  
  draw_begin();
  if (param_1 == 0xffffffff) {
    clear_screen(0);
    read_picture_header(0xd20000);
    uVar1 = clear_palette();
    uVar3 = CONCAT31(extraout_var,uVar1);
  }
  else {
    puVar2 = get_cached_picture(param_1,1);
    uVar3 = draw_sprite((short *)puVar2);
  }
  draw_end(uVar3);
  commit_palette();
  return;
}

/* ---- FUN_000192b0 @ 0x000192b0  size=35 ---- */
void FUN_000192b0(void)

{
  DAT_000b0da0 = 0;
  clock_pause();
  play_sfx(0xf18,1);
  return;
}

/* ---- FUN_00019420 @ 0x00019420  size=12 ---- */
void FUN_00019420(undefined4 param_1,undefined4 param_2)

{
  DAT_000b0dac = param_1;
  DAT_000b0db0 = param_2;
  return;
}

/* ---- FUN_00019430 @ 0x00019430  size=24 ---- */
void FUN_00019430(void)

{
  DAT_000b0dac = 0;
  DAT_000b0db0 = 0xffffffff;
  return;
}

/* ---- FUN_0001d8c0 @ 0x0001d8c0  size=391 ---- */
void FUN_0001d8c0(int param_1)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  undefined4 uVar6;
  undefined2 *puVar7;
  uint uVar8;
  int iVar9;
  
  iVar9 = *(int *)(param_1 + 8) + -0x22;
  iVar5 = iVar9 / 0x11;
  iVar9 = iVar9 % 0x11;
  cVar1 = (&DAT_000e14c0)[iVar5 * 0x22 + iVar9 * 2];
  iVar3 = (&DAT_000e1380)[iVar9 + iVar5 * 0x11];
  if (cVar1 == 'J') {
    orbit_open_starbase_upgrades(param_1);
  }
  else if (cVar1 != -1) {
    pbVar4 = (byte *)(&DAT_000e1408)[iVar9 + iVar5 * 0x11];
    uVar6 = FUN_000295d0(*pbVar4);
    puVar7 = object_get((char)uVar6);
    iVar5 = *(int *)(puVar7 + 5);
    PTR_DAT_000b2ae6 = *(undefined **)(puVar7 + 7);
    _DAT_000b2b48 = puVar7 + 5;
    _DAT_000b2aea = *(undefined4 *)(puVar7 + 1);
    puVar7 = object_get(cVar1);
    bVar2 = pbVar4[1];
    uVar8 = FUN_000297d0(*pbVar4,pbVar4[3]);
    PTR_DAT_000b2b04 = *(undefined **)(puVar7 + 7);
    _DAT_000b2b08 = orbit_object_count(iVar3,cVar1);
    _DAT_000b2b2c = iVar5 + (char)bVar2;
    _DAT_000b2b24 = 1;
    if ((char)uVar8 < _DAT_000b2b2c) {
      _DAT_000b2b2c = (int)(char)uVar8;
    }
    _DAT_000b2b28 = (int)(char)bVar2;
    _DAT_000b2b6a = pbVar4 + 1;
    gui_group_push((undefined4 *)&DAT_000b2a88,*(undefined4 *)(param_1 + 0xc));
    widget2_add_n((undefined4 *)&DAT_000b2ad4,2);
    widget3_add_n((undefined4 *)&DAT_000b2b10,1);
    widget5_add_n((undefined4 *)&DAT_000b2b38,2);
    gui_draw_all();
    DAT_000b0d9c = 6;
    DAT_000b0d94 = *(undefined2 *)(param_1 + 8);
  }
  return;
}

/* ---- FUN_0001da50 @ 0x0001da50  size=719 ---- */
void FUN_0001da50(int param_1)

{
  int iVar1;
  short *psVar2;
  undefined2 *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined2 *puVar8;
  
  if (*(int *)(param_1 + 8) == 0x44) {
    psVar2 = colony_find(DAT_000b4852);
    if ((char)psVar2[0x1c] == '\0') {
      return;
    }
    puVar3 = object_get('\x1e');
    PTR_DAT_000b2bda = *(undefined **)(puVar3 + 7);
    _DAT_000b2bde = *(undefined4 *)(puVar3 + 1);
    uVar4 = FUN_000295d0(*(byte *)((int)psVar2 + 9));
    puVar3 = object_get((char)uVar4);
    PTR_DAT_000b2bf8 = *(undefined **)(puVar3 + 7);
    iVar6 = *(int *)(puVar3 + 5);
    _DAT_000b2bfc = *(undefined4 *)(puVar3 + 1);
    _DAT_000b2cfa = puVar3 + 5;
    PTR_DAT_000b2c52 = *(undefined **)(puVar3 + 7);
    _DAT_000b2c56 = *(undefined4 *)(puVar3 + 1);
    puVar3 = object_get('G');
    PTR_DAT_000b2c16 = *(undefined **)(puVar3 + 7);
    iVar7 = *(int *)(puVar3 + 5);
    _DAT_000b2c1a = *(undefined4 *)(puVar3 + 1);
    _DAT_000b2d1c = puVar3 + 5;
    PTR_DAT_000b2c70 = *(undefined **)(puVar3 + 7);
    _DAT_000b2c74 = *(undefined4 *)(puVar3 + 1);
    PTR_DAT_000b2c34 = PTR_s_Colony_000b0d8c;
    _DAT_000b2c38 = race_colony_icon(*(char *)((int)psVar2 + 9));
    _DAT_000b2d60 = psVar2 + 8;
    _DAT_000b2d82 = psVar2 + 0xb;
    _DAT_000b2c94 = (int)psVar2[8];
    iVar1 = *(int *)(psVar2 + 0xb);
    iVar6 = _DAT_000b2c94 + iVar6;
    _DAT_000b2c90 = 1;
    iVar5 = colony_apply_rate0(DAT_000b4852);
    if (iVar5 < iVar6) {
      iVar6 = colony_apply_rate0(DAT_000b4852);
    }
    _DAT_000b2cb6 = 0;
    iVar7 = iVar1 + iVar7;
    _DAT_000b2c98 = iVar6;
    _DAT_000b2cba = iVar1;
    iVar6 = colony_apply_rate7(DAT_000b4852);
    if (iVar6 < iVar7) {
      iVar7 = colony_apply_rate7(DAT_000b4852);
    }
    _DAT_000b2cbe = iVar7;
    gui_group_push((undefined4 *)&DAT_000b2b7c,*(undefined4 *)(param_1 + 0xc));
    widget2_add_n((undefined4 *)&DAT_000b2bc8,6);
    widget3_add_n((undefined4 *)&DAT_000b2c7c,2);
    widget5_add_n((undefined4 *)&DAT_000b2cc8,6);
    DAT_000b0d9c = 10;
  }
  else {
    iVar6 = digsite_find_by_planet(DAT_000b4852);
    puVar3 = digsite_get((ushort)iVar6);
    puVar8 = object_get('\x1e');
    PTR_DAT_000b2df2 = *(undefined **)(puVar8 + 7);
    _DAT_000b2df6 = *(undefined4 *)(puVar8 + 1);
    uVar4 = FUN_000295d0(*(byte *)(puVar3 + 9));
    puVar8 = object_get((char)uVar4);
    PTR_DAT_000b2e10 = *(undefined **)(puVar8 + 7);
    iVar6 = *(int *)(puVar8 + 5);
    _DAT_000b2e14 = *(undefined4 *)(puVar8 + 1);
    _DAT_000b2eb2 = puVar8 + 5;
    PTR_DAT_000b2e4c = *(undefined **)(puVar8 + 7);
    _DAT_000b2e50 = *(undefined4 *)(puVar8 + 1);
    PTR_DAT_000b2e2e = PTR_s_Dig_000b0d88;
    _DAT_000b2e32 = race_digsite_icon(*(char *)(puVar3 + 9));
    _DAT_000b2ef6 = puVar3 + 10;
    _DAT_000b2e70 = (int)(short)puVar3[10];
    _DAT_000b2e6c = 1;
    iVar6 = iVar6 + _DAT_000b2e70;
    iVar7 = FUN_00028040();
    if (iVar7 < iVar6) {
      iVar6 = FUN_00028040();
    }
    _DAT_000b2e74 = iVar6;
    gui_group_push((undefined4 *)&DAT_000b2d94,*(undefined4 *)(param_1 + 0xc));
    widget2_add_n((undefined4 *)&DAT_000b2de0,4);
    widget3_add_n((undefined4 *)&DAT_000b2e58,1);
    widget5_add_n((undefined4 *)&DAT_000b2e80,4);
    DAT_000b0d9c = 0xb;
  }
  gui_draw_all();
  DAT_000b0d94 = *(undefined2 *)(param_1 + 8);
  return;
}

/* ---- FUN_0001e660 @ 0x0001e660  size=6 ---- */
void FUN_0001e660(undefined4 param_1)

{
  DAT_000b0d80 = param_1;
  return;
}

/* ---- FUN_0001e670 @ 0x0001e670  size=16 ---- */
undefined4 FUN_0001e670(undefined4 param_1)

{
  DAT_000b0d84 = param_1;
  return param_1;
}

/* ---- FUN_0001e680 @ 0x0001e680  size=1 ---- */
void FUN_0001e680(void)

{
  return;
}

/* ---- FUN_00024900 @ 0x00024900  size=39 ---- */
void FUN_00024900(int param_1,int param_2,ushort param_3)

{
  int iVar1;
  
  if (DAT_000b3340 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(&DAT_000e5380 + param_1 * 0x4c);
  }
  widget3_test_flags(iVar1 + param_2,param_3);
  return;
}

/* ---- FUN_00028040 @ 0x00028040  size=6 ---- */
undefined4 FUN_00028040(void)

{
  return 0x14;
}

/* ---- FUN_00028f10 @ 0x00028f10  size=30 ---- */
uint FUN_00028f10(void)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if ((&DAT_000b4952)[uVar1] != '\x01') {
      return uVar1 & 0xffffff00;
    }
    uVar1 = uVar1 + 3;
  } while ((int)uVar1 < 0x1b);
  return CONCAT31((int3)(uVar1 >> 8),1);
}

/* ---- FUN_00028fa0 @ 0x00028fa0  size=27 ---- */
void FUN_00028fa0(void)

{
  planet_set_flag(DAT_000b4852,0x4000,'\x01');
  return;
}

/* ---- FUN_00028fc0 @ 0x00028fc0  size=41 ---- */
uint FUN_00028fc0(void)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    uVar1 = planet_test_flag(*(ushort *)((int)&DAT_000b4950 + iVar2),0x4000);
    if ((char)uVar1 != '\0') {
      return CONCAT31((int3)(uVar1 >> 8),1);
    }
    iVar2 = iVar2 + 3;
  } while (iVar2 < 0x1b);
  return uVar1;
}

/* ---- FUN_00029060 @ 0x00029060  size=49 ---- */
uint FUN_00029060(void)

{
  char cVar1;
  undefined3 extraout_var;
  uint uVar2;
  short sVar3;
  
  sVar3 = 0;
  while( true ) {
    cVar1 = colony_get_race(sVar3);
    uVar2 = CONCAT31(extraout_var,cVar1);
    if ((cVar1 == '\x05') && (uVar2 = colony_test_flag(sVar3,1), (char)uVar2 == '\0')) break;
    sVar3 = sVar3 + 1;
    if (0x403 < sVar3) {
      return CONCAT31((int3)(uVar2 >> 8),1);
    }
  }
  return uVar2;
}

/* ---- FUN_000290a0 @ 0x000290a0  size=147 ---- */
void FUN_000290a0(short param_1)

{
  char cVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  
  cVar1 = colony_get_race(param_1);
  if (cVar1 == '\x05') {
    iVar2 = cost_get();
    ru_spend(iVar2);
    colony_reset_priority(param_1,0);
    colony_set_flag(param_1,1,'\x01');
    iVar2 = 1;
    while( true ) {
      iVar4 = fleet_count();
      if (iVar4 <= iVar2) break;
      iVar4 = fleet_get_ship_race(iVar2);
      if ((char)iVar4 == '\x05') {
        psVar3 = (short *)fleet_get(iVar2);
        if ((((psVar3 != (short *)0x0) && (*(char **)(psVar3 + 0x16) != (char *)0x0)) &&
            (**(char **)(psVar3 + 0x16) == '\x05')) && (DAT_000b4850 == *psVar3)) {
          fleet_set_side(iVar2,0);
        }
      }
      iVar2 = iVar2 + 1;
    }
  }
  cost_add(5000);
  return;
}

/* ---- FUN_000293b0 @ 0x000293b0  size=98 ---- */
undefined4 FUN_000293b0(byte param_1)

{
  undefined3 in_register_00000001;
  uint uVar1;
  
  uVar1 = CONCAT31(in_register_00000001,param_1);
  if (param_1 < 0x1d) {
    uVar1 = (uint)param_1;
    switch(uVar1) {
    case 0:
      return 0x1b;
    case 1:
      return 0x1c;
    case 2:
      return 0x1d;
    case 3:
      return 0x1e;
    case 4:
      return 0x1f;
    case 5:
      return 0x20;
    case 6:
      return 0x21;
    case 7:
      return 0x22;
    case 8:
      return 0x23;
    case 9:
      return 0x24;
    case 10:
      return 0x25;
    case 0xc:
      return 0x26;
    case 0xd:
      return 0x27;
    case 0xe:
      return 0x28;
    case 0xf:
      return 0x29;
    case 0x11:
      return 0x2a;
    case 0x12:
      return 0x2b;
    case 0x13:
      return 0x2c;
    case 0x14:
    case 0x15:
      return 0x2d;
    case 0x16:
      return 0x2f;
    case 0x17:
      return 0x30;
    case 0x18:
      return 0x31;
    case 0x19:
      return 0x32;
    case 0x1a:
      return 0x33;
    case 0x1b:
      return 0x34;
    case 0x1c:
      return 0x35;
    }
  }
  return CONCAT31((int3)(uVar1 >> 8),0xff);
}

/* ---- FUN_000294f0 @ 0x000294f0  size=101 ---- */
undefined4 FUN_000294f0(byte param_1)

{
  undefined3 in_register_00000001;
  uint uVar1;
  
  uVar1 = CONCAT31(in_register_00000001,param_1);
  if (param_1 < 0x36) {
    uVar1 = (uint)param_1;
    switch(uVar1) {
    case 0:
    case 0x1b:
      return 0;
    case 1:
    case 0x1c:
      return 1;
    case 2:
    case 0x1d:
      return 2;
    case 3:
    case 0x1f:
      return 4;
    case 4:
    case 0x20:
      return 5;
    case 5:
    case 0x21:
      return 6;
    case 6:
    case 0x22:
      return 7;
    case 7:
    case 0x23:
      return 8;
    case 8:
    case 0x24:
      return 9;
    default:
      return 10;
    case 10:
    case 0x26:
      return 0xc;
    case 0xb:
    case 0x27:
      return 0xd;
    case 0xc:
    case 0x28:
      return 0xe;
    case 0xd:
    case 0x29:
      return 0xf;
    case 0xe:
      return 0x10;
    case 0xf:
    case 0x2a:
      return 0x11;
    case 0x10:
    case 0x2b:
      return 0x12;
    case 0x11:
    case 0x2c:
      return 0x13;
    case 0x12:
    case 0x2d:
      return 0x14;
    case 0x13:
      break;
    case 0x14:
    case 0x2f:
      return 0x16;
    case 0x15:
    case 0x30:
      return 0x17;
    case 0x16:
    case 0x31:
      return 0x18;
    case 0x17:
    case 0x32:
      return 0x19;
    case 0x18:
    case 0x33:
      return 0x1a;
    case 0x19:
    case 0x34:
      return 0x1b;
    case 0x1a:
    case 0x35:
      return 0x1c;
    case 0x2e:
      return 0x15;
    }
  }
  return CONCAT31((int3)(uVar1 >> 8),0xff);
}

/* ---- FUN_000295d0 @ 0x000295d0  size=95 ---- */
undefined4 FUN_000295d0(byte param_1)

{
  undefined3 in_register_00000001;
  uint uVar1;
  
  uVar1 = CONCAT31(in_register_00000001,param_1);
  if (param_1 < 0x1d) {
    uVar1 = (uint)param_1;
    switch(uVar1) {
    case 0:
      return 0;
    case 1:
      return 1;
    case 2:
      return 2;
    case 3:
    case 10:
      return 9;
    case 4:
      return 3;
    case 5:
      return 4;
    case 6:
      return 5;
    case 7:
      return 6;
    case 8:
      return 7;
    case 9:
      return 8;
    case 0xc:
      return 10;
    case 0xd:
      return 0xb;
    case 0xe:
      return 0xc;
    case 0xf:
      return 0xd;
    case 0x11:
      return 0xf;
    case 0x12:
      return 0x10;
    case 0x13:
      return 0x11;
    case 0x14:
      return 0x12;
    case 0x16:
      return 0x14;
    case 0x17:
      return 0x15;
    case 0x18:
      return 0x16;
    case 0x19:
      return 0x17;
    case 0x1a:
      return 0x18;
    case 0x1b:
      return 0x19;
    case 0x1c:
      return 0x1a;
    }
  }
  return CONCAT31((int3)(uVar1 >> 8),0xff);
}

/* ---- FUN_000296b0 @ 0x000296b0  size=166 ---- */
undefined4 FUN_000296b0(undefined1 param_1)

{
  char cVar1;
  bool bVar2;
  uint3 in_register_00000001;
  uint uVar3;
  undefined3 extraout_var;
  
  cVar1 = -1;
  switch(param_1) {
  case 1:
    cVar1 = 'f';
    break;
  case 2:
    cVar1 = 'g';
    break;
  case 5:
    cVar1 = 'h';
    break;
  case 6:
    cVar1 = 'i';
    break;
  case 7:
    cVar1 = 'j';
    break;
  case 8:
    cVar1 = 'k';
    break;
  case 9:
    cVar1 = 'l';
    break;
  case 10:
    cVar1 = 'm';
    break;
  case 0xc:
    cVar1 = 'n';
    break;
  case 0xe:
    cVar1 = 'o';
    break;
  case 0xf:
    cVar1 = 'p';
    break;
  case 0x11:
    cVar1 = 'q';
    break;
  case 0x12:
    cVar1 = 'r';
    break;
  case 0x13:
    cVar1 = 's';
    break;
  case 0x16:
    cVar1 = 't';
    break;
  case 0x17:
    cVar1 = 'u';
    break;
  case 0x18:
    cVar1 = 'v';
    break;
  case 0x19:
    cVar1 = 'w';
    break;
  case 0x1a:
    cVar1 = 'x';
    break;
  case 0x1b:
    cVar1 = 'y';
    break;
  case 0x1c:
    cVar1 = 'z';
  }
  if (cVar1 != -1) {
    uVar3 = object_is_absent(cVar1);
    if ((char)uVar3 != '\0') {
      bVar2 = object_test_flag(cVar1,0x20);
      uVar3 = CONCAT31(extraout_var,bVar2);
      if (bVar2) {
        return CONCAT31(extraout_var,1);
      }
    }
    return uVar3 & 0xffffff00;
  }
  return (uint)in_register_00000001 << 8;
}

/* ---- FUN_000297d0 @ 0x000297d0  size=267 ---- */
uint FUN_000297d0(byte param_1,char param_2)

{
  undefined1 uVar1;
  undefined3 in_register_00000001;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  undefined3 extraout_var_11;
  uint uVar2;
  undefined3 extraout_var_12;
  undefined3 extraout_var_13;
  undefined3 extraout_var_14;
  undefined3 extraout_var_15;
  undefined3 extraout_var_16;
  undefined3 extraout_var_17;
  undefined3 extraout_var_18;
  undefined3 extraout_var_19;
  
  uVar2 = CONCAT31(in_register_00000001,param_1);
  if (param_1 < 0x1d) {
    uVar2 = (uint)param_1;
    switch(uVar2) {
    case 0:
      uVar2 = FUN_0004a3d0(param_2);
      return uVar2;
    case 1:
      uVar1 = FUN_0004afe0();
      return CONCAT31(extraout_var,uVar1);
    case 2:
      uVar1 = FUN_0004b8e0();
      return CONCAT31(extraout_var_00,uVar1);
    case 3:
      uVar1 = FUN_0004bd00();
      return CONCAT31(extraout_var_01,uVar1);
    case 4:
      uVar1 = FUN_0004c790();
      return CONCAT31(extraout_var_02,uVar1);
    case 5:
      uVar1 = FUN_0004cab0();
      return CONCAT31(extraout_var_03,uVar1);
    case 6:
      uVar2 = FUN_0004d750(param_2);
      return uVar2;
    case 7:
      uVar1 = FUN_0004dbb0();
      return CONCAT31(extraout_var_04,uVar1);
    case 8:
      uVar1 = FUN_0004e740();
      return CONCAT31(extraout_var_05,uVar1);
    case 9:
      uVar1 = FUN_0004ea50();
      return CONCAT31(extraout_var_06,uVar1);
    case 10:
      uVar1 = FUN_0004ee70();
      return CONCAT31(extraout_var_07,uVar1);
    case 0xc:
      uVar1 = FUN_0004f5c0();
      return CONCAT31(extraout_var_08,uVar1);
    case 0xd:
      uVar1 = FUN_0004fd40();
      return CONCAT31(extraout_var_09,uVar1);
    case 0xe:
      uVar1 = FUN_00050100();
      return CONCAT31(extraout_var_10,uVar1);
    case 0xf:
      uVar1 = FUN_00050530();
      return CONCAT31(extraout_var_11,uVar1);
    case 0x11:
      uVar2 = FUN_00051be0(param_2);
      return uVar2;
    case 0x12:
      uVar2 = FUN_00052510(param_2);
      return uVar2;
    case 0x13:
      uVar2 = FUN_00052c60(param_2);
      return uVar2;
    case 0x14:
      uVar2 = FUN_000531f0(param_2);
      return uVar2;
    case 0x15:
      uVar1 = FUN_00053630();
      return CONCAT31(extraout_var_12,uVar1);
    case 0x16:
      uVar1 = FUN_00053970();
      return CONCAT31(extraout_var_13,uVar1);
    case 0x17:
      uVar1 = FUN_00053de0();
      return CONCAT31(extraout_var_14,uVar1);
    case 0x18:
      uVar1 = FUN_00054770();
      return CONCAT31(extraout_var_15,uVar1);
    case 0x19:
      uVar1 = FUN_00054c60();
      return CONCAT31(extraout_var_16,uVar1);
    case 0x1a:
      uVar1 = FUN_00055110();
      return CONCAT31(extraout_var_17,uVar1);
    case 0x1b:
      uVar1 = FUN_00055760();
      return CONCAT31(extraout_var_18,uVar1);
    case 0x1c:
      uVar1 = FUN_00055d60();
      return CONCAT31(extraout_var_19,uVar1);
    }
  }
  return uVar2 & 0xffffff00;
}

/* ---- FUN_00029950 @ 0x00029950  size=170 ---- */
undefined4 FUN_00029950(undefined1 param_1)

{
  switch(param_1) {
  case 0:
    return 1000;
  case 1:
    return 1000;
  case 2:
    return 1000;
  default:
    return 0;
  case 4:
    return 1000;
  case 5:
    return 1000;
  case 6:
    return 1000;
  case 7:
    return 1000;
  case 8:
    return 1000;
  case 9:
    return 1000;
  case 10:
    return 1000;
  case 0xc:
    return 1000;
  case 0xd:
    return 1000;
  case 0xe:
    return 1000;
  case 0xf:
    return 1000;
  case 0x11:
    return 1000;
  case 0x12:
    return 1000;
  case 0x13:
    return 1000;
  case 0x14:
    return 1000;
  case 0x15:
    return 1000;
  case 0x16:
    return 1000;
  case 0x17:
    return 1000;
  case 0x18:
    return 1000;
  case 0x19:
    return 1000;
  case 0x1a:
    return 1000;
  case 0x1b:
    return 1000;
  case 0x1c:
    return 1000;
  }
}

/* ---- FUN_00029980 @ 0x00029980  size=32 ---- */
undefined4 FUN_00029980(byte param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_000293b0(param_1);
  if ((char)uVar1 != -1) {
    return *(undefined4 *)(&DAT_000b49c2 + (char)uVar1 * 0x22);
  }
  return 0;
}
