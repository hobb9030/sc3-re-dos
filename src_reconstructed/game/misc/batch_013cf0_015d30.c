/* ==================================================================
 * src_reconstructed/game/misc/batch_013cf0_015d30.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00013cf0@00013cf0, FUN_00013df0@00013df0, FUN_00013f60@00013f60, FUN_00013fb0@00013fb0, FUN_00013ff0@00013ff0, FUN_00014b00@00014b00, FUN_00014d80@00014d80, FUN_00014ee0@00014ee0, FUN_00014fb0@00014fb0, FUN_00015040@00015040, FUN_00015170@00015170, FUN_00015210@00015210, FUN_00015360@00015360, FUN_00015450@00015450, FUN_000154e0@000154e0, FUN_00015a50@00015a50, FUN_00015ae0@00015ae0, FUN_00015b10@00015b10, FUN_00015b40@00015b40, FUN_00015b60@00015b60, FUN_00015bc0@00015bc0, FUN_00015c10@00015c10, FUN_00015ca0@00015ca0, FUN_00015d20@00015d20, FUN_00015d30@00015d30
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00013cf0 @ 0x00013cf0  size=45 ---- */
void FUN_00013cf0(void)

{
  music_set_sequence_volume(-2,0x7f,1000);
  FUN_000619b0(1000);
  set_cursor_arrow();
  poll_input_event();
  return;
}

/* ---- FUN_00013df0 @ 0x00013df0  size=354 ---- */
undefined4 FUN_00013df0(short *param_1,short param_2,short param_3)

{
  undefined1 uVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  undefined4 uVar5;
  short *psVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  short sVar10;
  int iVar11;
  short local_20;
  short local_14;
  
  if ((param_1 == (short *)0x0) || (*param_1 != -0x58ee)) {
    uVar5 = 0xfffffc19;
  }
  else {
    if ((char)param_1[3] == '\0') {
      return 0xfffffc19;
    }
    psVar6 = (short *)next_sprite_frame((int)param_1);
    if ((psVar6[2] == 0) || (psVar6[3] == 0)) {
      return 0xfffffc19;
    }
    if ((char)psVar6[8] != '\0') {
      psVar6 = decompress_surface(psVar6,0);
      if (psVar6 == (short *)0x0) {
        return 0xfffffc19;
      }
    }
    puVar8 = (undefined1 *)**(undefined4 **)(psVar6 + 4);
    puVar7 = (undefined1 *)get_pixel_addr(param_2,param_3);
    sVar2 = *psVar6 + DAT_000dc0e4;
    sVar3 = psVar6[1] + DAT_000dc0e6;
    local_14 = sVar2 + psVar6[2] + -1;
    local_20 = sVar3 + psVar6[3] + -1;
    iVar11 = (((int)local_20 - (int)sVar3) + 1) / 2;
    while (0 < (short)iVar11) {
      sVar4 = 0;
      sVar10 = (short)((((int)local_14 - (int)sVar2) + 1) / 2);
      puVar9 = puVar7;
      if (0 < sVar10) {
        do {
          puVar7 = puVar9 + 1;
          uVar1 = *puVar8;
          puVar8 = puVar8 + 2;
          sVar4 = sVar4 + 1;
          *puVar9 = uVar1;
          puVar9 = puVar7;
        } while (sVar4 < sVar10);
      }
      puVar7 = puVar7 + ((int)screen_pitch - (int)sVar10);
      puVar8 = puVar8 + (((int)local_14 - (int)sVar2) + 2U & 0xfffffffe);
      iVar11 = iVar11 + -1;
    }
    mark_dirty_rows(param_3 + sVar3,param_3 + local_20);
    uVar5 = 0;
  }
  return uVar5;
}

/* ---- FUN_00013f60 @ 0x00013f60  size=78 ---- */
void FUN_00013f60(char param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined1 local_14;
  undefined1 local_13;
  undefined1 local_12;
  char local_10;
  
  iVar2 = 0;
  local_10 = param_1;
  do {
    local_14 = (undefined1)iVar2;
    if (local_10 == '\0') {
      iVar1 = 0x14;
    }
    else {
      iVar1 = 0x1e;
    }
    local_13 = local_14;
    local_12 = local_14;
    FUN_000619b0(iVar1);
    iVar2 = iVar2 + 2;
    set_palette_range(&local_14,param_2,param_2);
  } while (iVar2 < 0x40);
  return;
}

/* ---- FUN_00013fb0 @ 0x00013fb0  size=35 ---- */
void FUN_00013fb0(int param_1)

{
  undefined1 local_c;
  undefined1 local_b;
  undefined1 local_a;
  
  local_c = 0;
  local_b = 0;
  local_a = 0;
  set_palette_range(&local_c,param_1,param_1);
  return;
}

/* ---- FUN_00013ff0 @ 0x00013ff0  size=1336 ---- */
void FUN_00013ff0(char param_1,undefined4 param_2,undefined4 param_3)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int unaff_ECX;
  uint uVar6;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  short asStack_50 [16];
  int local_30;
  int local_2c;
  uint local_28;
  int local_24;
  undefined4 local_20;
  char local_1c;
  
  local_1c = param_1;
  poll_input_event();
  mouse_wait_release();
  hide_mouse_cursor();
  set_palette_filter_hook(0);
  reset_palette_lut();
  clear_screen(0);
  present_screen_cursor();
  sfx_stop(0xffffffff);
  music_set_sequence_volume(-2,0,2000);
  FUN_000619b0(2000);
  music_play_with_trigger(6,0);
  sprite_init();
  local_20 = 0;
  load_font(1);
  local_30 = 0;
  local_28 = 0;
  local_24 = 0;
  do {
    iVar3 = poll_event();
    iVar9 = local_24;
    if (iVar3 != 0) break;
    switch(*(undefined2 *)(&DAT_000ae82c + local_24)) {
    case 0:
    case 1:
    case 2:
    case 3:
      if ((short)local_20 != 0) {
        do {
          iVar9 = sfx_is_playing((short)local_20);
          if (iVar9 == 0) break;
          iVar9 = poll_event();
        } while (iVar9 == 0);
      }
      local_20 = 0;
      if (local_1c != '\0') {
        uVar6 = *(uint *)(&DAT_000ae82e + local_24);
        if (uVar6 < 0x320000c) {
          if (uVar6 == 0x3200002) {
            local_20 = 0xf0f;
          }
        }
        else if (uVar6 < 0x320000d) {
          local_20 = 0xf0e;
        }
        else if (0x3200010 < uVar6) {
          if (uVar6 < 0x3200012) {
            local_20 = 0xf0c;
          }
          else if (uVar6 == 0x3200029) {
            local_20 = 0xf0d;
          }
        }
      }
      iVar9 = 0;
      iVar3 = 0;
      uVar6 = local_28;
      while (uVar6 = uVar6 + 1, uVar6 < 0x110) {
        iVar5 = uVar6 * 6;
        uVar1 = *(ushort *)(&DAT_000ae82c + iVar5);
        if (uVar1 < 4) {
LAB_00014211:
          uVar6 = 0x110;
        }
        else if (uVar1 < 5) {
          iVar9 = iVar9 + 2;
          unaff_ECX = text_width(*(char **)(&DAT_000ae82e + iVar5));
        }
        else {
          if (uVar1 != 5) goto LAB_00014211;
          iVar9 = iVar9 + 1;
          iVar4 = text_width(*(char **)(&DAT_000ae82e + iVar5));
          pcVar8 = *(char **)(&DAT_000ae82e + iVar5);
          unaff_ECX = iVar4 + 0x10;
          do {
            pcVar7 = pcVar8;
            if (*pcVar8 == ':') goto LAB_000141fb;
            if (*pcVar8 == '\0') break;
            pcVar7 = pcVar8 + 1;
            if (*pcVar7 == ':') goto LAB_000141fb;
            pcVar8 = pcVar8 + 2;
          } while (*pcVar7 != '\0');
          pcVar7 = (char *)0x0;
LAB_000141fb:
          if ((pcVar7 != (char *)0x0) && (unaff_ECX = iVar4 + 0x24, 0x13f < unaff_ECX)) {
            unaff_ECX = 0x13f;
          }
        }
        if (iVar3 < unaff_ECX) {
          iVar3 = unaff_ECX;
        }
      }
      if (0 < local_30) {
        present_screen_cursor();
        FUN_000619b0(2000);
        fade_out_palette((char *)&palette_lut,1);
        clear_screen(0);
        present_screen_cursor();
      }
      iVar4 = poll_event();
      iVar5 = local_24;
      if (iVar4 == 0) {
        local_2c = (0x27f - iVar3) / 2;
        local_30 = (0x1df - DAT_00115430 * iVar9) / 2;
        read_picture_header(0x3200000);
        load_sprite(asStack_50,*(uint *)(&DAT_000ae82e + iVar5));
        FUN_00013df0(asStack_50,*(short *)(&DAT_000ae80c + *(short *)(&DAT_000ae82c + local_24) * 8)
                     ,*(short *)(&DAT_000ae810 + *(short *)(&DAT_000ae82c + local_24) * 8));
        uVar2 = local_20;
        sprite_free(asStack_50);
        commit_palette();
        present_screen_cursor();
        if ((ushort)uVar2 != 0) {
          play_sfx((ushort)uVar2,1);
        }
      }
      break;
    case 4:
      iVar3 = local_30 + DAT_00115430;
      FUN_00013fb0(0xff);
      set_text_colors(0xff,0xffffffff);
      set_text_pos(local_2c,iVar3);
      draw_text(*(char **)(&DAT_000ae82e + local_24));
      present_screen_cursor();
      FUN_00013f60(local_1c,0xff);
      set_text_colors(0xf,0xffffffff);
      set_text_pos(local_2c,iVar3);
      draw_text(*(char **)(&DAT_000ae82e + local_24));
      iVar9 = DAT_00115430 + iVar3;
      local_30 = iVar3;
      present_screen_cursor();
      local_30 = iVar9;
      break;
    case 5:
      FUN_00013fb0(0xff);
      pcVar8 = *(char **)(&DAT_000ae82e + iVar9);
      do {
        pcVar7 = pcVar8;
        if (*pcVar8 == ':') goto LAB_000143ca;
        if (*pcVar8 == '\0') break;
        pcVar7 = pcVar8 + 1;
        if (*pcVar7 == ':') goto LAB_000143ca;
        pcVar8 = pcVar8 + 2;
      } while (*pcVar7 != '\0');
      pcVar7 = (char *)0x0;
LAB_000143ca:
      iVar9 = local_2c + 0x10;
      if (pcVar7 == (char *)0x0) {
        set_text_colors(0xff,0xffffffff);
        set_text_pos(iVar9,local_30);
        draw_text(*(char **)(&DAT_000ae82e + local_24));
        present_screen_cursor();
        FUN_00013f60(local_1c,0xff);
        set_text_colors(0xf,0xffffffff);
        set_text_pos(iVar9,local_30);
        draw_text(*(char **)(&DAT_000ae82e + local_24));
        present_screen_cursor();
      }
      else {
        pcVar8 = pcVar7 + 1;
        *pcVar7 = '\0';
        iVar5 = text_width(pcVar8);
        set_text_colors(0xff,0xffffffff);
        set_text_pos(iVar9,local_30);
        iVar3 = local_30;
        draw_text(*(char **)(&DAT_000ae82e + local_24));
        set_text_pos(0x24d - iVar5,iVar3);
        draw_text(pcVar8);
        present_screen_cursor();
        FUN_00013f60(local_1c,0xff);
        set_text_colors(0xf,0xffffffff);
        set_text_pos(iVar9,local_30);
        iVar9 = local_30;
        draw_text(*(char **)(&DAT_000ae82e + local_24));
        set_text_pos(0x24d - iVar5,iVar9);
        draw_text(pcVar8);
        present_screen_cursor();
        *pcVar7 = ':';
      }
      local_30 = local_30 + DAT_00115430;
    }
    local_24 = local_24 + 6;
    local_28 = local_28 + 1;
  } while (local_28 < 0x110);
  sfx_stop(0xfffffffe);
  music_set_sequence_volume(-2,0,4000);
  FUN_000619b0(1000);
  fade_out_palette((char *)&palette_lut,1);
  clear_screen(0);
  present_screen_cursor();
  FUN_000619b0(3000);
  melee_play_menu_music();
  set_cursor_arrow();
  poll_input_event();
  return;
}

/* ---- FUN_00014b00 @ 0x00014b00  size=452 ---- */
undefined4 FUN_00014b00(int *param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  int *piVar2;
  undefined4 uVar3;
  int iVar4;
  undefined3 extraout_var_00;
  undefined2 extraout_var_01;
  
  if (*param_1 == 1) {
    piVar2 = (int *)param_1[1];
    if (piVar2 < (int *)0x13c) {
      if (piVar2 < (int *)0x12e) {
        if (piVar2 == (int *)0x1b) {
          bVar1 = interface_is_mode('\x06');
          piVar2 = (int *)CONCAT31(extraout_var_00,bVar1);
          if (!bVar1) {
            piVar2 = (int *)interface_set_mode('\x06');
            goto LAB_00014c4c;
          }
        }
      }
      else {
        if (piVar2 < (int *)0x12f) {
          uVar3 = save_screenshot_pcx();
          return CONCAT31((int3)((uint)uVar3 >> 8),1);
        }
        if (piVar2 == (int *)0x13b) {
LAB_00014b77:
          uVar3 = show_help_screen(interface_mode);
          return CONCAT31((int3)((uint)uVar3 >> 8),1);
        }
      }
    }
    else {
      if (piVar2 < (int *)0x13d) {
        interface_push(piVar2);
        save_game_dialog();
        uVar3 = interface_pop();
        return CONCAT31((int3)((uint)uVar3 >> 8),1);
      }
      if (piVar2 < (int *)0x13e) {
        bVar1 = any_save_file_exists();
        piVar2 = (int *)CONCAT31(extraout_var,bVar1);
        if (bVar1) {
          interface_push((int *)CONCAT31(extraout_var,bVar1));
          load_game_dialog();
          uVar3 = interface_pop();
          return CONCAT31((int3)((uint)uVar3 >> 8),1);
        }
      }
      else {
        if (piVar2 < (int *)0x13f) {
          interface_push(piVar2);
          ui_volume_control();
          uVar3 = interface_pop();
          return CONCAT31((int3)((uint)uVar3 >> 8),1);
        }
        if (piVar2 < (int *)0x140) {
          piVar2 = (int *)race_dialog_start('\v',0xd2b,param_1);
        }
        else if (piVar2 == (int *)&DAT_00000186) goto LAB_00014b77;
      }
    }
  }
  else {
    piVar2 = param_1;
    if ((*param_1 == 0x2000) && (param_1[1] == 6)) {
      _DAT_000aef14 = 1;
      _DAT_000aef18 = clock_get_speed();
      _DAT_000aef1c = 4000;
      gui_group_push((undefined4 *)&DAT_000aeeb4,0x1d50000);
      widget3_add_n((undefined4 *)&DAT_000aef00,1);
      gui_draw_all();
      DAT_000aeeb2 = 1;
      return CONCAT31((int3)(CONCAT22(extraout_var_01,0x100) >> 8),1);
    }
  }
  if (DAT_000aeeb2 != '\0') {
    iVar4 = *param_1;
    if ((iVar4 == 0x2000) && (iVar4 = param_1[1], iVar4 == 1)) {
      uVar3 = slider_get_value_group(0,0);
      clock_set_speed(uVar3);
      iVar4 = gui_group_pop();
      DAT_000aeeb2 = '\0';
    }
    return CONCAT31((int3)((uint)iVar4 >> 8),1);
  }
LAB_00014c4c:
  return (uint)piVar2 & 0xffffff00;
}

/* ---- FUN_00014d80 @ 0x00014d80  size=344 ---- */
void FUN_00014d80(int param_1,int param_2)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  ushort uVar4;
  ushort uVar5;
  uint uVar6;
  short sVar7;
  uint local_18;
  
  sector_view_reset(1);
  for (local_18 = 0; (ushort)local_18 < 2; local_18 = local_18 + 1) {
    uVar5 = 0;
    uVar4 = 0;
    iVar2 = param_1;
    if ((ushort)local_18 != 0) {
      iVar2 = param_2;
    }
    iVar2 = fleet_get(iVar2);
    if (iVar2 != 0) {
      pcVar1 = *(char **)(iVar2 + 0x2c);
      while ((pcVar1 != (char *)0x0 && (uVar4 < 0x19))) {
        sVar7 = *(short *)(&DAT_000aef28 + *pcVar1 * 2) + -1;
        if (pcVar1[1] != '\0') {
          uVar3 = local_18 & 0xffff;
          iVar2 = uVar3 * 100 + (uint)uVar5 * 4;
          *(char **)(&DAT_000e5f18 + iVar2) = pcVar1;
          *(char **)(&DAT_000e5e50 + iVar2) = pcVar1;
          *(short *)((int)&DAT_000c162c + (uint)uVar5 * 2 + uVar3 * 0x32) = sVar7;
          uVar4 = uVar4 + 1;
          *(short *)(&DAT_000c128a + sVar7 * 2 + uVar3 * 0x38) =
               *(short *)(&DAT_000c128a + sVar7 * 2 + uVar3 * 0x38) + 1;
        }
        pcVar1 = *(char **)(pcVar1 + 4);
        uVar5 = uVar5 + 1;
      }
    }
    local_18 = local_18 & 0xffff;
    *(ushort *)(&DAT_000e0570 + local_18 * 2) = uVar5 - uVar4;
    (&DAT_000c1288)[local_18 * 0x1c] = uVar4;
  }
  for (uVar5 = 0; uVar5 < 2; uVar5 = uVar5 + 1) {
    for (uVar3 = 0; (uVar3 & 0xffff) < 0x19; uVar3 = uVar3 + 1) {
      uVar6 = (uint)uVar5;
      sVar7 = *(short *)((int)&DAT_000c162c + (uVar3 & 0xffff) * 2 + uVar6 * 0x32);
      if (-1 < sVar7) {
        (&DAT_000c1694)[uVar6] = (&DAT_000c1694)[uVar6] + *(short *)(&DAT_000c16b8 + sVar7 * 0x16);
      }
    }
  }
  return;
}

/* ---- FUN_00014ee0 @ 0x00014ee0  size=208 ---- */
void FUN_00014ee0(int param_1,int param_2)

{
  void *pvVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  ushort uVar6;
  uint uVar7;
  
  uVar6 = 0;
  do {
    if (1 < uVar6) {
      return;
    }
    iVar3 = param_1;
    if (uVar6 != 0) {
      iVar3 = param_2;
    }
    for (uVar7 = 0; uVar4 = uVar7 & 0xffff, uVar4 < 0x19; uVar7 = uVar7 + 1) {
      pvVar1 = *(void **)(&DAT_000e5f18 + uVar4 * 4 + (uint)uVar6 * 100);
      if (pvVar1 != (void *)0x0) {
        bVar2 = false;
        if (*(char *)((int)pvVar1 + 1) != '\0') {
          for (uVar4 = uVar4 ^ uVar7; (uVar4 & 0xffff) < 0x19; uVar4 = uVar4 + 1) {
            if (pvVar1 == *(void **)(&DAT_000e5e50 + (uVar4 & 0xffff) * 4 + (uint)uVar6 * 100)) {
              bVar2 = true;
              break;
            }
          }
        }
        if (!bVar2) {
          ship_remove(iVar3,pvVar1);
        }
      }
    }
    if (((&DAT_000c1288)[(uint)uVar6 * 0x1c] == 0) ||
       (iVar5 = fleet_get(iVar3), *(char *)(iVar5 + 0x2b) == '\0')) {
      fleet_destroy(iVar3);
    }
    uVar6 = uVar6 + 1;
  } while( true );
}

/* ---- FUN_00014fb0 @ 0x00014fb0  size=26 ---- */
undefined1 FUN_00014fb0(void)

{
  if ((DAT_000c1290 != 0) && (DAT_000c1288 != 0)) {
    return 1;
  }
  return 0;
}

/* ---- FUN_00015040 @ 0x00015040  size=301 ---- */
void FUN_00015040(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined1 local_1c;
  
  if ((DAT_000aef64 != param_2) ||
     (CONCAT31((uint3)((uint)DAT_000aef64 >> 8) ^ (uint3)((uint)param_2 >> 8),DAT_000aef68) !=
      param_1)) {
    iVar6 = param_2 + -1;
    if (iVar6 < 0) {
      iVar6 = 0;
    }
    iVar1 = param_2 + 4;
    if (0xf < iVar1) {
      iVar1 = 0xf;
    }
    iVar4 = 10 - param_1;
    iVar7 = 0;
    iVar2 = 0;
    do {
      iVar5 = param_1 * ((int)(((uint)*(byte *)((int)&palette_lut + iVar7 + 2) +
                               (uint)*(byte *)((int)&palette_lut + iVar7 + 1) +
                               (uint)*(byte *)((int)&palette_lut + iVar7)) / 3) >> 2);
      (&DAT_000e0680)[iVar2] = (char)((iVar5 + param_2 * iVar4) / 10) + '\x10';
      (&DAT_000e0880)[iVar2] = (char)((iVar5 + iVar6 * iVar4) / 10) + '\x10';
      iVar3 = iVar2 + 1;
      iVar7 = iVar7 + 3;
      (&DAT_000e0780)[iVar2] = (char)((iVar1 * iVar4 + iVar5) / 10) + '\x10';
      iVar2 = iVar3;
    } while (iVar3 < 0xff);
    local_1c = (undefined1)param_1;
    DAT_000aef68 = local_1c;
    DAT_000aef64 = param_2;
  }
  return;
}

/* ---- FUN_00015170 @ 0x00015170  size=159 ---- */
void FUN_00015170(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short local_14;
  
  if ((param_1 < 0x256) && (param_3 < 0x1e0)) {
    FUN_00015040(param_5,param_6);
    if (0x255 < param_2) {
      param_2 = 0x255;
    }
    if (0x1df < param_4) {
      param_4 = 0x1df;
    }
    local_14 = (short)param_1;
    pbVar1 = (byte *)get_pixel_addr(local_14,(short)param_3);
    iVar2 = (int)screen_pitch;
    iVar4 = (param_2 - param_1) + 1;
    for (; iVar3 = iVar4, param_3 <= param_4; param_3 = param_3 + 1) {
      while (0 < iVar3) {
        *pbVar1 = (&DAT_000e0680)[*pbVar1];
        pbVar1 = pbVar1 + 1;
        iVar3 = iVar3 + -1;
      }
      pbVar1 = pbVar1 + (iVar2 - iVar4);
    }
  }
  return;
}

/* ---- FUN_00015210 @ 0x00015210  size=323 ---- */
void FUN_00015210(int param_1,int param_2,int param_3,int param_4)

{
  byte *pbVar1;
  short sVar2;
  int iVar3;
  short local_18;
  
  if ((param_1 < 599) && (param_3 < 0x1e0)) {
    if (0x1df < param_4) {
      param_4 = 0x1df;
    }
    if (0x255 < param_2) {
      param_2 = 0x255;
    }
    if (param_1 < param_2) {
      iVar3 = param_1;
      do {
        pbVar1 = (byte *)get_pixel_addr((short)iVar3,(short)param_4);
        put_pixel((short)iVar3,(short)param_4,(&DAT_000e0880)[*pbVar1]);
        iVar3 = iVar3 + 1;
      } while (iVar3 < param_2);
    }
    if (param_3 < param_4 + 1) {
      iVar3 = param_3;
      do {
        sVar2 = (short)iVar3;
        pbVar1 = (byte *)get_pixel_addr((short)param_2,sVar2);
        iVar3 = iVar3 + 1;
        put_pixel((short)param_2,sVar2,(&DAT_000e0880)[*pbVar1]);
      } while (iVar3 < param_4 + 1);
    }
    if (param_1 < param_2) {
      iVar3 = param_1;
      do {
        sVar2 = (short)iVar3;
        pbVar1 = (byte *)get_pixel_addr(sVar2,(short)param_3);
        iVar3 = iVar3 + 1;
        put_pixel(sVar2,(short)param_3,(&DAT_000e0780)[*pbVar1]);
      } while (iVar3 < param_2);
    }
    if (param_3 < param_4) {
      local_18 = (short)param_1;
      do {
        pbVar1 = (byte *)get_pixel_addr(local_18,(short)param_3);
        put_pixel(local_18,(short)param_3,(&DAT_000e0780)[*pbVar1]);
        param_3 = param_3 + 1;
      } while (param_3 < param_4);
    }
  }
  return;
}

/* ---- FUN_00015360 @ 0x00015360  size=99 ---- */
void FUN_00015360(void)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar4 = 0;
  iVar5 = 0;
  do {
    iVar2 = iVar4 + 1;
    pbVar1 = (byte *)((int)&palette_lut + iVar4);
    iVar3 = iVar4 + 2;
    iVar6 = iVar5 + 1;
    iVar4 = iVar4 + 3;
    (&DAT_000e0580)[iVar5] =
         (char)((int)(((uint)*(byte *)((int)&palette_lut + iVar3) +
                      (uint)*(byte *)((int)&palette_lut + iVar2) + (uint)*pbVar1) / 3) >> 2) +
         '\x10';
    iVar5 = iVar6;
  } while (iVar6 < 0xff);
  return;
}

/* ---- FUN_00015450 @ 0x00015450  size=142 ---- */
void FUN_00015450(int param_1,int param_2,int param_3,int param_4,char param_5)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if ((param_1 < 0x256) && (param_3 < 0x1e0)) {
    if (0x255 < param_2) {
      param_2 = 0x255;
    }
    if (0x1df < param_4) {
      param_4 = 0x1df;
    }
    iVar2 = (param_2 - param_1) + 1;
    pbVar1 = (byte *)get_pixel_addr((short)param_1,(short)param_3);
    iVar3 = (int)screen_pitch;
    for (; iVar4 = iVar2, param_3 <= param_4; param_3 = param_3 + 1) {
      while (0 < iVar4) {
        *pbVar1 = (&DAT_000e0580)[*pbVar1] + param_5;
        pbVar1 = pbVar1 + 1;
        iVar4 = iVar4 + -1;
      }
      pbVar1 = pbVar1 + (iVar3 - iVar2);
    }
  }
  return;
}

/* ---- FUN_000154e0 @ 0x000154e0  size=1382 ---- */
void FUN_000154e0(int param_1,int param_2,int param_3,int param_4,char param_5,byte param_6)

{
  char cVar1;
  char *pcVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char acStack_234 [480];
  int local_54;
  int local_3c;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  if (0x280 < param_4) {
    param_4 = 0x280;
  }
  memset(acStack_234,0,0x1e0);
  if (param_1 == 2) {
    iVar6 = param_2 + param_4;
    iVar8 = param_2 - param_4;
    if (iVar8 < 0) {
      iVar8 = 0;
    }
    if (0x256 < iVar6) {
      iVar6 = 0x255;
    }
    pcVar2 = (char *)get_pixel_addr((short)iVar8,(short)param_3);
    for (; iVar8 <= iVar6; iVar8 = iVar8 + 1) {
      cVar1 = *pcVar2;
      pcVar2 = pcVar2 + 1;
      put_pixel((short)iVar8,(short)param_3,cVar1 + param_5);
    }
    acStack_234[param_3] = '\x01';
  }
  iVar6 = 1;
  iVar8 = param_4 * -2 + 3;
  if (0 < param_4) {
    local_1c = param_2 + -param_4;
    local_18 = param_4 + param_2;
    local_2c = -param_4 + param_3;
    local_28 = param_4 + param_3;
    local_3c = 4;
    local_30 = param_4;
    iVar5 = param_2;
    local_24 = param_2;
    local_20 = param_3;
    local_14 = param_2;
    local_10 = param_3;
    do {
      local_10 = local_10 + 1;
      local_14 = local_14 + -1;
      local_20 = local_20 + -1;
      local_24 = local_24 + 1;
      local_34 = iVar5 + -1;
      if (param_1 == 2) {
        iVar3 = param_3 - local_30;
        if ((-1 < iVar3) && (acStack_234[iVar3] == '\0')) {
          acStack_234[iVar3] = '\x01';
          iVar7 = param_2 + iVar6;
          iVar4 = iVar5;
          if (iVar5 < 0) {
            iVar4 = 0;
          }
          if (0x255 < iVar7) {
            iVar7 = 0x255;
          }
          pcVar2 = (char *)get_pixel_addr((short)iVar4,(short)iVar3);
          for (; iVar4 < iVar7; iVar4 = iVar4 + 1) {
            *pcVar2 = *pcVar2 + param_5;
            pcVar2 = pcVar2 + 1;
          }
        }
        iVar3 = param_3 + local_30;
        if ((iVar3 < 0x1e0) && (acStack_234[iVar3] == '\0')) {
          iVar4 = param_2 + iVar6;
          acStack_234[iVar3] = '\x01';
          if (iVar5 < 0) {
            iVar5 = 0;
          }
          if (0x255 < iVar4) {
            iVar4 = 0x255;
          }
          pcVar2 = (char *)get_pixel_addr((short)iVar5,(short)iVar3);
          for (; iVar5 < iVar4; iVar5 = iVar5 + 1) {
            *pcVar2 = *pcVar2 + param_5;
            pcVar2 = pcVar2 + 1;
          }
        }
        iVar5 = param_3 - iVar6;
        if ((-1 < iVar5) && (acStack_234[iVar5] == '\0')) {
          acStack_234[iVar5] = '\x01';
          iVar3 = (param_2 - local_30) + 1;
          iVar4 = param_2 + local_30;
          if (iVar3 < 0) {
            iVar3 = 0;
          }
          if (0x255 < iVar4) {
            iVar4 = 0x255;
          }
          pcVar2 = (char *)get_pixel_addr((short)iVar3,(short)iVar5);
          for (; iVar3 < iVar4; iVar3 = iVar3 + 1) {
            *pcVar2 = *pcVar2 + param_5;
            pcVar2 = pcVar2 + 1;
          }
        }
        iVar5 = param_3 + iVar6;
        if ((iVar5 < 0x1e0) && (acStack_234[iVar5] == '\0')) {
          acStack_234[iVar5] = '\x01';
          iVar3 = (param_2 - local_30) + 1;
          iVar4 = param_2 + local_30;
          if (iVar3 < 0) {
            iVar3 = 0;
          }
          if (0x255 < iVar4) {
            iVar4 = 0x255;
          }
          pcVar2 = (char *)get_pixel_addr((short)iVar3,(short)iVar5);
          for (; iVar3 < iVar4; iVar3 = iVar3 + 1) {
            *pcVar2 = *pcVar2 + param_5;
            pcVar2 = pcVar2 + 1;
          }
        }
      }
      local_54 = (int)(short)local_28;
      put_pixel((short)local_24,(short)local_28,param_6);
      put_pixel((short)local_24,(short)local_2c,param_6);
      put_pixel((short)local_14,(short)local_54,param_6);
      put_pixel((short)local_14,(short)local_2c,param_6);
      local_54 = (int)(short)local_18;
      put_pixel((short)local_18,(short)local_10,param_6);
      put_pixel((short)local_54,(short)local_20,param_6);
      put_pixel((short)local_1c,(short)local_10,param_6);
      put_pixel((short)local_1c,(short)local_20,param_6);
      if (iVar8 < 0) {
        iVar8 = iVar8 + local_3c + 6;
      }
      else {
        local_18 = local_18 + -1;
        local_28 = local_28 + -1;
        local_1c = local_1c + 1;
        iVar8 = iVar8 + (iVar6 - local_30) * 4 + 10;
        local_30 = local_30 + -1;
        local_2c = local_2c + 1;
      }
      iVar6 = iVar6 + 1;
      local_3c = local_3c + 4;
      iVar5 = local_34;
    } while (iVar6 <= local_30);
  }
  return;
}

/* ---- FUN_00015a50 @ 0x00015a50  size=143 ---- */
void FUN_00015a50(short param_1,short param_2,int param_3,int param_4)

{
  undefined2 uVar1;
  byte bVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  
  mark_dirty_rows(param_2,param_2 + (short)param_4 + -1);
  pbVar3 = (byte *)get_pixel_addr(param_1,param_2);
  iVar5 = (int)screen_pitch;
  while (iVar4 = param_3, 0 < param_4) {
    while (0 < iVar4) {
      uVar1 = *(undefined2 *)((int)&palette_lut + (uint)*pbVar3 * 3);
      bVar2 = *(char *)((int)&palette_lut + (uint)*pbVar3 * 3 + 2) +
              (char)uVar1 + (char)((ushort)uVar1 >> 8);
      if (bVar2 < 9) {
        bVar2 = 0;
      }
      else {
        bVar2 = bVar2 / 0x2f + 0x10;
      }
      *pbVar3 = bVar2;
      iVar4 = iVar4 + -1;
      pbVar3 = pbVar3 + 1;
    }
    pbVar3 = pbVar3 + (iVar5 - param_3);
    param_4 = param_4 + -1;
  }
  return;
}

/* ---- FUN_00015ae0 @ 0x00015ae0  size=45 ---- */
uint FUN_00015ae0(undefined4 param_1,int param_2,int param_3,int param_4,int param_5)

{
  uint uVar1;
  short local_4;
  short sStack_2;
  
  local_4 = (short)param_1;
  uVar1 = (uint)local_4;
  if ((param_2 <= (int)uVar1) && ((int)uVar1 <= param_4)) {
    sStack_2 = (short)((uint)param_1 >> 0x10);
    uVar1 = (uint)sStack_2;
    if ((param_3 <= (int)uVar1) && ((int)uVar1 <= param_5)) {
      return CONCAT31((int3)(char)((uint)param_1 >> 0x18),1);
    }
  }
  return uVar1 & 0xffffff00;
}

/* ---- FUN_00015b10 @ 0x00015b10  size=34 ---- */
void FUN_00015b10(undefined4 param_1,undefined4 param_2,undefined4 param_3,char *param_4)

{
  set_text_pos(param_1,param_2);
  set_text_colors(param_3,0xffffffff);
  set_text_outline_color(0xffffffff);
  draw_text(param_4);
  return;
}

/* ---- FUN_00015b40 @ 0x00015b40  size=30 ---- */
void FUN_00015b40(uint param_1)

{
  char acStack_6c [100];
  
  FUN_0006e406(param_1,acStack_6c,10);
  draw_text(acStack_6c);
  return;
}

/* ---- FUN_00015b60 @ 0x00015b60  size=52 ---- */
void FUN_00015b60(uint param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  char acStack_6c [100];
  
  FUN_0006e406(param_1,acStack_6c,10);
  iVar1 = text_width(acStack_6c);
  set_text_pos(param_2 - iVar1,param_3);
  draw_text(acStack_6c);
  return;
}

/* ---- FUN_00015bc0 @ 0x00015bc0  size=67 ---- */
void FUN_00015bc0(undefined4 *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < DAT_000aef6c) {
    iVar1 = 0;
    do {
      if ((int)param_1[4] < *(int *)((int)&DAT_000e0990 + iVar1)) break;
      iVar1 = iVar1 + 0x14;
      iVar2 = iVar2 + 1;
    } while (iVar1 < DAT_000aef6c * 0x14);
  }
  FUN_00015c10(param_1,iVar2);
  return;
}

/* ---- FUN_00015c10 @ 0x00015c10  size=141 ---- */
void FUN_00015c10(undefined4 *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  if (DAT_000aef6c < 0x80) {
    uVar1 = DAT_000aef6c + 1;
    if (param_2 < (int)DAT_000aef6c) {
      iVar2 = DAT_000aef6c * 0x14 + -0x14;
      DAT_000aef6c = DAT_000aef6c + 1;
      do {
        puVar5 = (undefined4 *)((int)&DAT_000e0994 + iVar2);
        puVar4 = (undefined4 *)((int)&DAT_000e0980 + iVar2);
        iVar2 = iVar2 + -0x14;
        for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar5 = *puVar4;
          puVar4 = puVar4 + 1;
          puVar5 = puVar5 + 1;
        }
        uVar1 = DAT_000aef6c;
      } while (param_2 * 0x14 + -0x14 < iVar2);
    }
    DAT_000aef6c = uVar1;
    puVar5 = &DAT_000e0980 + param_2 * 5;
    for (iVar2 = 5; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar5 = *param_1;
      param_1 = param_1 + 1;
      puVar5 = puVar5 + 1;
    }
  }
  return;
}

/* ---- FUN_00015ca0 @ 0x00015ca0  size=57 ---- */
void FUN_00015ca0(undefined4 param_1)

{
  int iVar1;
  int in_stack_00000004;
  undefined4 local_14;
  
  local_14 = param_1;
  iVar1 = get_ticks();
  if (in_stack_00000004 <= iVar1) {
    get_ticks();
  }
  FUN_00015bc0(&local_14);
  return;
}

/* ---- FUN_00015d20 @ 0x00015d20  size=11 ---- */
bool FUN_00015d20(void)

{
  return DAT_000aef6c == 0;
}

/* ---- FUN_00015d30 @ 0x00015d30  size=73 ---- */
uint FUN_00015d30(int *param_1)

{
  int *piVar1;
  
  piVar1 = param_1;
  if (0 < DAT_000aef6c) {
    piVar1 = (int *)0x0;
    do {
      if ((*param_1 == piVar1[0x38260]) && (param_1[1] == piVar1[0x38261])) {
        return CONCAT31((int3)((uint)piVar1 >> 8),1);
      }
      piVar1 = piVar1 + 5;
    } while ((int)piVar1 < DAT_000aef6c * 0x14);
  }
  return (uint)piVar1 & 0xffffff00;
}
