# src — the decompiled C source of SC3.EXE

Every file here is compiled with Watcom C/C++ 10.0a (`wcc386 -otxn -s -4r`) by
`Tools/rebuild/build.py`, compared function by function with the original executable and
linked into `build/SC3.EXE` in place of the original code. See `Tools/rebuild/README.md`.

Rules:

* **File names are DOS 8.3, lower case** (`font.c`, `dlg01.c`, `sc3.h`): the compiler is a DOS
  program. A file may set its own flags with a first line `/* wcc386: <flags> */`.
* **One file = one original module** where possible (`data/rebuild/modules.csv` lists the
  recovered module ranges): the compiler pads and shares code between the functions of a
  module, so a whole module is what can match exactly.
* Functions keep the order of the original. A public function is matched to its address by
  name: a name of `data/rebuild/functions.csv`, a name in `names.csv`, or `sub_XXXXXX`
  (address, 6 hex digits) for a function without a name.
* Data is referred to by name: `names.csv` (`kind` = `data`), or `dat_XXXXXX` for any address
  referenced in the original. Watcom decorates data as `_name` and register-convention
  functions as `name_` — nothing to do in C, just declare them `extern`.
* Habits of wcc386 seen so far (each found by a match): a loop `for (i = 0; i < 16; i++)
  { s = &table[i]; ... }` with `unsigned i` becomes a pointer walk with the end in a register
  and no entry test, as in the original; `if (c) f(x, a); else f(x, b);` becomes one call with
  the argument pushed on two paths (a `?:` in the argument does not); the result of a
  function that the original sets but nobody reads (`free`: -1/0) is still part of the C;
  `min` written as `m = a; if (b < m) m = b;` (a `?:` gives `sbb`); `x * y` loads `x` first;
  `128 > i` and `i < 128` compile to different loops (a loop with `break` is rotated with
  `i < 128`, not with `128 > i`); `char` is unsigned in wcc386: a `movsx` of a byte means
  `signed char`; flags tested as `test byte ptr [m], 4` are bit fields
  (`unsigned char done : 1`); compares of a `char` with a `char` constant stay 8-bit only when
  both sides are `signed char` (or a cast like `(signed char)29`); a compare with a constant stays 8/16-bit only with a
  constant of that type (`x == (short)1`, `c != (char)1`); an early `return` that the original
  turns into a jump to the last statement means that statement runs on that path too;
  `return a() && b();` keeps its own `xor al,al; ret` apart from another `return 0` (an
  `if (...) return 1; return 0;` is merged with it); two functions ending in `return f(g(x));`
  share the tail `movsx eax,al` + the jump into `f`, aligned to 16 as a jump target - it looks
  like a separate function (0x29990) but is not one.
* The goal is byte identity. When a function is close but not equal, try
  `python Tools/rebuild/permute.py src/<file>.c <function>`; whatever it finds that matches
  is correct by construction.

`names.csv`: `addr` (hex), `name`, `kind` (`func` or `data`), `note`.

`font.h` holds the shared declarations of the text module. `wip/` is not compiled: drafts
that do not match yet.

| file | original | state |
|---|---|---|
| `font.c` | 0x68150–0x68960: text module (font cache, `load_font`, palette, metrics, colours, position, `draw_text`) — 18 functions | match |
| `fontcur.c` | 0x68EC0–0x68F10: `text_cursor_invert`, `text_cursor_set_visible` | match |
| `dialog.h` | declarations shared by the race dialog modules | — |
| `dlg00.c` | 0x57FF0–0x58378: dialog of race slot 0 | match |
| `dlg01.c` | 0x58380–0x585F0: dialog of race slot 1 (topic, choices, run, 6 callbacks) | match |
| `dlg02.c` | 0x585F0–0x58AE0: race slot 2 (with the voice table lookup) | match |
| `dlg04.c` | 0x58B90–0x58FB0: race slot 4 without its topic | match |
| `dlg06.c` | 0x58FB0–0x59570: race slot 6 | match |
| `dlg07.c` | 0x59570–0x599F0: race slot 7 | match |
| `dlg08.c` | 0x599F0–0x5A060: race slot 8 (a switch with a jump table) | match |
| `dlg09.c` | 0x5A060–0x5A130: race slot 9 | match |
| `dlg10.c` | 0x5A130–0x5A710: race slot 10 | match |
| `dlg11.c` | 0x5A710–0x5BD3A: race slot 11 (hint chains, a table of predicate/node functions, `sprintf`/`strcat` texts) | match |
| `dlg12.c` | 0x5BD40–0x5BDF3: race slot 12 | match |
| `dlg13.c` | 0x5BE00–0x5C3E0: race slot 13 | match |
| `dlg15.c` | 0x5C3E0–0x5C990: race slot 15 | match |
| `dlg16.c` | 0x5C990–0x5CF30: race slots 5 and 16 | match |
| `dlg18.c`–`dlg21.c` | 0x5CF30–0x5DE40: race slots 18–21 | match |
| `dlg17.c` | 0x5DE40–0x5E040: race slot 17 | match |
| `dlg22.c`, `dlg23.c` | 0x5E040–0x5E950: race slots 22, 23 | match |
| `dlg14.c` | 0x5E950–0x5ECE0: race slot 14 | match |
| `dlg24.c`–`dlg27.c` | 0x5ECE0–0x601B0: race slots 24–27 | match |
| `gameover.c` | 0x601B0–0x602A0: game over texts and screen (`game_over_show` falls through into `game_over_screen`) | match |
| `qmovie.c` | 0x602A0–0x616D3: Q movie player (open, chunk loop in memory blocks or from the file, frame commit, palette, timing) | match |
| `system.c` | 0x61750–0x61A96: int 24h handler, start-up and quit, prefix and hex helpers, date and time strings, the 100 Hz AIL timer | match |
| `cdfind.c` | `cd_find` (0x61AE0): one exit point - early returns made wcc386 add a result temporary and merge tails the original keeps apart | match |
| `wip/cdfind.c` | 0x61AA0–0x61BF0: `cd_spin_up` | right code; wcc386 merges return paths the original keeps apart |
| `cd.c` | 0x61BF0–0x61C4A: CD drive slot, waiting for the CD (end of the module of `system.c`) | match |
| `kbd.c` | 0x61C50–0x62466: keyboard — own int 9 handler (key states, lock keys, scan code tables, 16-key buffer, auto-repeat), or DOS input with Ctrl-Break counted (`NORMAL` in LEGEND.INI) — 19 functions | match |
| `ini.c` | 0x6246F–0x62C26: LEGEND.INI and command line settings (load, save, get, set, delete, iterate) | match |
| `gfx.c` | 0x62C30–0x62FBB: video mode, palette, fades | match |
| `gfxrect.c` | 0x62FF0–0x6387F: `scroll_rect_up`, `set_box_colors`, `reset_box_colors`, `draw_box_ex`, `draw_box`, `replace_color_rect`, `xor_rect`, `draw_circle` (one file: `xor_rect` ends in the epilogue of `scroll_rect_up`); all parameters `int`; in `draw_box_ex` `unsigned y2` and the order `i, h, n, w, w1, skip` give the original stack slots of x1/x2 (equal use counts - the order comes from the Shell sorts over all temporaries); in the circle `d = d + 4 * x + 6` and the dead stores `x = y = 0` of the original | match |
| `surface.h` | `struct surface` (shared by the video and sprite modules) | — |
| `video.h` | declarations of the video module | — |
| `video.c` | 0x6BDC0–0x6C310: video modes (VGA, mode X variants, VESA 0x101/0x112) and row tables, dirty rows of the 640x480 page, mouse cursor surfaces — 14 functions | match |
| `vidpres.c` | 0x6C4B0–0x6C5D6: `present_screen` | match |
| `vidsurf.c` | 0x6C830–0x6CAD5: create, initialise, decompress, release and fill surfaces, clip rectangle — 7 functions | match |
| `vidblit.c` | 0x6CCB0–0x6CCFF: `blit_raw` | match |
| `scrlrect.c` | `scroll_rect` (0x6CAE0): one exit point (`goto done` / `p = 0; done: return p;`) | match |
| `wip/vidwip.c` | `expand_page_to_24bit`, `present_screen_cursor`, `blit_clipped`, `blit_engine`, `blit_surface_raw` | registers and stack slots (`blit_engine` keeps 0x4C bytes of temporaries in the original) |
| `draw.h` | declarations of the drawing module | — |
| `draw.c` | 0x6D380–0x6D3AF: `move_to`, `line_to` | match |
| `drawpix.c` | 0x6E150–0x6E37E: draw mode with an undo buffer (0 copy, 1 and, 2 or, 3 xor, 0x7F replay), colour, pixels | match |
| `wip/drawwip.c` | `draw_line`, `fill_rect_engine` | stack slots and registers; behaviour equal (see below) |
| `mouse.h` | declarations of the mouse module | — |
| `mouse.c` | 0x67030–0x671EA: `init_mouse` (found by `permute.py`), `install_mouse_hooks` (int 33h/0Ch callback, AIL timer), `mouse_shutdown` | match |
| `mousedrw.c` | 0x67B10–0x68146: hiding the cursor around drawing (`draw_begin_rect`, `draw_begin`, `draw_end`), warp, state, buttons, motion — 14 functions | match |
| `tctx.h` | declarations of the text context module (10 text windows: rectangle, font, colours, cursor, margins, buffer, `- MORE -` pause) | — |
| `tctx.c` | 0x68F10: `text_contexts_reset` | match |
| `tctxsel.c` | 0x69030–0x6951C: colours and font, frame, close, activate, origin and cursor, select, buffered text, `- MORE -`, margins — 16 functions | match |
| `tctxrng.c` | 0x696B0–0x696E6: `draw_text_range`, `text_width_range` | match |
| `wip/tctxwip.c` | `push_text_context`, `text_context_newline` | registers, order of computations |
| `files.h` | declarations of the file module | — |
| `files.c` | 0x6AA70–0x6AB1F: stdio streams by DOS handle — open, stream of a handle, flush, close | match |
| `filesio.c` | 0x6ABB0–0x6ACE7: read, write, seek, tell, length, getc, putc, printf, gets by handle — 10 functions | match |
| `filebuf.c` | 0x6AB20–0x6ABAF: `handle_set_buffer` (`file_buf[n]` stored, tested and passed on without a local) | match |
| `mem.c` | 0x6ACF0–0x6B4CF: memory manager — start-up from the LEC* environment, shutdown, owners and purge functions, the block table | match |
| `mempurg.c`, `memfind.c` | 0x6B5A0 `mem_purge_until`, 0x6B780 `mem_find_block` | match |
| `memhnd.c` | 0x6B930–0x6BC5F: handles of movable blocks (alloc, size, shrink, free, lock, unlock), `malloc`, `realloc`, `free` (returns a status) — 12 functions | match |
| `memxor.c` | 0x6BD00–0x6BD3F: `memxor`, `memxor2` | match |
| `mempurge.c` | `mem_purge` (0x6B4D0): a chain of `continue`, the owner in `int o`, the size first into a local | match |
| `cpyskip.c` | `copy_skip` (0x6BD40): `int key` compared as `(unsigned char)key` - the original moves the int parameter through the stack into `ch` | match |
| `wip/memwip.c` | `mem_find_space`, `mem_compact`, `mem_largest_free`, `mem_total_free` | registers/stack slots; behaviour equal |
| `pcx.c`, `pcxshot.c` | 0x647F0 `pcx_write_rle_pair`; 0x64AB0–0x64C4F: PC speaker beep, screenshot to SCREENnn.PCX (key 0x1FF), `poll_event` | match |
| `wip/artmmrn.c` | `artifact_activate_mmrnmhrm_device` (between `artverb1.c` and `artverb2.c`) | one register: the loop keeps 0x2A in `cl` where the original keeps 1 |
| `pcxwrite.c` | 0x64820–0x64AAF: `write_pcx_file` (the 0x300-entry palette loop counts with the RLE counter `n`, not `i`) | match |
| `sound.h` | sound module: slots of loaded music and effects, voice records, AIL prototypes (cdecl) | — |
| `sound.c` | 0x64C50–0x654BF: `init_audio` (drivers from the INI, music bank GM.XMI, sound bank VOCDATA, voice double buffer), CD check, shutdown, music/sound switches — 8 functions | match |
| `sndslot.c` | 0x654E0–0x65B8F: switches, slots (find, free, alloc, prepare), purge hooks, loading of sequences and samples, music volume and preloading — 22 functions | match |
| `sndmus.c` | 0x65C50–0x65DAF: `music_is_playing`, `music_stop`, voice volume, `voice_stream_open` | match |
| `sndvoice.c` | 0x65E30–0x65FBF: `sample_stop_release`, `voice_play` | match |
| `sndvol.c` | 0x660B0–0x6636F: `voice_stop`, `voice_play_blocking`, sound volume, EOS callback, effect lock/prepare — 9 functions | match |
| `sndfxvol.c` | 0x66460–0x6650F: `sfx_duration_ms`, `sfx_set_volume` | match |
| `sndail.c` | 0x66630–0x66A5A: effect parameters, `sfx_is_playing`, `sfx_stop`, AIL memory/file/DPMI-lock callbacks — 15 functions | match |
| `vstream.c` | `voice_stream_refill` (0x65FC0): the clamp as `if (voice_remaining < voice_buf_size) want = voice_remaining; else want = voice_buf_size;` | match |
| `musstart.c`, `sndfeed.c`, `sfxplay.c` | `music_start` (0x65B90), `voice_stream_feed` (0x65DB0), `play_sfx` (0x66370): `s->handle = AIL_...(); if (!s->handle)` (not an assignment inside the `if`: it changes the registers of every later AIL call); the length clamp as in `voice_stream_refill` | match |
| `wip/sndwip.c` | `voice_enable`, `sfx_fade` | register choice, stack slots; behaviour equal |
| `files2.c` | 0x66D70–0x66FD4: game directories, numbered asset files (`build_asset_path`, `open_asset_file`), wrappers of the handle functions (read/write words, items, lines) — 18 functions | match |
| `piccache.c` | 0x6E430–0x6E6B0: picture cache of 128 sprite sequences with their palettes, purge hook | match |
| `mousetmr.c` | 0x672C0–0x674CF: `disable_drawing`, `mouse_event_callback` (far, `__loadds`, x in ecx, y in edx), `mouse_cursor_timer` (cdecl, AIL timer) | match |
| `mouseshp.c` | 0x67590–0x6775F: full-screen bounds, cursor shapes, `set_mouse_cursor` | match |
| `mousecch.c` | 0x67820–0x6795F: cache of cursor sprite sequences, `set_cursor_sprite` | match |
| `wip/mcurwip.c` | `enable_drawing`, `present_with_cursor`, `set_mouse_track` (the body of `present_with_cursor` lies after `set_mouse_track` without a prologue), `set_mouse_bounds`, `cursor_cache_load` | layout; registers; behaviour equal |
| `tctxputc.c` | 0x69D30: `text_context_putc` | match |
| `tctxbcl.c` | 0x6A710–0x6A7A8: `text_box_close` | match |
| `wip/txtwip2.c` | `text_context_write` (0x69870: word-wrapped output into a context; 43 bytes — registers, two stack slots), `text_printf` (0x69D60: a printf of its own over it; a plain variadic function, `text_printf_`, not `__cdecl`). `dos_close` (0x6A7A9) is not game code: the CRT module `close` (`close_: jmp __close_`), counted in the game module by `modules.csv` | draft |
| `tinline.c` | 0x6A250–0x6A44F: `text_input_line` (missed by Ghidra, no callers: edits a line in the current text context; the `done` code after the `for (;;)`, reached by `goto` from the Esc case) | match |
| `wip/tctxout.c` | `text_wrap_height`, `text_msgbox`, `text_box_open` | registers; `text_msgbox` keeps two copies of its exit |
| `race.c` | 0x283E0–0x2855F: race table (29 races): get, count, class (side) with its fleets and colonies, flags | match |
| `racedlg.c` | 0x28700–0x2883F: strength of a side, dialog node, saving | match |
| `wip/racewip.c` | `race_planet_suitability`, `race_get_kind` (its jump table follows the end of the other) | order of computations |
| `digsite.h`, `digsite.c`, `digreset.c`, `digsave.c` | 0x27FE0–0x283D3: dig sites (28): lookup, flags, special reset, collecting, saving — 11 functions | match |
| `digbegin.c` | 0x280A0–0x280DF: `digsite_begin` (the begun bit set before `progress = 0`) | match |
| `wip/digwip.c` | `digsite_advance` (bit fields in a word: byte tests in a register vs in memory) | registers |
| `planet.h`, `planet.c`, `planname.c`, `planvis.c` | 0x2B5C0–0x2B9AF: planet table (1028): get, flags (word and bit fields), system, moons, names like "Sol 3b", remapping, reset and saving — 17 functions | match |
| `planbnd.c` | 0x2B530–0x2B5BF: `planet_compute_bounds` (`unsigned i`: the join label after `?:` is then aligned as in the original) | match |
| `wip/planwip.c` | `planet_ordinal_in_system`, `planet_richest_owner`, `planet_richest_side` | registers; the store of `who = -1` before the first call |
| `fleet.h`, `fleet.c`, `fleetdup.c`, `fleetspd.c`, `fleetget.c`, `fleetstr.c`, `fleethst.c`, `encount.c`, `encdlg.c`, `fleetsav.c` | 0x2B9B0–0x2D04F: fleets (an array of 0x30-byte records that grows by 32): the starting fleets, hooks, create/find/duplicate/destroy, speed, follow, flags, side, strength, hostile fleets in the system, the encounter state, first contact, the FLEE save chunk — 33 functions | match |
| `fltside.c`, `fltload.c` | 0x2C1D0–0x2C1EF, 0x2D050–0x2D1DF: `fleet_get_side` (a conditional tail call of `fleet_no_side`, the aligned `return -1` block at 0x2C1E0 that Ghidra counted in it), `load_chunk_flee` (the else arm of `on_arrive` stores the loaded value) | match |
| `fltupd.c`, `fltmeet.c` | `fleet_update_all` (0x2C3F0: `f->target` read once into a local, both `abs()` into locals), `fleet_meet` (0x2C6A0: a second pointer `g = fb`, `(signed char)2` compares, the dead `a = b ? a : a` gives the original's `test ecx,ecx`) | match |
| `fltcreat.c`, `fltfind.c`, `battduel.c` | 0x2BC30–0x2BD3F, 0x2C280–0x2C39F, 0x2CDA0–0x2CEAF: `fleet_create`, `fleet_find_orbiting`, `fleet_find_next_by_planet`, `fleet_find_next_docked` (the fleet flags tested through 16-bit bit-fields, `FLAGS16`; the parameter `i` is the loop variable), `battle_duel_round` (`crew[i] -= dmg < crew[i] ? dmg : crew[i]`) | match |
| `fltarriv.c` | 0x2C880–0x2CB7F: `fleet_transfer_ships`, `fleet_arrive` (one file: the jump table of `fleet_arrive` lies after `fleet_transfer_ships`; flags through `FLAGS16`) | match |
| `wip/fleetwip.c` | `fleet_enter_system`, `fleet_set_destination`, `battle_autoresolve` | registers, order of stack slots |
| `ship.c` | 0x2D1E0–0x2D6CC: ships — a pool of 4000 8-byte records (malloc when full), the ship list of a fleet: add (crew from the race), move, split off a race, remove, walk, the count by side/system/race for the galaxy map — 15 functions | match |
| `colony.h`, `colony.c`, `colclear.c`, `colflag.c`, `colrate.c`, `colprod.c`, `colsave.c` | 0x2D6D0–0x2EA2F: colonies (a growing array of 0x50-byte records): the 26 starting colonies, delete, flags, side and race, RU, research and artifacts collected at the orbited planet, the costs of the 12 actions, dividing the population between them, the galaxy map statistics, the production step, the COLO save chunk — 27 functions | match |
| `colrate2.c` | 0x2DA90–0x2DB9F: the rates of all colonies of a race adjusted or set, the rate of one colony (`colony_adjust_rate_all_race` found by `permute.py`: `colony_count > i`, `colony_list[i].race == race`) — 3 functions | match |
| `colhost.c`, `colact.c` | 0x2DC40–0x2DC6F, 0x2E210–0x2E86F: `colony_can_host_object` (nested ifs), `colony_production_tick` + `colony_run_action` (together: the jump table of the second follows the first; `c->planet == orbit_planet` in three comparisons) | match |
| `colcreat.c` | `colonies_free`, `colony_create` (0x2D7D0): the priority column read through a user byte offset `off += sizeof(struct build_entry)` (`xor esi,esi` + `[esi+build_table+9]`) | match |
| `wip/colwip.c` | `colony_find`, `colony_pick_action` | registers |
| `uitip.c`, `uimusic.c` | 0x2FD30–0x2FD7F, 0x2FF80–0x300BF (inside the module of the main loop and menus, 0x2EA30–0x387D0): tooltip reset/erase/timer/free, menu and battle music — 6 functions | match |
| `uitip2.c` | 0x2FD80–0x2FF7F: drawing the tooltip of the widget under the mouse (found by `permute.py`: `tooltip_hover < (char)0`, comparisons with the field first) | match |
| `uilabel.c` | `ui_widget_draw_label` (0x300C0): a label button - the frame filled from x, y reused as the top-left corner, the text centred | match |
| `wip/uiwip.c` | `ui_widget_draw_frame`, `ui_widget_draw`, `ui_widget_set_label`, `ui_widget_highlight` | registers and the order of short temporaries; `ui_widget_draw_frame`: alignment of its `ret` |
| `melee.c`, `wip/meleewip.c` | 0x2EA30–0x2EA9F: ending a battle (match); `game_frame_update` (the frame loop of a battle) is a draft — registers of the player loop and stack slots | match / draft |
| `menu.c`, `wip/menuwip.c` | 0x30910–0x30A0F: drawing the main menu, the category of a player's device (match); `ui_main_menu_setup` is a draft — the original keeps the five tooltip addresses in `ebx`/`ecx`/`esi`/`edi`/`ebp` | match / draft |
| `wip/mloopwip.c` | `game_main_loop` (0x2F910): the HyperMelee battle - LEGEND.INI keys PALETTE, NOMASK, SELECT and the defaults, then rounds (respawn after a pause, launch and link handshakes otherwise) | 2 bytes: one register |
| `wip/uibtnwip.c` | `ui_widget_run_button` (0x303F0): pressing a button of the button table, following the mouse while held | 142 lines: the corners of the edge need their own variables |
| `mmenu.c` | `main_menu_loop` (0x30A10): the main menu - players, ship classes, joysticks through int 15h ah 84h, keys and mouse, the five buttons; the joystick test is written straight into `joy_present[i] &= (... && ... && ...)` (through a local the `and` became 8-bit) | match |
| `wip/plcfgwip.c` | `rng_seed_from_time` (bytes match, the jump tables of the next function follow it), `load_player_configs` (0x2EF20): the PLAYER1/PLAYER2 lines of LEGEND.INI - device (`melee_devices`), keys, joystick calibration, mouse axes, serial port and speed, modem answer/dial | draft (behaviour not checked: reads LEGEND.INI) |
| `mchoice.c` | `melee_player_choice_loop` (0x311F0): the three items of a player's submenu (device, computer skill, link) and which one is chosen; rows from `choice_rows` (0x2FD18); nested `switch (player_category[p])`/`switch (k)`, `set_draw_origin` called without a prototype (int arguments) | match |
| `wip/mmodmwip.c` | `modem_serial_settings_dialog` (0x329E0): moving the highlight between the fields of the modem settings | draft, behaviour equivalent (67%) |
| `wip/mrestwip.c` | `melee_restart_confirm_dialog` (0x330B0): "Restart Game?" with Cancel and OK (only Cancel counted in ui_button_count; Esc chooses OK); matches, but the jump table of `melee_device_setup_dialogs` follows it at 0x33570 (one object): moves to src/ only with that function | match, tied |
| `wip/hmscrwip.c` | `hyper_melee_screen` (0x36E40): the HyperMelee screen - player kinds and their three items (each choice written to LEGEND.INI as PLAYERn=...; the item already chosen opens the device setup), the fleets, fight, quit or restart. The mouse axes are written X, Y but read back Y, X, as in the original | draft (waits for events) |
| `wip/mdevswip.c` | `melee_device_setup_dialogs` (0x335B0): the device setup dialogs - keyboard (key per action, Reset to `default_keys`), joystick (INT 15h AH=84h check, calibration by fire buttons), mouse (Relative/Absolute for thrust and rotation), modem (speed, port, answer/dial number) and cable (port); each writes its LEGEND.INI line. Original quirks kept: joystick arrows compare before the step, Esc on a calibrated stick presses Reset; the answer/dial check is `count-9+modem_mode`; Backspace on an empty dial number writes `modem_number[-1]`; an unknown `serial_baud` leaves the speed index unset | draft, 14434 vs 14368 bytes, same 223 calls (waits for events) |
| `menubar.c`, `wip/menubarwip.c` | 0x30ED0–0x3104F: icon of a player's category, labels of the player buttons (match); `melee_menubar_setup` is a draft — the original keeps 0x259 in `ecx` and the byte constants in `cl`/`ch`/`dl`/`dh` | match / draft |
| `radio.c`, `wip/radiowip.c` | 0x31D40–0x31EE6: radio buttons, clearing the screen, resetting a joystick calibration (match); `melee_draw_circle` is a draft — stack slots of the induction variables | match / draft |
| `joycal.c` | 0x31EF0–0x321BF: the joystick calibration prompt; the readout of the stick position, growing the calibrated range while the stick is not calibrated and mapping the position into the box | match |
| `modemnum.c` | `modem_draw_number_text` (0x321C0): the modem number text; the length of `sub_0707fa` (CRT `strncpy`, declared under its address - under the name `strncpy` wcc386 compiles the caller differently) is `unsigned` | match |
| `setupdrw.c`, `wip/setupwip.c` | 0x32300–0x3282F: the modem number box, key bindings get/set, the list of a player's key bindings (match); the axis labels (`joystick_axis_setup`) are a draft | match / draft |
| `meleemnu.c`, `wip/mmnuwip.c` | 0x316A0–0x316FF: the submenu of a player (match); `melee_menubar_redraw` (the whole HyperMelee menu) is a draft — one `setne` into another register | match / draft |
| `vecangle.c` | 0x41760–0x4185F: `vec_angle_from_xy` - the angle of a vector (a binary search in a table of tangents; returns unsigned short) | match |
| `vecmath.c`, `wip/vecwip.c` | 0x41860–0x418EF: the length of a vector (the bitwise square root is an inlined assembler routine, written as `#pragma aux` bytes) (match); a 16.16 number as text, the integer square root are drafts | match / draft |
| `pit.c`, `joybtn.c`, `keybtn.c`, `wip/inputwip.c` | 0x41A10–0x41FC5: the PIT counter, joystick buttons, the button bits of the keyboard players (match); reading a joystick, joystick/mouse button bits, polling the ships are drafts | match / draft |
| `net.c`, `netlink.c`, `netmsg.c`, `netfcnt.c`, `netready.c`, `wip/netwip.c`, `wip/netmsgwip.c` | 0x41FD0–0x4313D: the HyperMelee link — shared random numbers, swapping the players, handshakes over IPX (64-byte packets passed by value, tags compared with `memcmp`) or a modem/cable (single bytes), messages, fleet counts and order, ready/abort/quit — 24 functions (match); the seed exchange and receiving the fleet counts/order are drafts | match / draft |
| `netfleet.c` | 0x437E0–0x439EF: telling the other side we quit, Esc during a link, clearing a fleet, exchanging the fleets (two static helpers, send and receive, placed after their caller by wcc386: tail calls) — 4 functions | match |
| `wip/netwip2.c` | `net_melee_frame_sync` (0x43140: the remote ship's controls — each frame the buttons and a checksum of the battle are exchanged over IPX or the serial line; a mismatch resyncs, above 3 both ships die) — registers only | draft |
| `system2.c` | 0x28840–0x28AEE: star system table (132): get, flags, planets, reset, distance (`floor(sqrt())`), saving — 10 functions; save chunk records follow in the code object | match |
| `sysmisc.c` | 0x28F10–0x2913F: quest planets, races met, the cost of colonies that join — 13 functions | match |
| `clock.c` | 0x29140–0x2929F: game clock, the GOLB save chunk (field table in the code object) — 9 functions | match |
| `objects.c` | 0x292A0–0x29C2B: the object table (resources, artifacts: flags, capacity, value), research points, RU, the OBJS save chunk, the resource ⇄ object switches — 27 functions | match |
| `artverb.h` | declarations shared by the artifact verb files | — |
| `artverb1.c` | 0x29C30–0x2A93F: verbs of artifacts and devices — `f(mode)`: 0 returns the menu text (or 0), 1 performs the verb (assemble, repair, revive, …) — 45 functions | match |
| `artverb2.c` | 0x2AA60–0x2B52F: the rest of the verbs (jettison, power, larvacide, serum, transporters, effects) — 29 functions | match |
| `sprite.h` | declarations of the picture and sprite module (surface, sprite, picture pack, fade queue) | — |
| `sprite.c` | 0x63880–0x63ED2: graphics start-up and shutdown, picture packs (asset files with an index of 0x14-byte entries, 3 kept open), the palette fade queue, the drawing origin, `sprite_init` — 15 functions | match |
| `wip/sprfree.c` | 0x63EE0–0x63F94: `sprite_free` | 2 bytes: the registers of `i * 0x11` and `frames` in the `else` arm are swapped |
| `sprload.c` | 0x63FA0–0x642AA: free an array of sprites, draw a picture, blit a sprite into another, load a picture into a sprite (compressed or not) — 8 functions | match |
| `wip/sprseq.c` | 0x642B0–0x645B7: `load_sprite_sequence`, `capture_rect`, `clone_sprite` | registers of `count` (10 bytes); order of 4-byte stack slots in the other two |
| `sprdraw.c` | 0x645C0–0x647ED: next frame, bounds, position, `draw_sprite` — 6 functions | match |
| `wip/draw_glyph.c` | 0x68960–0x68EC0: `draw_glyph` | logic complete, same size, 442 of 1376 bytes differ (two stack slots swapped) |
| `choice.c` | 0x55D80–0x5622F: dialog choices — the dialog graph (nodes 0x0000–0x7FFF, lists of answers 0x8000–0xBFFF, computed nodes 0xC000–), their tables, flags, callbacks and links — 22 functions in one file (the `< 0x8000` branch of `choice_text_lookup` lies after `choice_flags_or`, its entry after `choice_get_text`, which falls into it) | match |
| `dlgtree.c` | 0x56230–0x5632F: dialog flags in the saved game (`save/load_chunk_diag`) and the dialog loop `dialog_run_tree` (line → callback → next node; list → answer screen → callback → next) — 3 functions | match |
| `dlgeng.c` | 0x56330–0x56DEF: dialog engine — text mode, palette, starting a race dialog, redraw, portrait, spoken line — 10 functions (`dlgeng.h` shared) | match |
| `dlgclip.c` | 0x57B20–0x57FEF: positions, hit test of the answer list, race/portrait lookups, ending, clips — 20 functions | match |
| `wip/dlglist.c` | `ui_choice_list_screen` (`y2` set in two steps, no `tmp` in the scroll loop) | 32 disassembly lines off: the order of stack slots of one size and a few register choices |
| `wip/dlg04tp.c` | 0x58AE0–0x58B90: `dialog_slot04_topic` | same size, register choice differs |
| `ipx.c`, `ipx2.c`, `ipx3.c`, `ipx4.c` | 0x439F0–0x43DDF, 0x43F80–0x4421F, 0x44650–0x446DF, 0x449D0–0x44A8F: IPX — 18 functions | match |
| `ipxlist.c` | `ipx_listen` (0x43DE0): the ECB address for `r.es`/`r.esi` through the same local `a` as the fragment addresses | match |
| `wip/ipxwip.c` | `ipx_exchange_frames`, `net_melee_process_packets` (matches, shares its epilogue with `net_ipx_handshake`), `net_ipx_handshake` | draft |
| `miso.c` | 0x40480–0x405AF: battle 3D view — the arena grid objects (init, clear), resetting the view — 4 functions | match |
| `wip/misowip.c` | `melee_iso_project` (wrap, rotate by the ship angle, pitch, perspective to the screen), `melee_camera_iso_update` (zoom by the distance between the ships) | registers and stack slots |
| `wip/misowp2.c` | `melee_render_iso_scene` (0x40810): the 3D battle view — the stars at three scales, the objects projected and bubble-sorted by screen row (grid points first), drawn by class (point, line, frame, a red diamond on the edge for a ship off screen); 1922 bytes as the original, 23 differ: the order of 4-byte stack slots, one register | draft |
| `mbanner.c` | 0x40320–0x4047F: `melee_message_banner` (`0x140 - w` written out each time, not kept in a local) | match |
| `mentity.c`, `mentity2.c` | 0x3E7E0–0x3E8CF, 0x3EAB0–0x3EBDF: battle objects — the sprite set of an object (sets of 0x17 bytes), its class and colour, stepping its frame, the queues of ships to announce (16 per side) — 11 functions | match |
| `mentity3.c`, `mentity4.c`, `mentity5.c`, `wip/mentiwp3.c` | 0x3ECB0–0x3ED2F: the crew and energy bars of a player; 0x3E8D0–0x3E91F: `entity_sprite_bottom_offset` (the result through a local); 0x3E920–0x3EAAF: `entity_get_sprite_rect` (`o->f4c && (s = o->f4c)->frames`, edges `f->w + (f->x - 0x140)`); `melee_draw_bar_segments` (two hoisted temporaries in swapped stack slots) is a draft | match / draft |
| `uishade.c`, `uishade2.c`, `uishade3.c` | 0x15170–0x1535F, 0x153D0–0x154DF, 0x15AE0–0x15B9F: interface shading — darkening a screen rectangle by the grey tables, a bevelled frame (lighter right/bottom, darker left/top), greying and tinting a rectangle, a point in a rectangle, text and numbers at a point — 8 functions | match |
| `uishade4.c` | 0x15A50–0x15ADF: `sub_015a50` (greying a rectangle by brightness: the sum in one int, x and y int parameters) | match |
| `wip/uishawip.c` | `sub_015040` (the grey tables for a level), `sub_015360` (the plain grey table) | registers; `draw_circle_tinted` (0x154E0, 1.4 KB) is not written |
| `uievent.c` | 0x15BA0–0x1603F: interface events — a queue of up to 128 timed events sorted by time, posting (mouse position and time filled in, a repeated 0x4000 dropped), reading the keyboard and the mouse into events, a replay source that can take over, waiting for a key — 11 functions (the buttons and the mouse position are one `int[3]`, as the stack slots show) | match |
| `encmelee.c`, `encmele2.c` | 0x14CD0–0x14D7F, 0x14EE0–0x1503F: a battle from an encounter — clearing the HyperMelee rosters, removing the ships lost from the fleets afterwards (a fleet with none left is destroyed), the battle itself (skipped with a sound when battles are off) — 4 functions | match |
| `wip/encmewip.c` | `sub_014d80` (the rosters filled from the two fleets, the scores) | registers and the stack slots of the two parameters |
| `imenu.c` | 0x16040–0x1627F: the game menu (interface mode 6) — confirming the exit, opening and closing it, its buttons: save, load, volume, back to the game, quit — 4 functions | match |
| `iface.c` | 0x14530–0x14AFF: the game's interface — the mode (1 galaxy map, 2 system, 3 orbit, 4 colony, 6 the game menu), modal screens pushed over it, fullscreen, the event dispatch to the mode, starting and stopping the subsystems, the main loop (production every second, fleets every 50/500 ms) — 16 functions | match |
| `ifkeys.c` | `interface_handle_hotkeys` (0x14B00): the keys every mode shares (PrtSc, F1 help, F2 save, F3 load, F4 volume, F5 a race dialog, Esc the menu) and the game speed slider; Esc is a case inside the switch, the point `p` is filled after `clock_get_speed()` | match |
| `mobject.c` | 0x413B0–0x4175F: battle objects — the pool of 768 objects (free list, list of live objects: new, append, insert, free) — and 16.16 vectors with an angle, coordinates of the wrapping arena (0x2710 units) — 18 functions; 0x410A0–0x413AF before it (scaled sprite blit, inverting the play area) is hand-written assembly | match |
| `mupdate.c`, `mupdate2.c` | 0x44AC0–0x44BDF, 0x44DC0–0x44F4F: battle objects — 4 functions | match |
| `mupdate3.c` | 0x44BE0–0x44DBF: the collisions of every pair of battle objects (found by `permute.py`: an unsigned constant `0x50u` and the order of declarations) | match |
| `mlaunch.c`, `wip/mlaunwip.c` | 0x44F50–0x456AB: HyperMelee rounds — `melee_start_round` (match); choosing and launching the next ship, the fleet of a computer player are drafts (register allocation) | match / draft |
| `serial.c` | 0x456B0–0x4605F: serial port COM1–COM4 (UART registers, 1 KB rings, IRQ handler) — 29 functions in one file (`serial_putc` and `serial_write_str` share code with their neighbours); compiled with `-zc`: the port tables are static data in `_TEXT` before the first function | match |
| `modem.c` | 0x46060–0x4672F: modem AT commands, the null-modem role exchange, result codes, the whole serial connection — 9 functions | match |
| `mship.h`, `mship.c`, `mship2.c`, `mship3.c`, `mship4.c`, `wip/mshipwip.c` | 0x46730–0x4796F: ships in battle — crew and energy, damage, the two ships, the ion trail, warping in and out, turning and thrust, weapons, the explosion and death of a ship, spawning a ship, the star field — 16 functions (match); a hit by an object and the explosion pieces are drafts; thrust not written yet | match / draft |
| `mshipai.c`, `mshipai2.c`, `mshipai3.c` | 0x480A0–0x4860F, 0x48AA0–0x48ACF, 0x48C00–0x4965F: computer-controlled ships — what the AI of a ship sees (`ship_ai_scan_targets`, was `melee_read_ship_controls`: 5 target slots — the nearest ship, a crew pod or own object, a threat, a heavy object on a collision course, an ownerless object — then the AI routine at mship+0x43), whether two objects meet within N frames, turning toward an angle, deciding to thrust, steering toward or away from a target (mode 0), choosing the behaviour, the common part of every ship's AI (`struct ai` walked as an array of 8-byte `struct aitgt`), a speed estimate (`n /= d` on a `short`) — 8 functions | match |
| `mshipai4.c` | 0x48AD0–0x48BFF: `ship_ai_weapon_would_hit` (a trial shot from a copy of the ship one step ahead; the loop body under `if (e)`, not `continue`) | match |
| `wip/mshaiwip.c` | `sub_048610` (dodging and attacking, modes 1–2) | registers |
| `mstarfld.c` | `melee_draw_starfield` (0x47970): three layers of 20 stars, a frame of `star_sprite` by zoom; the declaration order (all `short`, slots follow it) found by a hill climb over single moves, `cx` read right after `cy`; 0x47D40 after it (the iso-view starfield) is not written | match |
| `wip/mthrust.c` | `ship_apply_thrust` (0x46950; the original compares the old speed with itself where the new one was meant) | registers and one stack slot |
| `projimp.c`, `projimp2.c`, `projimp3.c`, `projimp4.c`, `wip/projwip.c` | 0x49CC0–0x4A0FF, 0x4A3D0–0x4A3DF, 0x4A410–0x4A41F, 0x49AF0–0x49CBF: weapons — a laser shot, a missile, a homing piece, a crew pod, a ship firing a laser, the crew of a ship by level, a constant, a projectile hitting something (`projectile_impact`: the frame count read twice) (9 functions); the nearest enemy for homing (`sub_049660`, and `sub_0497f0` with a lead) and setting up a ship (`sub_04a3e0`) are drafts | match / draft |
| `projimp5.c` | 0x4A100–0x4A21F: `sub_04a100` (the AI of the ship whose special is a short-range teleport; the last key store is a 5-bit bit-field assignment) | match |
| `wip/projwp2.c` | `sub_04a220` (that special: fade out, a random free spot, fade in) | one store each: the original keeps a read-modify-write on `keys`/`flags` where ours goes through a register, and the reverse |
| `chmmr.c`, `chmmr2.c`, `chmmr3.c`, `chmmr4.c`, `wip/chmmrwip.c` | 0x4A420–0x4AFFF: the Chmmr ship — animation, computer pilot, the zapsats (orbit, shots, death), their launch, turn rate, two constants, the zapsat circling the ship (`sub_04aaa0`: `vec_set_xy` in both branches, `unsigned ax, ay`) (14 functions; the ion spots `sub_04a460` — locals one per line, `long m` — and the laser `sub_04a5e0` are in `chmmr.c`, which starts the module at 0x4A420 with the laser's local `colors[]` initialiser); the tractor beam and the zapsat targeting are drafts | match / draft |
| `w4b900.c`, `w4bc00.c` | 0x4B900–0x4B9BF, 0x4BC00–0x4BD1F: the third ship of the weapons module — the missile (homing when the ship's flag 4 is set), its homing update, the computer pilot, firing the special, set-up, constants (8 functions); the special (shoots at every object that will come within `i`·160 px in `i` ≤ 8 frames) is a draft | match |
| `wip/w4b9wip.c` | `sub_04b9c0` (the special) | instructions and registers match; 4-byte stack slots differ (`s`/`ship` swapped, `prev`/`sx`/`ax` rotated) - declaration order alone gets 20 bytes at best |
| `w4bd20.c`, `w4c050.c`, `w4c5f0.c` | 0x4BD20–0x4BE2F, 0x4C050–0x4C41F, 0x4C5F0–0x4C7AF: the fourth ship of the weapons module — the weapon toggles the shield (sprite set 0x1D/0x1E and the hit handler), the slow mine, the computer pilot, the grab that holds the ship to whatever it caught, the shield that turns a hit from the front into the grab, firing the mine, set-up, constants (10 functions) | match |
| `wip/w4bdwip.c` | `sub_04be30` (the mine fires at the enemy, aiming 10 frames ahead and drawing the debug line), `sub_04c420` (the mine update) | `sub_04be30`: order of the missile field stores and where the squared limit is computed (12 lines); `sub_04c420`: the search loop starts with `mov edx, [ecx+4]; mov eax, edx` instead of loading `eax` (1 instruction) |
| `w4c7b0.c` | 0x4C7B0–0x4CACF: the fifth ship of the weapons module — the missile aimed by simulating a copy of the ship (`t = *o`), the computer pilot, dropping the weapon key while the special is due, the special that turns energy into crew, set-up, constants (7 functions) | match |
| `w4cad0.c`, `w4cc80.c`, `w4d750.c` | 0x4CAD0–0x4CC8F, 0x4D750–0x4D79F: the sixth ship of the weapons module — launching a fighter, the computer pilot, resetting the fighter counter, the crew by the flag, set-up, constant (6 functions) | match |
| `wip/w4cawip.c` | `sub_04cc90` (the fighter: back to the ship, around planets, to the target), `sub_04d1c0` (fighter collisions: bounce by masses, damage, debris), `sub_04d560` (the special: the enemy thrown to a random point at the same distance) | logic complete; registers and stack slots - 40, 45 and 24 differing lines |
| `w4d7a0.c`, `w4da80.c` | 0x4D7A0–0x4D89F, 0x4DA80–0x4DBCF: the seventh ship of the weapons module — the homing blob whose size follows its hit points, the spot it leaves on what it hits, firing the blob, the special that turns energy into up to 4 crew, set-up, constants (7 functions) | match |
| `w4d960.c`, `w502e0.c` | 0x4D960–0x4DA7F, 0x502E0–0x503FF: the computer pilot of the seventh ship and its copy for the fourteenth (found by `permute.py`) | match |
| `wip/w4d7wip.c` | `sub_04d8a0` (the blob hits: leaves a spot sized by its mass) | `sub_04d8a0`: the original keeps the mass in a stack slot (`sub esp, 4`), ours in `edi` (14 lines); `sub_04d960`: registers of one subtraction (10 lines) |
| `w4dbd0.c`, `w4e1f0.c`, `w4e610.c` | 0x4DBD0–0x4DD6F, 0x4E1F0–0x4E38F, 0x4E610–0x4E75F: the eighth ship of the weapons module — the volley (two linked missiles and three blockers), the special that burns crew for thrust and shows a shield, the shield follows the ship, the bolt and missile hit handlers, crew regeneration, set-up, constants (10 functions) | match |
| `wip/w4dbwip.c` | `sub_04dd70` (the computer pilot; its `m == 2` branch is dead in the original: `dist > 24 && dist <= 16`), `sub_04e030` (the bolt between the linked missiles), `sub_04e390` (a hit fires the linked pair at the hitter and drops the blockers) | registers and the order of stores - 32, 22 and 18 differing lines |
| `w4e760.c`, `w4ea20.c` | 0x4E760–0x4E8EF, 0x4EA30–0x4EA6F: the ninth ship of the weapons module — the missile, the computer pilot (special when the weapon is idle and the ship is visible), set-up, constants (5 functions) | match |
| `wip/w4e7wip.c` | `sub_04e8f0` (the cloak: the ship fades through colours 0x24..0x21 to class 4 and back), `sub_04ea20` (empty, the shared `ret` of `sub_04e8f0`) | the colour lives in `bl` in the original, in `al` here (36 lines); the empty function goes with it |
| `w4ea70.c` | 0x4EA70–0x4EE8F: the Human ship of the weapons module — the homing missile that speeds up (`sp < 0x50 ? sp : 0x50`), the point defense lasers, the missile, the computer pilot, firing the defense, set-up, constants (8 functions) | match |
| `w4ee90.c`, `w4f500.c` | 0x4EE90–0x4F40F, 0x4F500–0x4F5DF: the Kohr-Ah ship of the weapons module — the buzzsaw (held while fire is down, then slows, homes in, leaves a ghost), its hit, the fire ring shots and their hit, the computer pilot, the special, set-up, constants (16 functions) | match |
| `wip/w4eewip.c` | `sub_04f410` (the ring of 16 fire shots) | order of the missile field stores (8 lines) |
| `w4f5e0.c`, `w4f9a0.c` | 0x4F760–0x4F82F, 0x4F9A0–0x4FD5F: the K'Tang ship of the weapons module — launching the mine, the computer pilot, the mine update (slows down, bursts near the enemy), firing the mine, the mine ghost, set-up, constants (9 functions) | match |
| `w4f830.c` | `sub_04f830` (0x4F830): the K'Tang mine bursts into 8 shots with its own speed; `int dy, dx` and the order of the field stores | match |
| `wip/w4f5wip.c` | `sub_04f5e0` (four shots from the points `dat_0c3264`) | the address of `out[i]` in `ebp` vs `esi` (6 lines) |
| `w4fe10.c`, `w4fff0.c` | 0x4FE10–0x4FF8F, 0x500F0–0x5011F: the thirteenth ship of the weapons module — the computer pilot, set-up, constants (4 functions) | match |
| `w4ff90.c` | 0x4FF90–0x500EF: `sub_04ff90` (the phase shift: colours 0x18..0x1D, class 3 while it lasts; the flag operations right after the `life` store go through a register), `sub_0500e0` (empty, its shared `ret`) | match |
| `wip/w4fdwip.c` | `sub_04fd60` (the spread shot) | the sum of the random offset and the facing lands in `eax` instead of `edx` (3 bytes) |
| `w50120.c`, `w50400.c` | 0x50120–0x5021F, 0x50400–0x5054F: the fourteenth ship of the weapons module, byte for byte the code of the seventh (`w4d7a0.c`, `w4da80.c`) at other addresses (7 functions) | match |
| `wip/w5012wip.c` | `sub_050220` | a copy of `sub_04d8a0` (`wip/w4d7wip.c`) with the same differences |
| `w50700.c` | 0x50700–0x50A2F: the end of the weapons module — overlap test for placing, the planet, the asteroid rubble, the asteroid spin, a new asteroid (it stores `old.y` twice where `old.x` was meant) (5 functions) | match |
| `wip/w5055wip.c` | `sub_050550` (the planet's gravity; returns 1 when a planet is too close) | the two `char` flags swap stack slots (4 bytes) |
| `w4b420.c` | 0x4B420–0x4B8FF: the second ship of the weapons module — the special missile that takes the ship's speed, the computer pilot (through `t = &a->ship`), an empty callback that is the pilot's shared `ret`, the special missile update (on release the ship jumps to it), firing the special, set-up, constants (8 functions) | match |
| `wip/w4b0wip.c` | `sub_04b000` (the volley of five missiles from points turned with the ship) | logic complete; the temporaries of each pair of missiles land in other registers and slots |
| `w50a30.c`, `w50c60.c`, `w51490.c`, `w51be0.c` | 0x50A30–0x50A6F, 0x50C60–0x50FFF, 0x51490–0x5165F, 0x51BE0–0x51C2F: the first ship of the second weapons module — the shot's hit, the computer pilot, the fading, the boarding pod on board an enemy ship and its hit, an animation, set-up, constants (10 functions) | match |
| `wip/w50c6wip.c` | `sub_051000` (the boarding pod flies to a target), `sub_051660` (the turret object and launching the pods) | registers (0x51000: the three saved bytes of the ship in `dl`/`cx`/`dh` in the original; 0x51660: the ship pointer in `ebp`, the turret on the stack) |
| `w50a70.c` | `sub_050a70` (0x50A70): shots from the turret; `o->next` lives in two registers in the original, so two locals `p = o->next; e = p;` (the state test then goes through a stack slot) | match |
| `wip/w50a3wip.c` | `sub_050b70` (counting the ship's drones), `sub_051b10` (the turret) | registers and spilled temporaries |
| `w51c30.c`, `w521d0.c` | 0x51C30–0x51F7F, 0x521D0–0x5255F: the second ship of the second weapons module — the missile, the mine dropped behind, the computer pilot (fires the mine from a copy of the ship moved one frame, `c = *o`), the homing fragment, the grab and its update, firing the mine, set-up, constants (12 functions) | match |
| `wip/w51c3wip.c` | `sub_051f80` (the missile that bursts into 8 homing fragments near the target) | registers |
| `w52560.c`, `w52690.c`, `w52880.c`, `w52a90.c` | 0x52560–0x5258F, 0x52690–0x5281F, 0x52880–0x528BF, 0x52A90–0x52CAF: the third ship of the second weapons module — the shot animation, the computer pilot, the death that turns the ship into a wandering wreck (swaps its pre/special/weapon handlers), the wreck's flicker, the wreck update (respawn), the special that sings for energy (13 random sounds, never twice in a row), set-up, constants (9 functions) | match |
| `w52820.c` | 0x52820–0x5287F: `sub_052820` (the wreck's marker; `o->flags &= ~0x10` after `s = o->owner`) | match |
| `wip/w5256wip.c` | `sub_052590` (spread of three shots), `sub_0528c0` (the trail of the wreck) | registers; `sub_0528c0`: two stack slots swapped |
| `w52cb0.c`, `w531f0.c` | 0x52CB0–0x5301F, 0x531F0–0x5323F: the fourth ship of the second weapons module — the homing missile that speeds up, its update, the computer pilot, the shield (raised while the special is held, paid with energy), an empty function (the shield's shared `ret`), set-up, constants (8 functions) | match |
| `wip/w52cbwip.c` | `sub_053020` (the shield throws a shot back, turning its speed by 0x80 - with the new x used for y, as in the original) | the original clears flag 0x100 through `al` (`mov al, [+1Dh]; and al, 0FEh`), ours with `and byte ptr [m], 0FEh`; the rest matches |
| `w53240.c`, `w53530.c` | 0x53240–0x532EF, 0x53530–0x5364F: the fifth ship of the second weapons module, the code of the third ship of the first module (`w4b900.c`, `w4bc00.c`) with other constants (8 functions) | match |
| `wip/w5324wip.c` | `sub_0532f0` | a copy of `sub_04b9c0` (`wip/w4b9wip.c`) with a 5-frame look-ahead; the same stack slot difference |
| `w53650.c`, `w53850.c` | 0x53650–0x5398F: the sixth ship of the second weapons module — the homing mine and its launch behind the ship, the computer pilot (`sub_053780`: `ang` declared first puts `o` and `a` in the original registers), the shot, firing the mine, set-up, constants (8 functions) | match |
| `w53990.c`, `w53d00.c` | 0x53990–0x53B8F, 0x53D00–0x53DFF: the seventh ship of the second weapons module — the shot, pulling crew out of a ship (`sub_053a20`), the computer pilot, firing the special, set-up, constants (7 functions) | match |
| `wip/w5399wip.c` | `sub_053b90` (the special: every enemy ship within 300 loses crew by distance) | the side test is `setne`+`and` in the original (19 lines) |
| `w53e00.c`, `w545c0.c` | 0x53E00–0x53E8F, 0x545C0–0x5478F: the eighth ship of the second weapons module — the shot, the computer pilot, firing the drones, set-up, constants (6 functions) | match |
| `w541c0.c` | `sub_0541c0`, `sub_054310` (0x541C0): the drone is hit (bounces off a heavy object), the bounced drone is hit or brought back; `o->flags |= 0x90` written in each of the three branches (the compiler merges the tails) | match |
| `w53e90.c` | 0x53E90–0x53F5F: `sub_053e90` (a drone fires its laser; the angle is the `facing` field of the laser itself) | match |
| `wip/w53e0wip.c` | `sub_053f60` (the drone flies around the ship or the target), `sub_0543c0` (launching one or two drones) | registers (`bl`/`dl` for the flag byte, the angle kept on the stack in the original; 0x53F60: the target pointer kept in a register until the second call; 0x543C0: the start angle kept on the stack) |
| `w54ab0.c` | 0x54AB0–0x54C7F: the ninth ship of the second weapons module — the shield's hit (adds the shot's mass to the absorbed energy), the shield (paid with energy, glows through colours 0x78..0x7E and 0x2A..0x2D), set-up, constants (5 functions) | match |
| `wip/w5479wip.c` | `sub_054790` (six shots in mirrored pairs from three points, a `switch` on the pair), `sub_054960` (the computer pilot) | `sub_054790`: registers of the offsets and the order of the missile stores; `sub_054960`: the two spilled parameters swap slots |
| `w54c80.c`, `w54d80.c` | 0x54C80–0x54CCF, 0x54D80–0x5512F: the tenth ship of the second weapons module — the homing mine update, dropping the mine, the laser (its angle is the field `l.facing`), the computer pilot, firing the mine, the jump next to the target (the ship's `pre`), set-up, constants (9 functions) | match |
| `w54cd0.c` | 0x54CD0–0x54D7F: `sub_054cd0` (the mine hits a ship: it turns slower; f1d stored in each branch, `s->f1e--` on its own) | match |
| `w55130.c`, `w556c0.c` | 0x55130–0x554BF, 0x556C0–0x5577F: the eleventh ship of the second weapons module — the shot that rides on the ship and its hit, dropping the web, the computer pilot, the web's animation (drags what it caught), firing the web, the web's release, set-up, constants (13 functions) | match |
| `wip/w5513wip.c` | `sub_0554c0` (the web catches a ship or a shot: turns it by a random angle and scales its speed; a 64-bit `idiv` as the pragma `div64`) | the order of the two loads of the `idiv` and the hoisted `1` for `play_sfx` (9 lines) |
| `w55780.c` | 0x55780–0x55D7F: the twelfth ship of the second weapons module — two shots side by side (their offset from `m.facing`), the grabbing mine dropped behind, the computer pilot, the grab (it reverses the turning of the caught ship), the mine's hit, firing the mine, set-up, constants; a variant of the second ship (`w51c30.c`, `w521d0.c`) (10 functions) | match |
| `upanel.c`, `upanel2.c` | 0x16280–0x1632F, 0x16A20–0x16B8F: Interface panels and audio options — 4 functions | match |
| `wip/upanwip.c` | `ui_draw_slider` (matches; waits for `ui_volume_control`, whose jump table follows it at 0x163F0) | draft |
| `wip/uivolwip.c` | `draw_circle_tinted` (0x154E0: midpoint circle; mode 2 first adds `add` to the colour of the pixels inside, each row once — the fuel range on the galaxy map; registers and the stack slots of the cx±x / cy±y copies), `ui_volume_control` (0x16400: the Volume Control panel — music, sound, voice on/off and sliders, dialog text, two buttons; Esc and the last row restore the starting values; only registers differ) | draft |
| `queue.c` | 0x10010–0x1022F: Event queue — 6 functions | match |
| `story.c` | 0x10320–0x10CFF: story events (callbacks of the event queue, fleet handlers of the plot) — 25 functions | match |
| `story2.c` | 0x10D00–0x1126F: story events — 16 functions | match |
| `queue2.c` | 0x10230–0x1030F: `save_chunk_queu`, `load_chunk_queu` (`unsigned i`: the label after `x ? a : 0` is then padded to 16 bytes as in the original) | match |
| `story3.c`, `story4.c` | 0x11270–0x1188F, 0x118F0–0x11B7F: Story events — 22 functions | match |
| `story8.c` | 0x11890–0x118EF: `sub_011890` (only the dialog depends on the race flag test; the flag and the rates are set always) | match |
| `story5.c`, `story6.c` | 0x11B80–0x11F7F, 0x11FF0–0x1231F: Story events — 22 functions | match |
| `story7.c` | 0x12320–0x12D3F: story events — 35 functions | match |
| `gamemain.c` | 0x12D40–0x12E97: `main` — start, the logo and credits screens, the opening movie, the main menu | match |
| `mainpath.c` | 0x12EA0–0x1304F: game start-up — paths and options from the ini file, random seed, audio, graphics, mouse, text; the autorun demo file — 4 functions | match |
| `wip/storywp2.c` | `sub_011f80` (`mov edx,0xCFD` before the call of `colony_get_race`, the original after it), `sub_011fb0` (the bytes match; the initial value of its local array is `story_local_inits` at 0x10310, the start of the story module: needs the whole module in one file or an `extern` copy, as `melee_menubar_setup`) | draft |
| `gwfile.c` | 0x13050–0x1355F: Reading and writing through DOS handles, the text database — 5 functions | match |
| `wip/gwfilwip.c` | `text_decompress` (the Huffman decoder; the structure matches, registers differ: the original keeps the file handle in `ebp` and the length in memory, ours the reverse), `text_get` (0x136C0: a text id 0xF0ffffnn through the cache of decompressed texts; the logic is written, register and block layout differ in the cache lookup and the two returns) | draft |
| `msgshow.c` | 0x13A90–0x13DE2: movies with a message and its voice — the speed of the machine, a movie up to a frame with a sound, the music faded around it; the module starts with the initial value of the local table of `show_message_by_id` (0x13A90, `msg_voice_table` in names.csv) — 5 functions | match |
| `uihelp.c`, `uihelp2.c` | 0x16B90–0x16BDF, 0x16EE0–0x1716A: help screens (F1) — a page list of 0x16-byte records (picture, framed text with title and arrow, pause, prompt) played over the saved screen — 4 functions | match |
| `uihelp3.c` | `ui_draw_help_frame` (0x16BE0): the framed text of a help page and its arrow; the arrow locals declared inside `if (p->flags & 0xF000) {` (order `t, ay, ax, my, mx`) - inner-block locals enter the temps list first and fix the slots | match |
| `halfspr.c` | 0x13DF0–0x13FAF: the next frame of a sprite drawn at half size; fading one colour in from black — 2 functions | match |
| `wip/halfswip.c` | `palette_set_black` (blacking a colour out: matches, but the jump table of `sub_013ff0` follows it at 0x13FD4), `sub_013ff0` (the credits: 0x110 records of pictures in the corners, titles and lines faded in; all but one load match - the original indexes the records by a byte offset, ours through a pointer) | draft |
| `galmap.c`, `galmap2.c`, `galmap3.c`, `galmap4.c` | 0x1F170–0x1F52F, 0x1F630–0x1F6AF, 0x1F7B0–0x1F81F, 0x1F940–0x1FA7F: Galaxy map — 14 functions | match |
| `galload.c` | 0x1EF80–0x1F16F: `galaxy_map_load_icons` (`dat_0b2f30 = -1` stored before `dat_0e1558 = 0`) | match |
| `galfuel.c` | 0x1F530–0x1F5DF: `galaxy_star_fuel_color` (the x difference in a local, the y one written twice inside `sqrt`) | match |
| `wip/galmawip.c` | `galaxy_draw_target_marker`, `galaxy_draw_route_line`, `galaxy_project_stars` (the logic is written; registers, load order and the scaling of an index differ) | draft |
| `galicons.c`, `galicon2.c` | 0x1FA80–0x1FF0F, 0x1FFD0–0x2000F: galaxy map — the icons beside a star (colonies, ships, artifact) and their height — 6 functions | match |
| `wip/galicwip.c` | `galaxy_draw_fuel_icons` (the colour byte of the first case gets another register) | draft |
| `galinfo.c`, `galinfo2.c` | 0x20010–0x201AF, 0x20500–0x206CF: galaxy map — what is known of a star, the labels of the stars (nearest first or by distance) — 2 functions | match |
| `wip/galinwip.c` | `galaxy_draw_star_info` (the label box of a star; logic written, the row count and register use differ) | draft |
| `galdraw.c` | 0x20A00–0x20A8F: galaxy map — `galaxy_map_update` (every frame: the route under the mouse, the map turning) | match |
| `wip/galdrwip.c` | `galaxy_map_redraw` (logic written; registers and the scaling of the star index differ) | draft |
| `wip/galevwip.c` | `galaxy_map_filter_key` (matches, but the jump table of `galaxy_map_handle_event` follows it at 0x20B8C), `galaxy_map_handle_event` (the event switch matches, with cases 0x10 and 0x20 that do nothing; the order of the switch blocks and the registers of the star under the mouse differ) | draft |
| `sysview.c`, `sysview2.c` | 0x20FF0–0x210AF, 0x21130–0x2152F: the view of a star system — laying the ships of the fleet out in the 6×5 grid of the fleet window, the sprites of planets and ships, the frames of the turning planet, opening and closing the view — 6 functions | match |
| `wip/sysviwip.c` | `system_view_build_planet_list` (the planet pointer and the new count swap registers) | draft |
| `svgrid.c`, `svgrid2.c` | 0x21620–0x2168F, 0x21740–0x2184F: the fleet window of the system view — finding a row for a column of ships, clearing the grid and the selection — 4 functions | match |
| `wip/svgriwip.c` | `fleet_build_race_columns`, `fleet_grid_find_slot` (registers of the loop counters) | draft |
| `svpick.c`, `svpick2.c` | 0x219E0–0x21C3F, 0x21E00–0x2244F: the system view — the mouse buttons pressed and released, the drag rectangle (`system_view_marquee`), the engine sound of the player's fleet, a click in the view (a planet on screen, a fleet or planet on the radar, the cells of the fleet window; orbit or destination), drawing the fleet window (icons, crew, selection) — 7 functions | match |
| `svsplit.c` | 0x21850–0x219DF: `fleet_split_by_selection` — a new fleet with the selected ships; for fleet 0 with the flagship selected the unselected ships leave instead (`unsigned n` and `s` declared between `r` and `j` put two compiler copies of the inner loop end into the original stack slots) | match |
| `svradpl.c` | `system_view_pick_radar_planet` (0x21D60): both `abs()` into locals `dx`, `dy` before the compares | match |
| `wip/svpicwip.c` | `system_view_pick_planet`, `system_view_pick_radar_fleet` (the planet or radar mark under the mouse; registers and the order of loads) | draft |
| `svdraw.c`, `svdraw2.c`, `svdraw3.c`, `svdraw4.c`, `svdraw5.c`, `svdraw6.c` | 0x22640–0x2269F, 0x226D0–0x22A2F (with `system_view_draw_planet_tooltip`: moon/planet, colony %, dig site or anomaly, resources, temperature, gases), 0x22A30–0x22C3F, 0x22DA0–0x22E3F, 0x22F70–0x22FBF, 0x23390–0x233AF: the system view — background, planets (the one in orbit turning), corner marks, fleets on the radar, the planet under the mouse — 9 functions | match |
| `svdraw7.c` | 0x233B0–0x234AF: the horizontal and vertical dashed lines (`gui_draw_dash_h` found by `permute.py`: the toggle after `a = b`; `gui_draw_dash_v` the same) | match |
| `svbox.c` | 0x226A0–0x226CF: `planet_screen_box` (fields written x1, y1, x2, y2; the compiler orders the stores) | match |
| `wip/svdrawip.c` | `draw_window_separator` (instruction scheduling, parameter slots) | draft |
| `svradar.c`, `svradar2.c` | 0x22C40–0x22D9F, 0x230B0–0x23387: the system view — a fleet on the radar, redrawing all or what changed, the events of the view (with an empty case 0x20; the panel buttons set a mode through a variable) — 4 functions | match |
| `wip/svradwip.c` | `system_view_draw_radar` (the two loop counters swap registers) | draft |
| `wip/svlabwip.c` | `system_view_draw_planet_labels` (the leader lines and names of the planets; logic written, about 45 lines differ) | draft |
| `widget1.c`, `widget12.c`, `widget13.c` | 0x25080–0x2510F, 0x252D0–0x2539F, 0x25250–0x252B5: GUI widgets of kind 1 (buttons with a picture) — a stack of up to 16 records: reset, add, remove, flags, drawing — 8 functions | match |
| `widget11.c` | 0x25110–0x2524F: `widget1_add_one` (the count bumped as `ui_menu2_count++`, not `= n + 1`; the frame count clamped through a local, `if (frames < 1) f = 1; else f = frames;`) | match |
| `wip/widg1wip.c` | `widget1_ptr` (0x252B6: not a function — the `pop edx; ret` tail of `widget1_ptr_checked`, placed after `widget1_remove_last` without alignment) | draft |
| `widget2.c`, `widget22.c`, `widget23.c` | 0x25A50–0x25AEF, 0x25C70–0x25D3F, 0x25BF0–0x25C55: GUI widgets of kind 2 (hot rectangles with a picture and a tip) — a stack of up to 100 records — 8 functions | match |
| `widget21.c` | 0x25AF0–0x25BEF: `widget2_add_one` (the count bumped as `dat_0b3348++` after the bound checks; with `= n + 1` the record address is `mov`+`add`) | match |
| `widget3.c`, `widget32.c`, `widget33.c` | 0x261A0–0x2623F, 0x263D0–0x2646F, 0x26310–0x2636F: GUI widgets of kind 3 (scroll bars) — a stack of up to 20 records — 8 functions | match |
| `widget31.c` | 0x26240–0x2630F: `widget3_add_one` (as `widget2_add_one`) | match |
| `widget4.c`, `widget42.c`, `widget43.c` | 0x26D90–0x26E4F, 0x26FD0–0x2706F, 0x26F00–0x26F5F: GUI widgets of kind 4 (bars) — a stack of up to 100 records — 8 functions | match |
| `widget41.c` | 0x26E50–0x26EFF: `widget4_add_one` (as `widget2_add_one`) | match |
| `widget5.c`, `widget52.c`, `widget53.c` | 0x27430–0x274CF, 0x27620–0x2770F, 0x275B0–0x2760D: GUI widgets of kind 5 (text labels) — a stack of up to 100 records, the value of one — 9 functions | match |
| `widget55.c` | 0x274D0–0x275AF: adding one label (`widget5_add_one`, found by `permute.py`: the count stored in two steps, `n` then `+= 1`) | match |
| `wip/widg5wip.c` | `widget5_ptr` (not a function: the tail of `widget5_ptr_checked`, as `widget1_ptr`) | draft |
| `widget6.c`, `widget62.c`, `widget63.c` | 0x27A90–0x27AFF, 0x27C40–0x27CDF, 0x27BD0–0x27C27: GUI widget of kind 6 (the clock) — one record — 6 functions | match |
| `widget61.c` | 0x27B00–0x27BCF: `widget6_add_one` (as `widget2_add_one`) | match |
| `wip/widg6wip.c` | `widget6_ptr` (the bytes match; it follows `widget6_remove_last` without alignment: as a file of its own the full build is 16 bytes short, appended to `widget63.c` it gets aligned) | draft |
| `gui.c` | 0x234B0–0x2362F: the GUI engine — the event dispatch (the topmost group first, then the widgets of every kind; a release posted as 0x2000), init, drawing every kind of widget — 4 functions | match |
| `guigrp.c` | 0x23850–0x23917: the GUI engine — forgetting the widget under the mouse, shutting down, removing widgets of kind 6 and the groups (functions that end by calling the next one fall through into it) — 7 functions | match |
| `wip/guiwip.c` | `gui_draw_deferred` (matches, but the jump table of `gui_draw_tooltip` follows it), `gui_draw_tooltip` (the tip of the widget under the mouse; registers of the record offset and of the box corners differ) | draft |
| `wset1.c` | 0x24260–0x2437F: GUI widgets of kind 1 — setters and getters by index and by index in a group (the group variant falls through into the plain one) — 8 functions | match |
| `wset1b.c` | 0x24380–0x2440F: `widget1_set_picture_group` (falls through into the next), `widget1_set_picture` (the flag test kept in a local `char` first: the record offset is then a `lea` into `ecx`) | match |
| `wset2.c`, `wset3*.c`, `wset4*.c`, `wset5.c`, `wset6.c` (`wset3.h`, `wset4.h`) | 0x24450–0x2502F: the setters and getters of the widgets of kinds 2–6 by index and by index in a group (the group variant falls through into the plain one): picture and tip, slider range/minimum/value/maximum/label, bar minimum/value/maximum/colours, label text/colours, flags of every kind — 50 functions, almost all missed by Ghidra. Not in C: the setters that jump into the shared tails after `widgetN_remove_last` (slider and bar minimum, value, maximum) and the `*_ptr_checked` functions with their group variants | match |
| `savedlg.h`, `savedlg.c`, `savedlg2.c`, `savedlg3.c`, `savedlg4.c` | 0x17170–0x171AF, 0x173A0–0x1742F, 0x175C0–0x1769F, 0x17C30–0x17F5F: save and load dialogs — a centred line, the save file names (`NNN.SAV`), the dialog title and the screen under a list saved and restored, freeing the list of save files, whether any exists, the save and load game menus (a file starts with a 0x50-byte header holding its name; a new save is named by the game clock), the header chunk — 12 functions | match |
| `wip/savdlwip.c` | `ui_confirm_yes_no` (esi/edi swapped; the original keeps both parameters on the stack), `enum_save_files` (the order of 4-byte stack slots), `ui_select_from_list` (the original keeps the selection in `ebp` and a copy of the row index on the stack), `ui_input_name_dialog` (two stack slots) | draft |
| `savegame.c` | 0x17F60–0x182EF: saving and loading the game into a file or a memory block (`sub_017f60` sizes the game with a first pass, allocates the block and saves again without resetting the position), the chunks GOLB … FLEE and the magic number `0x42861537` — 8 functions | match |
| `colview.h`, `colview.c`, `colview2.c` | 0x184E0–0x186EF, 0x18950–0x191FF: the colony view (interface mode 4) — the counters, the numbers of the seven priority sliders, redrawing the view, the bars and pictures, the facility icons by race kind and level, selecting the facility being built, opening and closing — 11 functions | match |
| `wip/colvwip.c` | `colony_view_handle_event` (0x18310, its jump table starts the module at 0x182F0: the original reloads `colony_view_colony` at every use where ours keeps the stored value in `edx`; with an empty `case 1` the compare tree matches), `colony_draw_efficiency_panel` (the register that loads `cursor_w`), `colony_draw_object_counts` (`y2 - 1` kept on the stack, the object id loaded as a byte and sign-extended) | draft |
| `orbit.c` | 0x19210–0x1942F (the module starts at 0x19200 with an `int` in `_TEXT`, `orbit_code_static`): entering the orbit of a planet (RU, research and stored objects collected), the crew slots highlighted one after another — 7 functions | match |
| `orbview.h`, `orbview.c`, `orbcargo.c`, `orbtrans.c`, `orbitdlg.h` | 0x1B340–0x1B48F, 0x1C230–0x1C29F, 0x1C3D0–0x1C3EF: the orbit view — redraw, open and close, the cargo scroll bar, closing a transfer dialog — 7 functions | match |
| `orbscrl.c` | `orbit_view_scroll_cargo`, `orbit_view_refresh_crew_items` (0x1BB70): one `short o` for all three loops, `do ... while (++n < 17)`, each branch with its own three calls | match |
| `wip/orbviwip.c`, `wip/orbtrwip.c` | the widgets and lists of the orbit view (cargo, crew and ship slots, the colony and dig site markers), the RU and crew transfer dialogs | draft |
| `orbdlg2.c`, `orbdlg3.c` | 0x1CA50–0x1CA8F, 0x1CE60–0x1CF3F: the orbit view — a click on the transfer buttons (the close button gets the point too), a click on a crew slot (crew transfer, or with a marker on the surface a new dig site or colony) — 2 functions | match |
| `orbdig.c` | `orbit_open_create_dig` (0x1D1B0): the index through an int local, the element through a char local (`i = e->n - 0x11; id = orbit_crew_items[i];`) | match |
| `wip/orbdlgwp.c` | `orbit_open_ship_crew` (0x1D8C0) | draft |
| `orbupg.c` | 0x1C740–0x1CA4F: the starbase upgrades dialog — the ships in the slots the starbase can upgrade, up to 10 rows (icon, status, cost; unaffordable when the cost is not below the RUs) with a scroll bar beyond | match |
| `wip/orbopwip.c` | `orbit_object_menu` (0x1CA90, the pop-up menu of the up to 4 verbs of a cargo object), `orbit_open_create_colony` (0x1CF40), `orbit_open_crew_transfer_race` (0x1D310), `orbit_open_site_transfer` (0x1DA50, the crew/RU dialog of the colony or the dig site) — same sizes as the original (706 vs 720 for the last: the original converts the race twice), registers and stack slots differ | draft |
| `wip/orbevwip.c` | `orbit_drag_clear` (0x19430, matches; its next bytes are the jump table of the handler, so it moves to src/ only with it) and `orbit_view_handle_event` (0x194D0, 7683 vs 7792 bytes: same calls, branches and jump tables; registers and stack slots differ) — mouse moves (suitability), clicks on the surface (colony / dig site marker), the 0x4000 refresh codes, the widget events of the orbit dialogs | draft |
| `orbdraw.h`, `orbdraw.c`, `orbdraw2.c`, `orbicon.c` | 0x1DED0–0x1DFDF, 0x1E140–0x1E1DF, 0x1E610–0x1E68F: the planet surface (plasma map with a 13x25 grid, or a picture), the panel, the tooltip, the overlay, the number on a slot — 8 functions | match |
| `orbsuit.c` | `orbit_update_suitability` (0x1DD20): the suitability bars of the item under the mouse; area test first, the global on the left in `orbit_suit_point.x != p.x`, `signed char id` | match |
| `orbdig2.c` | `orbit_draw_colony_dig` (0x1DFE0): the x of the number in separate statements (`x2--; x2 -= text_width(buf);`) | match |
| `orbships.c` | 0x1E3C0–0x1E60F: `orbit_draw_ship_counters` (`y = y2 - cursor_h` in an inner block before `set_color`), `race_colony_icon`, `race_digsite_icon` (their jump tables sit at the end of the function before each) | match |
| `wip/orbdrwip.c` | `orbit_draw_resource_counters` (`yb` kept on the stack before `set_color`) | draft |
| `plasma.h`, `plasma.c`, `plasma2.c`, `plasma3.c` | 0x1E690–0x1E6DF, 0x1E870–0x1E8FF, 0x1EDF0–0x1EF7F: the planet surface height map — alloc/free, the temperature at a point, the four random corners (stored through a macro without parentheses: `MAP(x, y2 - 1)` is `map[x + y2 - 0x280]`) — 4 functions | match |
| `plaspal.c` | `plasma_map_build_palette` (0x1E6E0): `i * (span * 8)` - the induction step is computed first | match |
| `wip/plaswip.c` | `plasma_map_generate` (the diamond-square step, rewritten from the asm: slots of the parameters and neighbour temporaries left) | draft |
| `mfleet.h`, `mfleet.c`, `mfleet2.c`, `mfleet3.c`, `mfleet4.c` | 0x387D0, 0x38C70–0x38E7F, 0x392F0–0x3939F, 0x3A180–0x3A27F: the fleet editor of HyperMelee — the side being edited, flashing a slot, redrawing the slots, the scores, adding a ship, redrawing the screen — 6 functions | match |
| `fcathov.c`, `fcatrows.c`, `fslotnr.c` | `fleet_catalogue_draw_hover_row` (0x389C0), `fleet_catalogue_draw_rows` (0x393A0), `fleet_slot_find_nearest` (0x3A000, returns `short`; its callers had no prototype); `set_draw_origin` called without a prototype | match |
| `mfltio.c` | `fleet_load_file`, `fleet_save_file` (0x387E0): the fleet file of a side; `fleet_save_file` is `void` (eax keeps the result of `close_handle`), loops over `melee_player[side] + 1 + i` | match |
| `wip/mfltwip.c` | the catalogue row labels, drawing a slot | draft |
| `wip/mfgrbwip.c` | `fleet_ship_slot_grab` (0x38E80): taking a ship from a fleet slot (with a given slot the score loses the cost of class 10 and the roster is indexed by the class - both as in the original) | draft (waits for the timer) |
| `wip/mfscrwip.c` | `fleet_catalogue_scroll` (0x39510): scrolling the ship catalogue by n pixels and drawing the rows that come in | draft, behaviour equivalent (52%) |
| `wip/mfnavwip.c` | `melee_fleet_list_navigate` (0x39A50): the catalogue scrolling while its arrow is held, speeding up, then slowing to a row boundary | draft (waits for the timer) |
| `wip/mshslwip.c` | `melee_ship_select_screen` (0x3BDA0): choosing the next ship from the fleet slots - mouse, cursor keys over the slots (diagonals jump across), the button; or at once (computer, the game's computer, the remote player). Refilling the slots writes the slot numbers, not the classes (as in the original) | draft (waits for events) |
| `wip/mfsetwip.c` | `melee_fleet_setup_screen` (0x3A280): the fleet editor - catalogue rows and arrows, Save/Load/Reset/Done, score bars; adding by a click on a row, removing by a click in the fleet, scrolling while the mouse rests on an arrow, the cursor keys over rows, buttons and slots. The keys L and S choose Save and Load the other way round, as in the original | draft (waits for events) |
| `mfltdlg.c` | 0x3CE70–0x3D131: HyperMelee fleet files — loading the fleets of both sides from the first two files of `FLEET`, whether that directory holds any file, the save and load fleet dialogs (the save and load game dialogs of `savedlg4.c` with a 32-byte fleet name), the fleet name chunk of a fleet file — 6 functions | match |
| `mcollide.c` | 0x3D890–0x3DAEF: `melee_collision_response` — the bounce of two battle objects (speed from the difference of velocities, shares by mass; `short` masses and an `unsigned short` speed, found by `permute.py`) | match |
| `wip/mcollwip.c` | `melee_check_collision` (0x3D140): swept sprite boxes, then the pixel test in sixths of a frame or the ray cut by the box in quarters | 80 lines: the registers of the swept box of `b`, three stack slots |
| `guigrp.h`, `guigrp2.c`, `guigrp3.c` | 0x23B60–0x23C8F, 0x23E10–0x23F5F: the GUI engine — the events of the topmost group (returns the low byte of the group count: handled while any group is open), closing the topmost group (the screen restored, its widgets removed), a group by index, its flags, redrawing the topmost group — 5 functions (three of them missed by Ghidra) | match |
| `guigrp5.c` | 0x23C90–0x23E0F: `gui_group_set_title`, `gui_group_array_base`, `gui_group_array_count` (`case 5` written like cases 1-4, `n = X - base` in each: the compiler merges the tails) | match |
| `widget44.c`, `widget54.c` | 0x27070–0x2710F, 0x27710–0x277AF: the mouse over a bar or a label (the hovered widget and since when; the same code with the kinds 4 and 5) — 2 functions | match |
| `w4fpos.c` | `widget4_fill_pos` (0x27110): `m = min; if (m >= max) pos = x1; else pos = x1 + (x2 - x1) * (value - m) / (max - m);` | match |
| `wip/widg44wp.c` | the drawing of a bar (stripes of 3 pixels), the bar under a point | draft |
| `widget25.c`, `widget64.c` | 0x26010–0x2619F, 0x27CE0–0x27FDF: drawing a widget of kind 2 (its picture or black, a white or grey frame) and its hit test, the clock widget — the mouse over it and a click, the date "Day %d, %03d:%02d", drawing it, its hit test (borders included, skipped by flag 2) — 6 functions | match |
| `guigrp4.c`, `widget15.c`, `widget36.c`, `widget56.c` | 0x241F0–0x2425F, 0x25990–0x25A4F, 0x26D10–0x26D8F, 0x27A00–0x27A8F: the hit tests of the topmost group and of the widgets of kinds 1, 3, 5 (from the first widget of the topmost group: the start in its own local, then `for (n = start; n < count; n++)`) | match |
| `wip/guiwip2.c` | `gui_group_push` (123 bytes: the order of loads in the four `+= p.x/p.y`), `gui_group_draw` (the argument gets the first stack slot here, the original puts x1 there), and seven setters that cannot match in a file of their own: their success branches jump into tails inside other functions of the module (`widget2_ptr_checked` → 0x25C56, `slider_set_value`/`slider_set_max`/`slider_ptr` → after `widget3_ptr` 0x26370–0x263CE, `bar_set_value` → 0x26F60–0x26FCB) | draft |
| `wip/widgwip2.c` | `widget1_draw_one` (a button: the 1-pixel strips right and below are saved and restored so a pressed button leaves no trace; one instruction and stack slots differ), `widget3_draw_one` (a scroll bar or a filled gauge; stack slots and registers) | draft |
| `wip/widg55wp.c` | `widget5_draw_one` (a label: the text or a number through its pointer, left/centred/right; one temporary in another register) | draft |
| `widget24.c`, `widget34.c` | 0x25D40–0x2600F, 0x26470–0x2664F: the events of widgets of kind 2 (pressing, the release posted as an event 0x2000 at the centre of the widget) and of sliders (dragging the thumb, an event 0x2000 on every move) — 2 functions | match |
| `wip/widg14wp.c` | `widget1_handle_event` (a button: pressed while the mouse stays on it, the release turns its frame) | draft |
| `sprset.h`, `sprset.c`, `sprset2.c`, `sprset3.c` | 0x3DFA0–0x3E0CF, 0x3E380–0x3E7DF: battle sprites and the radar — the planet of the background picked at random, world coordinates on the radar (the arena wraps at 0x2710 units), freeing and loading the frames of a sprite set (the loading found by `permute.py`: only the order of declarations), freeing the sets no object uses, freeing all, preloading a list — 8 functions | match |
| `mworld.c` | a filled rectangle and a line of world coordinates on the radar (`melee_draw_world_rect` 0x3E0D0 missed by Ghidra, `melee_draw_world_line`); screen ends are `int`, cut to short only at the calls | match |
| `mscene.c`, `mscene2.c` | 0x3EF00–0x3EFFF, 0x3F6F0–0x3F76F: the battle scene — redrawing the play area, a time in milliseconds as hh:mm:ss.t (missed by Ghidra), forcing a frame when an object is due one, the "GAME PAUSED!" banner — 4 functions | match |
| `mframe.c` | 0x3FBE0–0x3FE03: `melee_frame_step` — one frame of a battle: controls, hot keys, the top bar when a queue changed, the scene (flat or 3D), waiting for the 40 ms frame time (a late frame is skipped once), the changed rows in mode 5 (two calls of `present_screen_cursor`, merged by the compiler) | match |
| `mpixhit.c` | 0x400A0–0x4031F: `melee_ray_hit_test` — a ray walked over a sprite with Bresenham's steps to the first opaque pixel (16.16 world units, 0x5D63 to pixels, 0x2BDC1 back) | match |
| `wip/mpixwip.c` | `melee_sprites_overlap` (0x3FE10): the pixels of two sprites in their common box | 4 bytes: two registers of the inner loop |
| `mhotkey.c` | `melee_hotkey_handler` (0x3F770): Esc, `\`, F4 Lightning Mode, F5–F8 the view, Alt-F1/F2, Alt-F9/F10 restart with a fresh ship, pause, screenshot; in F6 the redraw is inside the `if` block (the tail is then not cloned to the jump) | match |
| `wip/mcamewip.c` | `melee_camera_center_on_ships` (0x3F000): the middle of the two ships, across the edge of the arena when nearer | 17 lines: registers |
| `wip/mhudwip.c` | `melee_draw_hud_ships` (0x3ED30): the top bar — the ships, their boxes, the queues | 112 lines: registers and stack slots |
| `mrescale.c` | 0x3DD10–0x3DF9B: `melee_rescale_sprite_set` — every frame of a sprite set and its mask redrawn at a scale and centred on (320, 240) (the mask by the frame's size, as in the original); the frame count in a local `int`, so the loop walks by offsets | match |
| `mscale.c` | `sprite_scale_blit` (0x3DAF0): nearest-neighbour scaling with Bresenham's steps and clipping (far corner `x2 = x + dst->w - 1`, the counter `x2 - x`) | match |
| `wip/mrendwip.c` | `melee_render_2d_scene` (0x3F190): the range and zoom from the distance of the ships, stars, then each object by class (pixel, line, scaled sprite, box) | 33 lines: a byte compare, registers of the 2x2 lines |
| `mloop.c` | 0x2F910–0x2FCFF: `game_main_loop` — a HyperMelee battle, round after round (side passed as `k ? 2 : 1`: fewer temporaries move a register far below) | match |
| `mmenubar.c` | 0x31700–0x31B0F: `melee_menubar_redraw` (`enabled ? 0 : -1` gives xor/setne/dec; declarations ordered by trying all 720 orders) | match |
| `mcamera.c` | 0x3F000–0x3F18F: `melee_camera_center_on_ships` (the wrap-around choice as if/else with a call in each branch) | match |
| `misocam.c` | 0x40FA0–0x4109F: `melee_camera_iso_update` (rewritten from the assembly; magnitudes stored back into x/y) | match |
| `shiphit.c` | 0x471F0–0x4726F: `ship_on_hit` (the flags read into an `unsigned short` local first) | match |
| `coleff.c` | 0x186F0–0x1886F: `colony_draw_efficiency_panel` (an unused label as a basic-block boundary stops the scheduler hoisting two moves above a call; W118) | match |
| `colpick.c` | 0x2E870–0x2E97F: `colony_pick_action` | match |
| `orbvbld.c` | 0x1B490–0x1B8CF: `orbit_view_build_widgets` (one index `j` with several definitions is no induction variable) | match |
| `orbcrew.c` | 0x1E2C0–0x1E3BF: `orbit_draw_crew_counters` | match |
| `battauto.c` | 0x2CC00–0x2CD9F: `battle_autoresolve` (the matrix cell as `unsigned char`) | match |
| `fltcols.c`, `fltslot.c` | 0x21530–0x2161F: `fleet_build_race_columns`; 0x21690–0x2173F: `fleet_grid_find_slot` (`fleet_grid_find_row` between them is in `svgrid.c`) | match |
| `uiframe.c`, `uihilit.c` | 0x30210–0x3035F: `ui_widget_draw_frame` + the empty `sub_030350` (its ret is the shared aligned ret of the frame); 0x303C0–0x303EF: `ui_widget_highlight` | match |
| `fillrect.c` | 0x62FC0–0x62FEF: `fill_rect` (int parameters) | match |
| `sprcap.c` | 0x643C0–0x645BF: `capture_rect`, `clone_sprite` (the short result of `create_surface` in an int local fixes the stack slots) | match |
| `mbounds.c`, `curcache.c` | 0x674D0–0x6758F: `set_mouse_bounds` (the centre stored back into the parameters); 0x67760–0x6781F: `cursor_cache_load` | match |
| `tctxpush.c` | 0x68F40–0x6902F: `push_text_context` (`sub_079b80` saves ecx/edx: `#pragma aux … parm caller []`, not `__cdecl`) | match |

Race dialog modules follow one template: `dialog_slotNN_topic()` picks the start node,
`dialog_slotNN_voice()` (some races) maps nodes to voice clips, `dialog_slotNN_choices()`
enables the answers (an empty function for races without any: wcc386 drops the call but
keeps the register save in `run`), `dialog_slotNN_run(node)` = choices + `dialog_run_tree`,
then the callbacks of the dialog tree. Node numbers are `unsigned short`; constants are
compared in the narrow type (`(unsigned short)0xFFFF`, `(char)2`) as in the original.
`return c ? K : K + 1` gives the original `setcc / and eax,0xFF / add` (not `(c == 0) + K`);
a missing `case` of a jump table is a case absent from the source; `if/else` with two calls
is not the same as one call with `?:`. A `strcpy` of a literal (`rep movsd` of its length)
is written as a struct copy of an `extern` array: the literals live in the data object.

Found in the dialog engine: plain `char` is unsigned with these flags, so a value that the
original sign-extends (`movsx`) is `signed char` — parameters and table fields alike (races).
Two `short`s compared in a loop as 32-bit values (`movsx` of both) need explicit `(int)` casts,
otherwise wcc386 compares 16-bit. `sprite_init()` returns a struct (hidden pointer in `esi`);
`text_printf` and `AIL_sample_status` are `__cdecl`. Not everywhere: the artifact verbs
(`artverb*.c`) call `text_printf` and `sprintf` as plain variadic functions (arguments on the
stack, but no `ebx/ecx/edx` saved around the call) - the modules saw different declarations.
An unsigned constant (`node != 0xD2Bu`) stops wcc386 from keeping the zero-extended value in a
register across calls, as the original does not (`race_dialog_start`, `0x8595u` in the list).
Stack slots (Open Watcom `cg/intel/c/x86temps.c`, `cg/c/temps.c`): variables without a register
are sorted by size, smaller ones get higher addresses; within a size the order of declaration
helps, but not always (the `short`s of `ui_choice_list_screen` ignore it). Both sorts are
`SortList` (`cg/c/cgsrtlst.c`), a shell sort, so not stable: the size sort runs on the list
already sorted by register savings (`RoughSortTemps`, `cg/c/dataflo.c`), and equal keys come out
in an order that depends on the reference counts. Changing what the code does near a variable
moves slots more reliably than reordering declarations. A store immediately followed by a
reload of the same slot is a compiler temporary that lost its register: drop the named
variable (`dy + bottom - top >= h`, not `tmp = dy + bottom; tmp - top >= h`). A value that is
loaded early and finished after a call (`mov ebp, [a]` ... `call` ... `add ebp, ebx`) is
a variable set in two steps (`y2 = a; y2 += b;`).

More `qmovie.c` lessons. A call followed by alignment padding and the next function is a tail
call: wcc386 drops the `jmp` when the callee follows in the same module (`game_over_show`).
Two arms with the same call (`if (n) f(fh, n); else f(fh, 0x2000);`) are merged into one call
and keep a register that a `?:` argument would reload. Addition and multiplication order picks
the registers (`screen + x * 4 + y * 0xA00`, `q_rect[1] * q_header.w`), and the same formula can
be written differently at each place. Consecutive stores of 0 share one zeroed register, a store
written later gets its own; `inp`/`outp` come inline from `<conio.h>`, `memcpy` from `<string.h>`.
Code labels inside assembler routines have no public symbol: take them as
`(char *)q_frame_decode + 0x460`. When Ghidra gives one name to two functions (`read_handle`,
`close_handle`, `free`), neither is known to `build.py` until `names.csv` names the right one.

A C file may cover part of a module: the build replaces the range of its functions and keeps
the rest. Split only where the code is contiguous (`system.c`, `wip/cdfind.c` + `cdfind.c`, `cd.c` are one
module). Initialisers of local arrays (`char name[] = "LEGEND.INI"`) go to `_TEXT` before the
first function, and a jump table of the next module may sit before its first function: both
need a start in `names.csv` (`ini_local_inits`, `set_graphics_mode_cases`). Interrupt handlers
are `__interrupt __far` (pushad, segment registers, `call __GETDS`). AIL functions that clobber
`ebx` need `#pragma aux ... modify [eax ebx ecx edx]`.

The serial module (`serial.c`) was compiled with `-zc` (first line `/* wcc386: ... -zc */`): its
`static const` tables land in `_TEXT` before the first function, the jump table of
`serial_port_open` follows them; the statics are local symbols (LEXTDEF/LPUBDEF, read by
`omf.py`, checked by `build.py` against the module start), and the module start needs a
`names.csv` entry (`serial_tables`). `inp`/`outp`/`_disable`/`_enable` need
`#pragma intrinsic`; `_enable()` is `sti; cld`. `x & ~1` gives the byte `and al, 0FEh`; a
`char` global compared as `cmp byte ptr` needs a constant in the narrow type
(`link_kind == (char)2`); a loop restarted with `goto retry` keeps the restart block in place
where `for (;;) { ... continue; }` moves it to the end; a result returned through one variable
is `xor edx, edx; mov eax, edx` on every path.

The battle ships (`mship*.c`): a callee's real prototype decides what the caller keeps in
registers (`vec_zero` takes one argument: with two, the caller reloads `edx`); flags written as
`f &= ~0x450; f |= 0x440;` give the original `and edx, 0FFFFFBAFh` + `or`, one expression does
not; a pointer loaded, tested and passed on as an argument (`play_sfx(..., o->f43)` when it is 0)
needs `w = o->f43; if (w != 0) goto other;` to stay in the register of the argument; a
`short` local where the original stores 16 bits frees the registers it expects.
A parameter modified in place (`ang -= o->facing`) instead of a local; an `int` constant
assigned to a `char` through `?:` gives `mov edx, 10h`, an `if/else` gives `mov dl, 10h`; a
flag computed as one `&&`/`||` expression shares the `true`/`false` stores, a chain of `if`s
duplicates them.

16-bit division (`cwd; idiv cx`, `idiv bx`) comes from a compound assignment to a `short`:
`n /= d`, `g %= 35` (`n = n / d` or `s->f = n / d` divide in 32 bits). Register choice
(Open Watcom `cg/c/regalloc.c`): the conflicts (variables and temporaries) are sorted by their
savings - the uses weighted by loop depth (`CalcSavings`), shell sort, not stable - and get
registers in that order; each one takes the first register of its class that saves the most
`mov` (`GiveBestReg` / `CountRegMoves`: a value passed in `eax` or returned prefers `eax`), ties
go to registers already used in the function. Constants (`CONST_TEMP`) come last and take the
registers that are left - the `mov ecx, 1; xor esi, esi` before a call appear only when those
registers are free. So a different register for one variable usually means a different number
of uses of another one, not a different declaration order.

Sine and cosine of an angle (0..255) are inline code of the original, not array reads:
`fsin(a)` = `and ebx, 0FFh; mov eax, sin_table[ebx*4]` and `fcos(a)` = `add bx, 40h` + the same,
argument in `bx` (`#pragma aux ... parm [bx] value [eax] modify [ebx]`, in `mship.h`). The caller
zero-extends the angle into `bx` (`xor bh, bh; mov bl, ...` or `movzx si, bl`) and moves the result
to `edx` for `fixmul`. With them the functions that looked like hopeless register allocation
(`ship_ion_trail`, `ship_warp_update`, `sub_04a040`, the missile) matched at once. Also: `x = y & 0xFF`
from an `unsigned char` gives `mov al, [y]; xor ah, ah` (without the mask: `xor ah, ah` first).
Constants hoisted into registers before a call (`mov esi, 1; xor edi, edi` ... `mov edx, esi`)
mean the call's argument expression needs `edx` itself: `play_sfx(n < 0xE79 ? n : 0xE79, 1, 0)`
written inline, where `n` divides (`sar edx, 1Fh`), not computed in a statement before the call.
`struct missile` (in `mship.h`) has `short` fields (`hp`, `mass`, `wait2`): the original stores them
as words. A function whose next one in the original is not next in the C file gets the
compiler's own filler and does not count as matching there - give it a file of its own.

The sprite module: `(char)(a != b) != 0` gives the original double `setne` (a `char` flag set
from a comparison); `(int)` around a `short` result gives `cwde; test eax` instead of
`test ax, ax`; `(unsigned short)(id >> 16)` and `id >> 16 & 0xFFFF` choose different
registers; a search loop that returns from its body is a `while`, not a `for` (the `for`
was rotated with a peeled first test); the order of two independent assignments
(`best = ...; pack = ...;`) decides the registers of the whole function.

The keyboard module: clearing a bit as `c &= ~0x80` gives the byte `and al, 7Fh` (`& 0x7F`
gives `and eax`); a comparison with `sizeof(array) / sizeof(array[0])` is unsigned (`jb`/`jae`);
`kbuf[head] = key; if (++head >= ...)` reloads `head` after the store, `kbuf[head++]` does not;
a function with one `return c` at the end keeps `c` in one register on every path; an inline
`int 16h` sequence is a `#pragma aux` of code bytes (on one line: `permute.py` does not read `\`).

The video module: a callee that clobbers registers (Crusher, AIL) needs `#pragma aux f modify
[eax ebx ecx edx]`, otherwise the caller saves nothing and wcc386 even turns its last call into a
jump and moves the callee next to it; a value used twice through a cast (`i * 640` into a `short`
table and `>> 16`) is one `unsigned` variable in the source; `parm routine []` for a
stack-only callee that pops its arguments.

The drawing module: a bit test that the original does in 16 bits and sign-extends
(`xor ch, ch; and cl, 80h; movsx ecx, cx`) is `x & (short)0x80` with a `short` x — with a
plain `0x80` wcc386 tests the byte; a function ending in a call is placed right before
its callee (which comes first in the source), and the callee's switch blocks may stay in
front of the caller.

The mouse module: the address of a far function taken through a near prototype gives
`mov edx, cs` for its segment (through a far prototype — a segment relocation); two struct
results (`sprite_init()`) assigned in a row need two named locals to get two stack temps;
`r.w.ax != (unsigned short)0xFFFF` compares the word in memory.

The fleet module: an array element used through a pointer variable (`f = &fleet_array[n]`)
and the same element indexed twice (`fleet_array[n].flags ... &fleet_array[n]`) give different
registers - `fleet_get` matches only indexed twice; two bit fields of one byte set one after
the other (`moving = 1; at_planet = 0;`) keep the byte in a register, with a store to another
field between them the byte is read again; `max(m, 10)` of an `unsigned char` compares the
byte only with `(unsigned char)10`; a `for (s = 0; (s = next(i, s)) != 0;)` loop enters with a
jump to its test (a `while` tests at the top); an argument register that is not loaded
before a call is the value left by the previous call (`interface_set_mode(2, 1)` then
`play_sfx(0xF14, 1, 0)`).

The colony module: a function returning a `short` (`digsite_capacity`) compared with a `short`
counter stays a 16-bit compare and changes the registers of the whole function; a jump table
that wcc386 puts before a function belongs to the file of the function before it (it is aligned
after that function's end), so the two cannot be split into different files; a test written
once before a block and again after it (`if (p < 100000) { ... } if (p < 100000) break;`) is
how the original reads a field twice. Prototypes differ between modules: the menu module calls
`fill_rect` with `int` parameters (unsigned short values are passed without `movsx`); with
`if (c) f(x, a); else g();` and `f(x, b)` on the other path the two calls of `f` share one
call site. A Bresenham step written `d = d + 4 * x + 6` keeps `4 * x` as the induction
variable (`d += 4 * x + 6` folds the 6 into it). A local array initialiser of a function in the
middle of a module (`melee_menubar_setup` rows) sits in `_TEXT` far before it (0x2FD00): it is
named in `names.csv` and copied as an `extern` struct.

The input and network modules: the return type of a callee decides the code of its callers —
`serial_getc_nowait` returns a byte (`mov dl, al` at every call), `digsite_capacity` a `short`;
a byte or a word pulled out of a call result is a hint to look at the prototype first. A
conditional tail call (`je sub_06171c`) is `if (...) return f();`. A shared `return 1` or
`return 0` reached from two places is a `goto` to the label of the statement (as in the
original source, apparently). `split.py` does not declare the functions that go to the draft:
the remaining files then call them undeclared and the code changes — add the prototypes.

The text context module: a loop that zeroes an `int` array compiles to a call of `__STOSD`
(`memset` stays a call of `memset`); a value that the original keeps in a register only
until a call and then reloads from the global is not a local variable in the source.

A parameter used through a cast (`fade_in_palette(pal, int step)` with `k += (short)step`) can
be what decides the registers: declared `short`, the same parameter went to the stack.

The save dialogs and the colony view (`savedlg*.c`, `colview*.c`): a loop that frees an array
element by element without an aligned label after the `if` is `k = 0; do { ... } while (++k < N);`
(the `for` aligns its increment label); a search loop whose exit block sits between the entry test
and the body is `for (;;) { if (p->n < 0) { last = i - 1; break; } i++; p++; if (i >= 1001)
break; }`; a clamp passed straight on (`bar_set_value(0, v < 1 ? 1 : v)`) gives the two-armed
`mov edx, 1; jmp` / `mov edx, eax`; three arms ending in the same call (`f(a / 1000, x, y);
draw_text(s);`) are written in full in each arm - the compiler merges their tails, where one
variable and a single call after them changes the registers; a `switch` whose missing cases fall
to the code after it has no `default: return` (otherwise the tails differ and are not merged); a
`switch` on an unsigned compare of a signed byte field (`cmp bl, 0FFh`) is
`switch ((unsigned char)c->building)` with `case 0xFF`. The order of `case` blocks in the source
is the order of the blocks in the code, and an empty `case 1:` below the smallest case gives the
compare tree of `colony_view_handle_event`. An `int` in `_TEXT` at the start of a module that
code reads (0x19200, `orbit_code_static`) needs a chunk start in `names.csv`, otherwise the C
module before it covers it.

## Behaviour of the drafts

Every function in `wip/` is checked against the original: `Tools/rebuild/eqmelee.py
wip/F.c FUNC --fuzz` (README of Tools/rebuild, item 30) runs the original and the compiled
draft in unicorn from the same random states, with every callee stubbed and recorded, pointer
arguments into a pool of linked objects, data pages behind made-up pointers mapped on demand,
and (`--fuzz`) the globals the original reads and the constants it compares with as inputs.
They must leave the same memory, return value, calls (with their arguments) and port/int
events. The verdict of every draft function is in [`wip/equiv.csv`](wip/equiv.csv): behaviour,
the share of the original instructions the runs executed, and a quality mark (good >= 70%,
partial 40-69%, weak < 40%: the code needs a state the generator does not build yet).

On 30.11 (300 runs each, `build/v/vd/run_all.py --deep --fuzz`): 183 of 187 equivalent - 151
good, 18 partial, 14 weak; `game_frame_update` and `ui_confirm_yes_no` hit the instruction limit,
`widget1_ptr`/`widget5_ptr` are tails of other functions. The checks found bugs that byte
matching had hidden: earlier the cases of `put_pixel_noclip`, a signed size in
`expand_page_to_24bit`, the frame/fill logic and a 16-bit step in `draw_box_ex`; on 30.11
`sub_04a220` (`s->flags &= 0x7F` only when `wait2 == 0`) and `load_player_configs` (the COM port
range check is unsigned) - both are fixed here, and both were copied into the portable port
(`src_portable_og/src/game/game_melee_w_04a.c`, `game_player_cfg.c`).

The third ship of the weapons module (`w4b900.c`): a dead `cmp byte ptr [eax+1Ch], 0` with
nothing testing its flags is a `?:` with equal arms (`m.mass = o->owner->f1c ? 2 : 2`); a
pointer `?: 0` stored to a struct field is `if/else` (the `?:` loads `eax`); `e = first(); if
(!e) return; do { ... } while (e = prev);` and `for (e = first(); e; e = prev)` give the same
shape but different registers for `e` - the `for` is the original's.
The fourth ship (`w4c050.c`): `struct ai` is two `struct aitgt` records of 0x10 bytes - the
enemy ship and the nearest weapon (`threat`); the computer pilot of this ship walks both
through a `struct aitgt *t` (`t = &a->ship` after the call to `sub_048c00` moves `a` into
`ebx`), and the original's `if (!(x & 20h)) { if (!(x & 2000h)) m = 0; else m = 2; } else m = 1;`
lays the blocks out in reverse of the `if/else if` chain. A hit handler that may end in the
default one calls it twice (both arms), not once after the `if`.
The fifth and sixth ships (`w4c7b0.c`, `w4cad0.c`): a function whose result is stored into a
`char` field twice is declared `signed char` (`sub_04d750`) - with `int` the caller keeps the
owner in `eax` and copies the result; `near` is a keyword of wcc386 (`planet`); a
`(melee_rand(0) & 1 ? 1 : 0) + K` gives the original's `setne` + `and eax, 0FFh`.
The seventh and eighth ships (`w4d7a0.c`, `w4dbd0.c`): a hit handler returning `struct mobj *`
is stored into `hit` through a cast; `if (A) { if (B) {..} else {..; return;} }` lays the
`else` block before the common tail where `if (A) { if (B) {..; x = K;} else {..} } else x = K;`
lays it as the original (`sub_04e6d0`); `x &= ~M; x |= r;` (not `x = x & ~M | r`) for the
ship state after `ship_apply_thrust`.
The Human and Kohr-Ah ships (`w4ea70.c`, `w4ee90.c`): `sp = sp < 0x50 ? sp : 0x50` (not `if`)
for a clamp the original does with `cwde` on both paths; `dx = a - b; dy = c - d; dx = wrap(dx);
dy = wrap(dy);` when the original loads the second difference before the first call; a pointer
returned and stored through `out` and then used is a named local (`e = spawn(); *out = e;`);
`o->flags &= ~0x70; o->flags |= 0x60;` gives the byte operations of the original.
The fourteenth ship (`w50120.c`) is the seventh ship's code compiled a second time: the same C
with other names gives the same bytes. `big = c ? 1 : 0` with `(unsigned char)` constants keeps
the flag in `al` as the original; `bx = 0; by = 0;` before a call and the declaration order
`int by, bx, ay, ax;` decide the registers of `sub_0508a0`.
The second weapons module (0x50A30-0x56330, `w50a30.c` ...): the ships follow the same scheme as
the first; chained assignments store from right to left (`dat_0c21f4 = dat_0c21f0 = -1` for a
store to 0C21F0h first); a table lookup done before the stores of globals in the original is
a named local (`r = dat_0c33ec[player_input[i].kind];`).
The ninth and tenth ships (`w54ab0.c`, `w54c80.c`): a value the original keeps in a stack slot
inside a struct being filled is that struct's field (`l.facing = o->facing; fcos(l.facing)`);
a `signed char` compared with half of another needs `(signed char)(x / 2)` for the byte `cmp`.
Calls without a prototype (the medium-drafts rewrite round): in several modules of the fleet
and menu screens the original calls `set_draw_origin` and `fill_rect` with no prototype in
scope - computed `short` arguments reach them without `movsx` (`lea edx,[esi+0x14]`),
`unsigned short` ones zero-extended. Such a file declares the callee with `int` parameters
(`/* no prototype in the original */`); `fleet_slot_find_nearest` likewise returns a `short`
that its callers take as 32 bits.

One exit point (wave 3): a function with an early `return` besides the last one gets a result
temporary in wcc386 (`xor ebx,ebx ... mov eax,ebx` instead of `xor eax,eax`) and identical tails
merged; when the original has neither, fold the early checks into a nested `if (... && ...)` or
leave through `goto done` to the single `return` (`cd_find`, `scroll_rect`, `blit_clipped`).

Wave 4 of the medium-drafts round: when no declaration order moves the stack slots, declare the
locals inside the inner block that uses them (`ui_draw_help_frame`, `orbit_draw_ship_counters`):
they enter the temps list first and the unstable sort by size places them differently; a field
assigned from a call is a separate statement before the test (`s->handle = f(); if (!s->handle)`);
a byte parameter the original passes through a stack slot into another byte register is an `int`
compared as `(unsigned char)`; `text_printf` is declared without `__cdecl` (edx survives the call);
a function whose caller ignores eax may be `void` with the last call's result left in eax
(`fleet_save_file`); for slots that follow declaration order, a hill climb over single moves of
one declaration (`build/v/w18/hc.py`) beats random orders (`melee_draw_starfield`).
