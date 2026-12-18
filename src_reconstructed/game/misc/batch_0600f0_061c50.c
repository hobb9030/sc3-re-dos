/* ==================================================================
 * src_reconstructed/game/misc/batch_0600f0_061c50.c
 * Batch of unnamed functions (game/misc), 25 total.
 * FUN_000600f0@000600f0, FUN_00060100@00060100, FUN_00060130@00060130, FUN_00060160@00060160, FUN_00060170@00060170, FUN_00060180@00060180, FUN_000601a0@000601a0, FUN_000601e0@000601e0, FUN_00060330@00060330, FUN_000616d3@000616d3, FUN_00061716@00061716, FUN_0006171c@0006171c, FUN_00061740@00061740, FUN_00061750@00061750, FUN_00061770@00061770, FUN_00061790@00061790, FUN_000617d0@000617d0, FUN_000617e0@000617e0, FUN_00061850@00061850, FUN_000619b0@000619b0, FUN_000619f0@000619f0, FUN_00061a00@00061a00, FUN_00061a30@00061a30, FUN_00061bf0@00061bf0, FUN_00061c50@00061c50
 *
 * This code is not analyzed yet: the functions have no meaningful names (FUN_*). Once a name
 * appears in SC3_analysis/notes/names_*.csv, the generator will split them into their own files.
 * ================================================================== */
#include "sc3.h"

/* ---- FUN_000600f0 @ 0x000600f0  size=10 ---- */
void FUN_000600f0(void)

{
  object_consume('_');
  return;
}

/* ---- FUN_00060100 @ 0x00060100  size=38 ---- */
void FUN_00060100(void)

{
  object_mark_used('W');
  object_mark_used('<');
  queue_schedule_event(0x11f80,1);
  return;
}

/* ---- FUN_00060130 @ 0x00060130  size=45 ---- */
void FUN_00060130(void)

{
  object_set_flag('W',0x40,'\x01');
  object_consume('W');
  object_consume('@');
  return;
}

/* ---- FUN_00060160 @ 0x00060160  size=10 ---- */
void FUN_00060160(void)

{
  object_consume('e');
  return;
}

/* ---- FUN_00060170 @ 0x00060170  size=10 ---- */
void FUN_00060170(void)

{
  system_mark_visited(0x7f);
  return;
}

/* ---- FUN_00060180 @ 0x00060180  size=18 ---- */
void FUN_00060180(void)

{
  queue_schedule_event(0x126e0,3);
  return;
}

/* ---- FUN_000601a0 @ 0x000601a0  size=10 ---- */
void FUN_000601a0(void)

{
  race_set_met('\x1c');
  return;
}

/* ---- FUN_000601e0 @ 0x000601e0  size=192 ---- */
void FUN_000601e0(undefined4 param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  melee_play_menu_music();
  draw_begin();
  fade_out_palette((char *)&palette_lut,1);
  uVar1 = clear_screen(0);
  draw_end(uVar1);
  draw_begin();
  set_draw_origin(0,0);
  draw_picture_id(1);
  commit_palette();
  interface_enter_fullscreen('\x01');
  iVar2 = push_text_context(0x50,0x78,0x230,0x140);
  text_context_select(iVar2);
  set_text_context(iVar2,1,0xf,0xffffffff);
  uVar1 = text_printf("%s\n",param_1);
  draw_end(uVar1);
  do {
    iVar3 = poll_event();
  } while (iVar3 == 0);
  pop_text_context(iVar2);
  interface_leave_fullscreen();
  interface_stop();
  return;
}

/* ---- FUN_00060330 @ 0x00060330  size=215 ---- */
undefined4 FUN_00060330(short param_1,short param_2,void *param_3)

{
  undefined4 uVar1;
  
  if (((q_data == (void *)0x0) && (param_3 != (void *)0x0)) &&
     (DAT_000dbca0 = param_3, q_data = malloc(0x12c06), q_data != (void *)0x0)) {
    video_init();
    set_viewport(param_1,param_2);
    memset(DAT_000dbca0,0,0x300);
    uVar1 = ini_get_fallback((byte *)"AUDIOLAG",1,(char *)0x0,0);
    switch(uVar1) {
    default:
      DAT_000dbc94 = 1;
      DAT_000dbc90 = 0;
      return q_viewport;
    case 2:
      DAT_000dbc94 = 0;
      DAT_000dbc90 = 1;
      return q_viewport;
    case 3:
      DAT_000dbc94 = 1;
      DAT_000dbc90 = 1;
      break;
    case 0xffffffff:
    case 0:
      DAT_000dbc94 = 0;
      DAT_000dbc90 = 0;
    }
  }
  return q_viewport;
}

/* ---- FUN_000616d3 @ 0x000616d3  size=19 ---- */
void FUN_000616d3(int *param_1,undefined1 param_2)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)*param_1;
  *param_1 = (int)(puVar1 + 1);
  *puVar1 = param_2;
  param_1[4] = param_1[4] + 1;
  return;
}

/* ---- FUN_00061716 @ 0x00061716  size=6 ---- */
undefined * FUN_00061716(void)

{
  return &DAT_000dbcb4;
}

/* ---- FUN_0006171c @ 0x0006171c  size=36 ---- */
uint FUN_0006171c(void)

{
  uint *puVar1;
  uint uVar2;
  
  puVar1 = (uint *)FUN_00061716();
  uVar2 = 0;
  if (puVar1 != (uint *)0x0) {
    uVar2 = *puVar1 * 0x41c64e6d + 0x3039;
    *puVar1 = uVar2;
    uVar2 = uVar2 >> 0x10 & 0x7fff;
  }
  return uVar2;
}

/* ---- FUN_00061740 @ 0x00061740  size=16 ---- */
void FUN_00061740(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = (undefined4 *)FUN_00061716();
  if (puVar1 != (undefined4 *)0x0) {
    *puVar1 = param_1;
  }
  return;
}

/* ---- FUN_00061750 @ 0x00061750  size=25 ---- */
undefined4 FUN_00061750(undefined4 param_1)

{
  FUN_00066d58();
  return param_1;
}

/* ---- FUN_00061770 @ 0x00061770  size=28 ---- */
void FUN_00061770(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 unaff_ECX;
  
  _dos_setvect(0x24,param_2,DAT_000dbcd0,CONCAT22((short)((uint)unaff_ECX >> 0x10),DAT_000dbcd4));
  return;
}

/* ---- FUN_00061790 @ 0x00061790  size=56 ---- */
void FUN_00061790(undefined4 param_1)

{
  undefined4 unaff_EDX;
  ushort in_CS;
  
  DAT_000dbcd0 = FUN_00075dee(0x24,unaff_EDX,FUN_00061750);
  DAT_000dbcd4 = (undefined2)unaff_EDX;
  _dos_setvect(0x24,unaff_EDX,FUN_00061750,(uint)in_CS);
  atexit(FUN_00061770);
  return;
}

/* ---- FUN_000617d0 @ 0x000617d0  size=12 ---- */
void FUN_000617d0(void)

{
  AIL_shutdown();
  return;
}

/* ---- FUN_000617e0 @ 0x000617e0  size=57 ---- */
void FUN_000617e0(int param_1,int param_2,char *param_3)

{
  undefined4 uVar1;
  int iVar2;
  
  FUN_0006af60();
  load_ini_and_cmdline_overrides(param_1,param_2,param_3);
  uVar1 = FUN_00061cc0();
  FUN_00061790(uVar1);
  AIL_startup();
  AIL_delay(2);
  iVar2 = atexit(FUN_000617d0);
  FUN_00061a30(iVar2);
  return;
}

/* ---- FUN_00061850 @ 0x00061850  size=54 ---- */
bool FUN_00061850(char *param_1,char *param_2)

{
  char *pcVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  
  cVar2 = *param_2;
  while (cVar2 != '\0') {
    iVar3 = tolower((int)*param_1);
    iVar4 = tolower((int)*param_2);
    if (iVar3 != iVar4) break;
    param_1 = param_1 + 1;
    pcVar1 = param_2 + 1;
    param_2 = param_2 + 1;
    cVar2 = *pcVar1;
  }
  return *param_2 == '\0';
}

/* ---- FUN_000619b0 @ 0x000619b0  size=52 ---- */
void FUN_000619b0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = get_ticks();
  iVar4 = 0;
  iVar3 = 0;
  do {
    iVar2 = get_ticks();
    if (iVar4 == iVar2) {
      iVar3 = iVar3 + 1;
    }
    else {
      iVar3 = 0;
      iVar4 = iVar2;
    }
  } while ((iVar2 < param_1 + iVar1) && (iVar3 < 1500000));
  return;
}

/* ---- FUN_000619f0 @ 0x000619f0  size=8 ---- */
void FUN_000619f0(void)

{
  DAT_000dbcdc = DAT_000dbcdc + 10;
  return;
}

/* ---- FUN_00061a00 @ 0x00061a00  size=37 ---- */
void FUN_00061a00(void)

{
  AIL_stop_timer(DAT_000dbcd8);
  AIL_release_timer_handle(DAT_000dbcd8);
  return;
}

/* ---- FUN_00061a30 @ 0x00061a30  size=95 ---- */
void FUN_00061a30(undefined4 param_1)

{
  DAT_000dbcd8 = AIL_register_timer(FUN_000619f0);
  if (DAT_000dbcd8 == 0xffffffff) {
    printf("ERROR: Unable to register update_timer()\n");
    exit_game(0x14);
  }
  AIL_set_timer_frequency(DAT_000dbcd8,100);
  AIL_start_timer(DAT_000dbcd8);
  atexit(FUN_00061a00);
  return;
}

/* ---- FUN_00061bf0 @ 0x00061bf0  size=6 ---- */
undefined4 FUN_00061bf0(void)

{
  return DAT_000dbce0;
}

/* ---- FUN_00061c50 @ 0x00061c50  size=30 ---- */
undefined4 FUN_00061c50(undefined4 param_1)

{
  FUN_00066d58();
  DAT_000dbce6 = DAT_000dbce6 + 1;
  return param_1;
}
