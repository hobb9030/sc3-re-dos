/* ==================================================================
 * src_reconstructed/game/misc/batch_012700_013cb0.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_00012700@00012700, FUN_00012720@00012720, FUN_00012740@00012740, FUN_00012760@00012760, FUN_00012780@00012780, FUN_000127a0@000127a0, FUN_00012810@00012810, FUN_00012830@00012830, FUN_00012850@00012850, FUN_000128c0@000128c0, FUN_000128e0@000128e0, FUN_00012900@00012900, FUN_00012920@00012920, FUN_00012960@00012960, FUN_00012a10@00012a10, FUN_00012a30@00012a30, FUN_00012af0@00012af0, FUN_00012b10@00012b10, FUN_00012be0@00012be0, FUN_00012c90@00012c90, FUN_00012cd0@00012cd0, FUN_00013000@00013000, FUN_00013430@00013430, FUN_00013ba0@00013ba0, FUN_00013cb0@00013cb0
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_00012700 @ 0x00012700  size=23 ---- */
undefined4 FUN_00012700(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x4fd,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012720 @ 0x00012720  size=23 ---- */
undefined4 FUN_00012720(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd1d,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012740 @ 0x00012740  size=23 ---- */
undefined4 FUN_00012740(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\x10',0x6d7,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012760 @ 0x00012760  size=23 ---- */
undefined4 FUN_00012760(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\x14',0x998,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012780 @ 0x00012780  size=23 ---- */
undefined4 FUN_00012780(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\x1c',0xcf5,param_3);
  return 0xffffffff;
}

/* ---- FUN_000127a0 @ 0x000127a0  size=97 ---- */
void FUN_000127a0(void)

{
  int iVar1;
  int iVar2;
  
  system_set_flag(0x5c,1,'\0');
  system_mark_visited(0x5c);
  planet_mark_explored(0x2d0);
  iVar2 = 0;
  iVar1 = fleet_create(0x2d0,0);
  do {
    iVar2 = iVar2 + 1;
    fleet_add_ship(iVar1,0x14,0);
  } while (iVar2 < 5);
  queue_schedule_event(0x12810,10);
  return;
}

/* ---- FUN_00012810 @ 0x00012810  size=23 ---- */
undefined4 FUN_00012810(void)

{
  queue_schedule_event(0x12830,1);
  return 0xffffffff;
}

/* ---- FUN_00012830 @ 0x00012830  size=23 ---- */
undefined4 FUN_00012830(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\n',0x539,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012850 @ 0x00012850  size=107 ---- */
uint FUN_00012850(int param_1,short param_2,undefined4 param_3)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined3 extraout_var;
  
  if (((param_1 == 0) && (param_2 == 0x83)) && (DAT_000b4908 == '\0')) {
    uVar2 = fleet_has_ship_of_race(0,'\x14');
    if ((char)uVar2 == '\0') {
      uVar3 = race_dialog_start('\n',0x53f,param_3);
      return uVar3 & 0xffffff00;
    }
    bVar1 = choice_is_asked(0x541,0);
    param_1 = CONCAT31(extraout_var,bVar1);
    if (!bVar1) {
      param_1 = race_dialog_start('\n',0x541,param_3);
    }
    if (DAT_000b4908 == '\0') {
      param_1 = queue_schedule_event(76000,0);
    }
  }
  return CONCAT31((int3)((uint)param_1 >> 8),1);
}

/* ---- FUN_000128c0 @ 0x000128c0  size=23 ---- */
undefined4 FUN_000128c0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd1b,param_3);
  return 0xffffffff;
}

/* ---- FUN_000128e0 @ 0x000128e0  size=23 ---- */
undefined4 FUN_000128e0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd21,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012900 @ 0x00012900  size=30 ---- */
undefined4 FUN_00012900(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\v',0xd12,param_3);
  DAT_000b4910 = 1;
  return 0xffffffff;
}

/* ---- FUN_00012920 @ 0x00012920  size=50 ---- */
undefined4 FUN_00012920(undefined4 param_1)

{
  interface_push(param_1);
  FUN_00013cb0();
  set_viewport(0,0x50);
  show_message_by_id(0x396);
  FUN_00013cf0();
  interface_pop();
  return 0xffffffff;
}

/* ---- FUN_00012960 @ 0x00012960  size=161 ---- */
undefined4 FUN_00012960(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = fleet_create(0x2a6,1);
  iVar2 = 0;
  do {
    iVar2 = iVar2 + 1;
    fleet_add_ship(iVar1,0x11,-1);
  } while (iVar2 < 0xc);
  fleet_set_side(iVar1,1);
  fleet_set_flag(iVar1,0x200,'\x01');
  fleet_enter_system(iVar1,DAT_000b4850);
  fleet_hold(iVar1,0);
  fleet_set_handlers(iVar1,0,FUN_00012a10);
  queue_schedule_event(0x12af0,8);
  queue_schedule_event(0x12b10,10);
  return 0xffffffff;
}

/* ---- FUN_00012a10 @ 0x00012a10  size=28 ---- */
undefined4 FUN_00012a10(undefined4 param_1,int param_2,undefined4 param_3)

{
  if (param_2 == 0) {
    race_dialog_start('\x11',0x7ea,param_3);
    return 0xffffffff;
  }
  return 0;
}

/* ---- FUN_00012a30 @ 0x00012a30  size=182 ---- */
undefined4 FUN_00012a30(undefined4 param_1,undefined4 param_2)

{
  char *pcVar1;
  char *pcVar2;
  short *psVar3;
  int iVar4;
  ushort uVar5;
  int iVar6;
  undefined4 unaff_EBX;
  
  race_dialog_start('\x11',0x7f1,unaff_EBX);
  uVar5 = 0;
  do {
    psVar3 = colony_find(uVar5);
    if (*(char *)((int)psVar3 + 9) == '\x11') {
      colony_clear(uVar5);
    }
    uVar5 = uVar5 + 1;
  } while ((short)uVar5 < 0x404);
  for (iVar6 = 1; iVar4 = fleet_count(), iVar6 < iVar4; iVar6 = iVar6 + 1) {
    iVar4 = fleet_get(iVar6);
    if (iVar4 != 0) {
      pcVar1 = *(char **)(iVar4 + 0x2c);
      while (pcVar2 = pcVar1, pcVar2 != (char *)0x0) {
        pcVar1 = *(char **)(pcVar2 + 4);
        if (*pcVar2 == '\x11') {
          ship_remove(iVar6,pcVar2);
        }
      }
    }
  }
  object_mark_used('\x0f');
  planet_set_flag(0x2a6,2,'\0');
  system_set_flag(0x55,4,'\0');
  return 0xffffffff;
}

/* ---- FUN_00012af0 @ 0x00012af0  size=20 ---- */
undefined4 FUN_00012af0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  race_dialog_start('\0',0x56,param_3);
  return 0xffffffff;
}

/* ---- FUN_00012b10 @ 0x00012b10  size=201 ---- */
undefined4 FUN_00012b10(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 unaff_EBX;
  
  if (DAT_000b4850 == 0x83) {
    DAT_000b488f = 0;
    iVar3 = 0;
    iVar1 = fleet_create(0x3f5,3);
    do {
      iVar3 = iVar3 + 1;
      fleet_add_ship(iVar1,9,-1);
    } while (iVar3 < 0xf);
    fleet_set_handlers(iVar1,0,FUN_00012be0);
    fleet_set_flag(iVar1,0x200,'\x01');
    uVar2 = fleet_hold(iVar1,0);
    interface_push(uVar2);
    FUN_00013cb0();
    set_viewport(0,0);
    show_message_by_id(0x390);
    FUN_00013cf0();
    DAT_000b4890 = 1;
    interface_pop();
    return 0xffffffff;
  }
  DAT_000b488f = 1;
  race_dialog_start('\v',0xd2a,unaff_EBX);
  return 0xffffffff;
}

/* ---- FUN_00012be0 @ 0x00012be0  size=42 ---- */
undefined4 FUN_00012be0(undefined4 param_1,int param_2,undefined4 param_3)

{
  char cVar1;
  undefined3 extraout_var;
  
  if (param_2 == 0) {
    race_dialog_start('\t',0x42d,param_3);
    cVar1 = interface_is_running();
    if (cVar1 != '\0') {
      interface_push(CONCAT31(extraout_var,cVar1));
      FUN_00013cb0();
      set_viewport(0,0);
      show_message_by_id(0x391);
      FUN_00013cf0();
      race_dialog_start('\t',0x42e,param_3);
      interface_pop();
      queue_schedule_event(0x12900,5);
      queue_schedule_event(0x12c90,10);
      queue_schedule_event(0x121a0,0x5a);
      queue_schedule_event(0x12cd0,100);
    }
  }
  else {
    fleet_destroy(param_2);
    FUN_000115c0();
  }
  return 0xffffffff;
}

/* ---- FUN_00012c90 @ 0x00012c90  size=64 ---- */
undefined4 FUN_00012c90(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  
  bVar1 = race_met_enough();
  if (bVar1) {
    race_dialog_start('\v',0xd27,param_3);
  }
  else {
    race_dialog_start('\v',0xd28,param_3);
    queue_schedule_event(0x12c90,10);
  }
  return 0xffffffff;
}

/* ---- FUN_00012cd0 @ 0x00012cd0  size=111 ---- */
undefined4 FUN_00012cd0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  
  interface_push(param_1);
  FUN_00013cb0();
  set_viewport(0,0x50);
  bVar1 = race_met_enough();
  if (bVar1) {
    show_message_by_id(0x394);
    FUN_000619b0(1000);
    FUN_00013cf0();
    FUN_00013ff0('\x01',0x50,param_3);
    interface_stop();
  }
  else {
    show_message_by_id(0x393);
    FUN_00013cf0();
    game_over_show(7);
  }
  interface_pop();
  return 0xffffffff;
}

/* ---- FUN_00013000 @ 0x00013000  size=10 ---- */
void FUN_00013000(void)

{
  undefined4 unaff_ECX;
  undefined4 unaff_EDX;
  undefined4 unaff_EBX;
  
  thunk_FUN_0007c054(DAT_000ae7d0,unaff_EDX,unaff_EBX,unaff_ECX);
  return;
}

/* ---- FUN_00013430 @ 0x00013430  size=303 ---- */
void FUN_00013430(void)

{
  int iVar1;
  ushort uVar2;
  uint uVar3;
  ushort uVar4;
  ushort uVar5;
  
  if (DAT_000ae7e2 != 0) {
    uVar5 = 0xffff;
    uVar2 = 0;
    uVar4 = 0;
    if (DAT_000ae7e2 != 0) {
      do {
        if (uVar2 < *(ushort *)(&DAT_000e0446 + (uint)uVar4 * 8)) {
          uVar2 = *(ushort *)(&DAT_000e0446 + (uint)uVar4 * 8);
          uVar5 = uVar4;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < DAT_000ae7e2);
    }
    if (-1 < (short)uVar5) {
      iVar1 = (short)uVar5 * 8;
      uVar2 = 0;
      while (uVar3 = (uint)*(ushort *)(&DAT_000e0444 + iVar1),
            *(char *)(DAT_000e0558 + uVar3 + uVar2) != '\0') {
        uVar2 = uVar2 + 1;
      }
      uVar2 = uVar2 + 1;
      uVar4 = (short)(DAT_000e0562 - uVar3) - uVar2;
      if (uVar4 != 0) {
        memmove((void *)(uVar3 + DAT_000e0558),(void *)(uVar2 + uVar3 + DAT_000e0558),(uint)uVar4);
      }
      DAT_000e0562 = DAT_000e0562 - uVar2;
      uVar4 = (DAT_000ae7e2 - uVar5) - 1;
      if (uVar4 != 0) {
        memmove(&DAT_000e0440 + iVar1,(void *)(iVar1 + 0xe0448),(uint)uVar4 * 8);
      }
      DAT_000ae7e2 = DAT_000ae7e2 - 1;
      DAT_000ae7ee = DAT_000ae7ee + 1;
      if (uVar5 < DAT_000ae7e2) {
        do {
          uVar3 = (uint)uVar5;
          uVar5 = uVar5 + 1;
          *(ushort *)(&DAT_000e0444 + uVar3 * 8) = *(short *)(&DAT_000e0444 + uVar3 * 8) - uVar2;
        } while (uVar5 < DAT_000ae7e2);
      }
    }
  }
  return;
}

/* ---- FUN_00013ba0 @ 0x00013ba0  size=269 ---- */
void FUN_00013ba0(int param_1,int param_2,ushort param_3,byte param_4)

{
  bool bVar1;
  undefined *puVar2;
  int iVar3;
  
  if (param_1 == 0) {
    if (param_3 != 0) {
      play_sfx(param_3,1);
      return;
    }
  }
  else {
    puVar2 = build_asset_path(4,param_1);
    iVar3 = q_movie_open(puVar2,0);
    if (iVar3 != 0) {
      hide_mouse_cursor();
      reset_palette_lut();
      clear_screen(0);
      present_screen_cursor();
      bVar1 = false;
      if (param_3 != 0) {
        sfx_prepare(param_3);
      }
      do {
        q_movie_render_frame();
        q_frame_commit();
        q_movie_sync_frame((uint)DAT_00114f58,(uint)param_4);
        if ((param_3 != 0) && (!bVar1)) {
          bVar1 = true;
          play_sfx(param_3,1);
        }
        if (((param_2 != 0) && (param_2 < DAT_00114f34)) || (DAT_00114f34 < 1)) break;
        iVar3 = poll_event();
      } while (iVar3 == 0);
      if (param_3 != 0) {
        sfx_stop((int)(short)param_3);
      }
      q_movie_close();
      if (param_1 == 0x39b) {
        fade_out_palette((char *)&palette_lut,1);
        FUN_000619b0(1000);
      }
      if (param_1 != 0x39d) {
        reset_palette_lut();
        clear_screen(0);
        present_screen_cursor();
      }
    }
  }
  return;
}

/* ---- FUN_00013cb0 @ 0x00013cb0  size=52 ---- */
void FUN_00013cb0(void)

{
  music_set_sequence_volume(-2,0,2000);
  FUN_000619b0(1000);
  fade_out_palette((char *)&palette_lut,1);
  poll_input_event();
  return;
}
