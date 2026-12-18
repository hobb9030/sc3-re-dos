"""equiv.py for the event-driven HyperMelee screens: scripted random events, stubbed callees.

    python -I Tools/rebuild/eqmelee.py src/wip/F.c FUNC [--runs N] [--seed S] [-v] [--events K]
           [--real a,b] [--log RUN] [--uncovered]

Every function the original FUNC calls directly is replaced by a Python stub (equiv.stubs) that
records its name and arguments in the compared trace (types from the prototypes in F.c and its
headers: short arguments compared in 16 bits, char in 8, `char *` on the stack as the string,
other stack pointers as 'stk'), then returns a scripted value. So the comparison is: the same
calls with the same arguments in the same order, the same writes to globals, the same result.
Callees that are pure or only read globals run for real (REAL below, --real adds more).

ui_get_event(mask, &ev) gets up to K random events (--events, default random 0..60 per run):
keys (Esc, Enter, arrows, Home/PgUp/End/PgDn, 0x1FF, letters), mouse moves and clicks over
random points, over the live ui_button_bar rectangles and over melee_slot_pos; after K it
returns the screen's exit event (per function, EXIT) forever. get_ticks advances by a random
step per call; poll_event/poll_input_event/key_pressed return 0 for a few calls then 1.
--uncovered lists the ranges of the original never executed.
--log RUN prints the trace of that run of the original (to see what a run did).
Another screen: add a conf(...) entry (arguments, exit event, globals, its own stubs).
"""
import os
import re
import struct
import sys

sys.path.insert(0, 'Tools/rebuild')
import equiv as E                       # noqa: E402
import build as B                       # noqa: E402

KEYS = [0x1B, 0xD, 0xD, 0x148, 0x150, 0x14B, 0x14D, 0x148, 0x150, 0x14B, 0x14D, 0x147, 0x149,
        0x14F, 0x151, 0x1FF, 0x20, 0x9, 0x8, ord('a'), ord('y'), ord('n'), 0x13B, 0x13C, 0x153, 0x152]
ESC = (1, 0x1B)

# per function: args - by position (fn(w) -> value); exit - events after K; keys - extra key
# codes; setup - more globals; stubs - stubs of its own; real - callees run for real
CONF = {}
POOL_PTR = float(sys.argv[sys.argv.index('--ptr') + 1]) if '--ptr' in sys.argv else 0.6
PLAIN = '--plain' in sys.argv
FUZZ = '--fuzz' in sys.argv              # half of the runs: random values in the globals it reads            # pointers as equiv.py makes them (random bytes)

REAL = {'fleet_slot_find_nearest', 'interface_is_running', 'abs'}


def conf(name, **kw):
    CONF[name] = kw


def w_short_ptr(vals):
    def f(w):
        a = w.alloc(16, 0)
        w.uc.mem_write(a, struct.pack('<h', w.rnd.choice(vals)))
        return a
    return f


conf('melee_ship_select_screen',
     args=[w_short_ptr([-1] * 8 + [0, 1, 5, 24, 30, 30, 30, 25, 26, 100]),
           w_short_ptr([0] * 6 + [1]),
           lambda w: w.rnd.choice([0, 1])],
     exit=[ESC])
conf('melee_fleet_setup_screen', args=[lambda w: w.rnd.choice([0, 1])], exit=[ESC],
     keys=[ord(ch) for ch in 'lLsSrRdD'])
def tg_setup(w):
    """text_get: a few text files with sizes, a text cache with some entries."""
    r = w.rnd
    nf = r.choice([1, 2, 3, 5])
    w.tg_files = nf
    w.uc.mem_write(0xAE7E4, struct.pack('<H', nf))
    for f in range(nf):
        w.uc.mem_write(0xDFE40 + 6 * f, struct.pack('<Hi', r.choice([0, 1, 3, 10, 40]), r.choice([0, 100, 5000])))
    n = r.choice([0, 1, 3, 10, 31])
    w.uc.mem_write(0xAE7E2, struct.pack('<H', n))
    w.tg_cache = []
    for i in range(32):
        k = r.randrange(nf) << 16 | r.randrange(12)
        w.tg_cache.append(k)
        w.uc.mem_write(0xE0440 + 8 * i, struct.pack('<iHH', k, r.randrange(0, 4000), r.randrange(0, 50)))
    w.uc.mem_write(0xAE7E6, struct.pack('<H', r.choice([0, 1, 0xFFFF])))
    w.uc.mem_write(0xE0564, struct.pack('<H', r.choice([100, 2000, 0x4000])))
    w.uc.mem_write(0xE0562, struct.pack('<H', r.choice([0, 50, 1990, 0x3F00])))
    for a in (0xE0554, 0xE0548, 0xE0558):
        w.uc.mem_write(a, struct.pack('<I', w.alloc(0x4000)))


def tg_arg(w):
    r = w.rnd
    c = r.random()
    if c < 0.15:
        return pool_ptr(w)                      # a plain string: returned as it is
    if c < 0.4 and w.tg_cache:
        return 0xF0000000 | r.choice(w.tg_cache)
    return 0xF0000000 | r.randrange(w.tg_files + 1) << 16 | r.choice([0, 1, 2, 5, 9, 11, 39, 40, 41])


conf('text_get', args=[tg_arg], setup=tg_setup, exit=[ESC])


def orbit_setup(w):
    """The orbit view (from build/v/eqorb.py): the open dialog, the selection, the slots."""
    r = w.rnd
    w.put('orbit_dialog', 'i', r.choice([0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12]))
    w.put('orbit_selected', 'h', r.choice([-1, 0x11, 0x12, 0x20, 0x22, 0x23, 0x33, 0x43]))
    w.put('orbit_blink_slot', 'i', r.choice([-1, -1, -1, 0, 3]))
    w.put('orbit_planet', 'h', r.choice([-1, 0, 1, 5, 100]))
    w.put('orbit_marker_x', 'h', r.choice([0, 0, 5, 100, 0x240]))
    w.put('orbit_marker_y', 'h', r.choice([0, 0, 0xF0, 0x150, 0x1D0]))
    w.put('orbit_hook_a', 'I', 0)
    w.put('orbit_hook_b', 'I', 0)
    a = w.sym('orbit_slot_ship')
    if a is not None:
        for i in range(34):
            sp = w.alloc(4, 0)
            w.uc.mem_write(sp, bytes([r.randrange(0, 12), r.randrange(0, 20), r.choice([0, 50, 100]), r.choice([0, 0, 1, 2])]))
            w.uc.mem_write(a + 4 * i, struct.pack('<I', sp))
    for name, cnt in (('orbit_crew_items', 17), ('orbit_slot_object', 34)):
        a = w.sym(name)
        if a is not None:
            for i in range(cnt):
                w.uc.mem_write(a + 2 * i, struct.pack('<h', r.choice([-1, 0x30, 0x31, 0x36, 0x40, r.randrange(0, 0x48)])))


for _n in ('orbit_view_handle_event', 'orbit_object_menu', 'orbit_drag_clear', 'orbit_open_site_transfer',
           'orbit_open_create_colony', 'orbit_open_crew_transfer_race', 'orbit_view_build_lists',
           'orbit_view_refresh_ship_slots', 'orbit_view_refresh_colony_markers', 'orbit_open_ship_crew',
           'orbit_draw_resource_counters'):
    conf(_n, setup=orbit_setup, exit=[ESC])


def hm_setup(w):
    r = w.rnd
    w.put('melee_state', 'H', r.choice([0, 0, 1, 2]))
    w.put('melee_menu_hidden', 'B', r.choice([0, 0, 0, 1]))
    w.put('player_category', 'BB', r.choice([0, 1, 2]), r.choice([0, 1, 2]))
    for n in ('dat_0c15f4', 'dat_0c15f6', 'dat_0c15f8'):
        w.put(n, 'BB', r.choice([0, 1, 2, 3]), r.choice([0, 1, 2, 3]))
    w.put('dat_0c15ee', 'B', r.choice([0, 1]))
    w.put('dat_0c15ef', 'B', r.choice([0, 1]))
    w.put('link_kind', 'B', r.choice([0, 1, 3]))
    w.put('link_active', 'h', r.choice([0, 1]))
    if r.random() < 0.3:
        w.put('player_keys', '10i', *[r.randrange(1, 0x58) for _ in range(10)])
    w.put('joy_cal', '8H', *[r.choice([0, 10, 200, 500]) for _ in range(8)])
    w.put('mouse_rel_x', 'B', r.choice([0, 1]))
    w.put('mouse_rel_y', 'B', r.choice([0, 1]))


def hm_menubar_setup(w, c):
    # what the real melee_menubar_setup provides: 12 buttons, some enabled, 11 always
    r = w.rnd
    w.put('ui_button_count', 'i', 12)
    bb = w.sym('ui_button_bar')
    for i in range(12):
        en = 1 if i == 11 else r.choice([0, 1, 1, 1])
        x, y = 0x20 + 0x40 * (i % 6), 0x100 + 0x60 * (i // 6)
        w.uc.mem_write(bb + 0x1D * i, struct.pack('<iiiib', x, y, 0x30, 0x38, en))


def hm_end(w, c):
    w.put('melee_state', 'H', 0)


conf('hyper_melee_screen', args=[], exit=[ESC], setup=hm_setup,
     keys=[ord(ch) for ch in '12fFqQrR'] + [0x186, 0x13B],
     stubs={'melee_menubar_setup': hm_menubar_setup, 'melee_end': hm_end,
            'melee_restart_confirm_dialog': lambda w, c: 1 if w.events_left <= 0 else w.rnd.choice([0, 1])})
def md_setup(w):
    r = w.rnd
    w.budget = r.choice([0, 1, 2, 4])          # key_down / joy_buttons: true this many times
    pi = w.sym('player_input')
    j2 = w.sym('joy2_button_state')
    for i in range(2):
        w.uc.mem_write(pi + 5 * i, struct.pack('<IB', r.choice([j2, 0x41c00, 0]),
                                               r.choice([1, 1, 2, 2, 3, 3, 4, 4, 4, 0, 5])))
    w.put('link_kind', 'B', r.choice([1, 1, 2, 2, 2, 0, 3]))
    w.put('joy_present', 'BB', r.choice([0, 1]), r.choice([0, 1]))
    w.put('modem_mode', 'i', r.choice([0, 1, 2, 2, 3]))
    w.put('serial_port', 'i', r.choice([1, 2, 3, 4, 0, 5]))
    w.put('serial_baud', 'i', r.choice([9600, 14400, 19200, 28800, 2400]))
    num = r.choice([b'', b'', b'5551234', b'1,2', b'1234567890' * 3, b'1234567890' * 3 + b'1', b'12345678901234567890123456789'])
    w.put('modem_number', f'{len(num) + 1}s', num + b'\0')
    w.put('mouse_rel_x', 'B', r.choice([0, 1]))
    w.put('mouse_rel_y', 'B', r.choice([0, 1]))
    w.put('cursor_half_h', 'i', r.choice([4, 5, 6]))
    if r.random() < 0.3:
        w.put('player_keys', '10i', *[r.randrange(1, 0x58) for _ in range(10)])
    w.put('joy_cal', '8H', *[r.choice([0, 10, 200, 500]) for _ in range(8)])


def budget(w, c):
    if w.budget > 0 and w.rnd.random() < 0.6:
        w.budget -= 1
        return 1
    return 0


def int386(w, c):
    regs = c.arg(1)
    w.trace.append(('regs', c.arg(0), bytes(w.uc.mem_read(regs, 28))))
    out = c.arg(2)
    r = w.rnd
    w.uc.mem_write(out, struct.pack('<7I', *[r.choice([0, 0, 1, 0x100, 0x1FF, 0x8000]) for _ in range(7)]))
    return 0


def itoa(w, c):
    v, buf, radix = c.arg(0), c.arg(1), c.arg(2)
    v = v - (1 << 32) if v & 0x80000000 else v
    w.uc.mem_write(buf, (b'%d' % v if radix == 10 else b'%x' % (v & 0xFFFFFFFF)) + b'\0')
    return buf


conf('melee_device_setup_dialogs', args=[lambda w: w.rnd.choice([0, 1])], exit=[ESC], setup=md_setup,
     real=['joystick_reset_calibration'],        # clears joy_present: Esc is Reset until then
     keys=[ord(ch) for ch in '0123456789,aAdDrR\t'] + [0x8, 0x8, 0x148, 0x150, 0x14B, 0x14D],
     stubs={'key_down': budget, 'joy_buttons': budget, 'int386': int386, 'itoa': itoa,
            'key_last_scan': lambda w, c: w.rnd.choice([1, 1, 0x1C, 0x10, 0x11, 0x1E, 0x2C, 0x39, 0x48, 0x4B]),
            'player_key_binding_set': lambda w, c: w.rnd.choice([0, 1, 1])})


# ---------------------------------------------------------------- prototypes of the callees
def source_text(path):
    text = open(path, encoding='latin-1').read()
    for inc in re.findall(r'#include\s+"([^"]+)"', text):
        p = os.path.normpath(os.path.join(os.path.dirname(path), inc))
        if not os.path.exists(p):           # a copy outside src/wip: the headers of src/
            p = os.path.join('src', os.path.basename(inc))
        if os.path.exists(p):
            text += '\n' + source_text(p)
    return text


def declarations(text):
    """{name: (return type, [param types])} of the function declarations in TEXT."""
    out = {}
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    for m in re.finditer(r'^\s*(?:extern\s+)?([A-Za-z_][\w \t\*]*?)\b(\w+)\s*\(([^;{}()]*)\)\s*;', text, re.M):
        ret, name, ps = m.groups()
        types = []
        for p in ps.split(','):
            p = ' '.join(p.split())
            if not p or p == 'void':
                continue
            if p == '...':
                types.append('...')
                continue
            n = re.search(r'(\w+)$', p)
            t = p[:n.start()].strip() if n and n.start() > 0 and not p.endswith('*') else p
            types.append(t)
        out[name] = (' '.join(ret.split()), types)
    return out


def norm(t):
    return ' '.join(t.replace('const', '').replace('signed char', 'schar').split())


def record_arg(w, t, v):
    t = norm(t)
    if t.endswith('*'):
        if E.STACK <= v < E.STACK_END:
            if t.replace(' ', '') in ('char*', 'unsignedchar*'):
                return ('stk', cstr(w, v))
            return 'stk'
        return v
    if 'char' in t:
        return v & 0xFF
    if 'short' in t:
        return v & 0xFFFF
    return v


def cstr(w, a, n=80):
    try:
        b = bytes(w.uc.mem_read(a, n))
    except Exception:
        return None
    return b.split(b'\0')[0]


# ---------------------------------------------------------------- stubs
def ev_struct(w, t, k, x=0, y=0):
    return struct.pack('<IIihhI', t, k & 0xFFFFFFFF, 0, x, y, 0)


def rect_of_button(w, i):
    a = w.sym('ui_button_bar') + 0x1D * i
    return struct.unpack('<iiii', w.uc.mem_read(a, 16))


def random_point(w):
    r = w.rnd
    c = r.random()
    if c < 0.5:
        cnt = struct.unpack('<i', w.uc.mem_read(w.sym('ui_button_count'), 4))[0]
        i = r.randrange(0, max(cnt, 0) + 3) if 0 <= cnt < 60 else 0
        x, y, h, wd = rect_of_button(w, i)
        if abs(x) > 2000 or abs(y) > 2000 or abs(h) > 2000 or abs(wd) > 2000:
            return r.randrange(640), r.randrange(480)
        return x + r.choice([0, wd // 2, wd, r.randrange(0, max(wd, 0) + 1)]), \
            y + r.choice([0, h // 2, h, r.randrange(0, max(h, 0) + 1)])
    if c < 0.7:
        k = r.randrange(25)
        x, y = struct.unpack('<hh', w.uc.mem_read(w.sym('melee_slot_pos') + 4 * k, 4))
        return x + r.choice([0, 0, -10, 10, r.randrange(-30, 30)]), y + r.choice([0, 0, -10, 10, r.randrange(-30, 30)])
    return r.choice([0, 1, 0x255, 0x256, 0x259, 0x27D, 639, r.randrange(640), r.randrange(640)]), \
        r.choice([0, 1, 0x1B9, 0x1DF, 0x1E0, 479, r.randrange(480), r.randrange(480)])


def ui_get_event(w, c):
    r = w.rnd
    ev = c.arg(1)
    if w.events_left <= 0:
        t, k = w.exit[w.exit_i % len(w.exit)]
        w.exit_i += 1
        x, y = (k if t in (2, 4) and isinstance(k, tuple) else (0, 0))
        if isinstance(k, tuple):
            k = 1
        w.uc.mem_write(ev, ev_struct(w, t, k, x, y))
        return t
    w.events_left -= 1
    p = r.random()
    if p < 0.1:
        t, k, x, y = 0, 0, 0, 0
    elif p < 0.55:
        t, k, x, y = 1, r.choice(w.keys), 0, 0
    else:
        t = 2 if p < 0.7 else 4
        k = 1
        x, y = random_point(w)
    w.uc.mem_write(ev, ev_struct(w, t, k, x, y))
    return t


def get_ticks(w, c):
    r = w.rnd
    # small steps cross every threshold at all offsets; exact ones hit the common delays
    # multiples of 25 land exactly on the usual delays (0x19, 100, 0x96, 0xE1, 10000), small
    # steps cross them at every offset
    p = r.random()
    w.ticks += r.choice([0, 25, 25, 50, 75, 150]) if p < 0.5 else r.randrange(0, 12) if p < 0.8 else \
        r.choice([24, 99, 149, 224, 2000, 9999, 10000])
    return w.ticks


def poll(w, c):
    w.polls += 1
    return 1 if w.polls > w.rnd.choice([0, 1, 3, 10]) else 0


def sprintf(w, c):
    buf, fmt = c.arg(0, True), c.arg(1, True)
    f = cstr(w, fmt, 200) or b''
    k = [2]

    def sub(m):
        spec = m.group(0)
        if spec == b'%%':
            return b'%'
        v = c.arg(k[0], True)
        k[0] += 1
        if spec.endswith(b's'):
            return cstr(w, v, 200) or b''
        if spec.endswith(b'c'):
            return bytes([v & 0xFF])
        if spec.endswith(b'u'):
            return (spec[:-1] + b'd') % v
        if spec.endswith(b'x') or spec.endswith(b'X') or spec.endswith(b'd'):
            v = v - (1 << 32) if v & 0x80000000 and spec.endswith(b'd') else v
            return spec % v
        return b'?'
    s = re.sub(rb'%[-0-9.]*l?[dsuxXc%]', sub, f)
    w.uc.mem_write(buf, s + b'\0')
    return len(s)


def text_width(w, c):
    return len(cstr(w, c.arg(0)) or b'') * 7


def get_players(w, c):
    for i in range(2):
        a = c.arg(i)
        p = 0
        if w.rnd.random() < 0.8:
            owner = w.alloc(0x40, 0)
            w.uc.mem_write(owner + 0x2D, bytes([w.rnd.choice([0, 0, 5, 30])]))
            p = w.alloc(0x50, 0)
            w.uc.mem_write(p + 0x3F, struct.pack('<I', owner))
        w.uc.mem_write(a, struct.pack('<I', p))
    return None


def mouse_get_state(w, c):
    x, y = random_point(w)
    for a, v in ((c.arg(0), x), (c.arg(1), y)):
        if a:
            w.uc.mem_write(a, struct.pack('<h', v))
    return w.rnd.choice([0, 0, 0, 1, 1, 2])


def run_button(w, c):
    return 1 if w.events_left <= 0 else w.rnd.choice([0, 1, 1])


def slot_grab(w, c):
    # (x, y, slot, remove, shift): a removal sometimes empties the fleet of the edited side
    if c.arg(3) & 0xFFFF and w.rnd.random() < 0.3:
        side = struct.unpack('<H', w.uc.mem_read(w.sym('melee_edit_side'), 2))[0] & 1
        w.uc.mem_write(w.sym('melee_names') + 50 * side, struct.pack('<25h', *[-1] * 25))
        w.uc.mem_write(w.sym('melee_player') + 0x38 * side, struct.pack('<h', 0))
    return w.rnd.choice([-1, -1, -1, -1, 0, 3, 24])


def choice_of(*vals):
    return lambda w, c: w.rnd.choice(vals)


FORMATS = [b'Hello', b'%d ships', b'%s: %d', b'%-5d|%5s|', b'%c%c', b'%x %u %%', b'%ld %lu',
           b'a\tb\nc', b'%3.2s.', b'%+d %Fs %Ns', b'']


def text_get(w, c):
    """The text of an id: a format string (text_printf) or a plain word."""
    r = w.rnd
    if r.random() < 0.05:
        return 0
    a = w.alloc(64, 0)
    t = r.choice(FORMATS)
    w.uc.mem_write(a, t + b'\0')
    w.trace.append(('text', t))
    return a


def audio_slot_find(w, c):
    """A slot of the pool: mostly playing (state 3), with a volume and a handle."""
    r = w.rnd
    if r.random() < 0.1:
        return 0
    a = w.sym('audio_slot_pool') + 0x16 * r.randrange(16)
    w.uc.mem_write(a, struct.pack('<HhBBhiIiH', r.randrange(50), r.choice([1, 2]), r.choice([3, 3, 3, 2, 0]),
                                  r.choice([0, 1]), r.randrange(40), r.randrange(1, 9), 0, 0,
                                  r.choice([0, 1, 0x40, 0x7F, 0x7F, 0xFF])))
    return a


RETURNS = {
    'audio_slot_find': audio_slot_find,
    'text_get': text_get,
    'ui_get_event': ui_get_event,
    'get_ticks': get_ticks,
    'poll_event': poll, 'poll_input_event': poll, 'key_pressed': poll,
    'sprintf': sprintf,
    'text_width': text_width,
    'melee_get_player_ships': get_players,
    'fleet_ship_slot_grab': slot_grab,
    'ui_widget_run_button': run_button,
    'mouse_get_state': mouse_get_state,
    'melee_fleet_list_navigate': choice_of(0, 0, 0, 0x148, 0x150, 0x149, 0x151, 0x147, 0x14F),
    'fleet_dir_has_files': choice_of(0, 1),
    'load_fleet_dialog': choice_of(0, 1),
    'net_recv_msg': choice_of(-1, 0, 2, 24, 25, 30),
}


WORDS = [b'', b'0', b'1', b'2', b'3', b'9600', b'A', b'R', b'KEYBOARD', b'JOYSTICK1', b'JOYSTICK2',
         b'MOUSE', b'MODEM', b'NETWORK', b'CABLE', b'STANDARD', b'GOOD', b'AWESOME', b'UP_ARROW',
         b'LEFT', b'X', b'SPACE', b'COM1', b'ATDT555', b'abc_def']


def fill_out(w, c, types, va):
    """A callee that gets a local char buffer followed by a size (ini_find_next(key, n, out, max)
    and the like) writes a short string into it, as the real one would."""
    for i, t in enumerate(types[:-1]):
        if norm(t).replace(' ', '') in ('char*', 'unsignedchar*') and norm(types[i + 1]) in ('int', 'unsigned', 'short'):
            a = c.arg(i, va)
            if E.STACK <= a < E.STACK_END:
                w.uc.mem_write(a, w.rnd.choice(WORDS) + b'\0')


def make_stub(name, proto, extra):
    ret, types = proto if proto else ('int', None)
    va = '...' in (types or [])
    fn = extra.get(name) or RETURNS.get(name)

    def stub(w, c):
        if types and not fn:
            fill_out(w, c, types, va)
        if types is None:
            w.trace.append(('call', name))
        else:
            args = [record_arg(w, t, c.arg(i, va)) for i, t in enumerate(types) if t != '...']
            w.trace.append(('call', name, tuple(args)))
        if fn:
            return fn(w, c)
        rt = norm(ret)
        if rt.startswith('void') and '*' not in rt:
            return 0x5A5A5A5A            # what a void callee leaves in eax: the same for both
        if '*' in rt:
            return w.fake
        if 'char' in rt:
            return w.rnd.choice([0, 1])
        return w.rnd.choice([0, 0, 1, 2, -1])
    return stub


# ---------------------------------------------------------------- linked scratch for pointers
def pool(w):
    """Blocks whose dwords are partly pointers into the pool itself (objects with owner/next
    fields stay inside mapped memory), partly small numbers and zeros."""
    if getattr(w, 'pool_blocks', None):
        return w.pool_blocks
    r = w.rnd
    w.pool_blocks = [w.alloc(0x400, 0) for _ in range(8)]
    for b in w.pool_blocks[:2]:          # objects whose every field (at any offset) is 0x20202020
        w.uc.mem_write(b, b'\x20' * 0x400)
    for b in w.pool_blocks[2:]:
        words = []
        for _ in range(0x100):
            c = r.random()
            if c < POOL_PTR:
                words.append(r.choice(w.pool_blocks) + r.choice([0, 0, 0, 4, 0x10, 0x40]))
            elif c < POOL_PTR + 0.1:
                words.append(0)
            else:
                words.append(r.choice([1, 2, 3, 5, 0x10, 0x40, 0x100, 0xFFFF, 0x10000, -1,
                                       r.randrange(0, 256), r.randrange(0, 0x10000)]) & 0xFFFFFFFF)
        w.uc.mem_write(b, struct.pack('<256I', *words))
    return w.pool_blocks


def pool_ptr(w):
    return w.rnd.choice(pool(w))


# ---------------------------------------------------------------- globals the function reads
GLOBALS = []                             # (address, size) of the data the original refers to


def data_refs(img, lo, hi):
    """Data addresses (and the width of the access) in the original code lo..hi."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    from capstone.x86 import X86_OP_MEM, X86_OP_IMM
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    out = {}
    for ins in md.disasm(img.le.read(lo, hi - lo), lo):
        for op in ins.operands:
            if op.type == X86_OP_MEM and E.DATA <= op.mem.disp < E.DATA_END:
                n = op.size if op.mem.base == 0 and op.mem.index == 0 else 0x40   # an array: some of it
                out[op.mem.disp] = max(out.get(op.mem.disp, 0), n)
    return sorted(out.items())


CONSTS = []                              # immediates the original compares with


def cmp_consts(img, lo, hi):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    from capstone.x86 import X86_OP_IMM
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    out = set()
    for ins in md.disasm(img.le.read(lo, hi - lo), lo):
        if ins.mnemonic in ('cmp', 'sub', 'test') or ins.mnemonic.startswith('j'):
            for op in ins.operands:
                if op.type == X86_OP_IMM and not (E.CODE <= op.imm < E.DATA_END):
                    v = op.imm if op.imm < 0x80000000 else op.imm - 0x100000000
                    out |= {v, v - 1, v + 1}
    return sorted(out)


def fuzz_globals(w):
    r = w.rnd
    for a, n in GLOBALS:
        if r.random() < 0.5:
            continue
        if n == 0x40:
            w.uc.mem_write(a, bytes(r.choice([0, 0, 1, 2, 0xFF, r.randrange(256)]) for _ in range(n)))
        elif n == 4:
            v = r.choice([0, 1, 2, -1, 5, 0x10, 100, 640, 0x10000, pool_ptr(w), pool_ptr(w), r.randrange(0, 1000)])
            w.uc.mem_write(a, struct.pack('<I', v & 0xFFFFFFFF))
        elif n == 2:
            v = r.choice(CONSTS) if CONSTS and r.random() < 0.4 else \
                r.choice([0, 1, 2, 3, 0xFFFF, 5, 10, 100, r.randrange(0, 600)])
            w.uc.mem_write(a, struct.pack('<H', v & 0xFFFF))
        elif n == 1:
            w.uc.mem_write(a, bytes([r.choice([0, 1, 2, 3, 0xFF, r.randrange(256)])]))


# ---------------------------------------------------------------- world
def setup_melee(w):
    r = w.rnd
    w.ticks = r.choice([0, 1000, 123456])
    w.polls = 0
    w.exit_i = 0
    w.argi = 0
    w.pool_blocks = None
    w.fake = pool_ptr(w) if PLAIN is False else w.alloc(0x100, 0)
    w.iface = r.choice([0, 0, 1])
    w.put('interface_running', 'B', w.iface)
    w.put('melee_device', 'hh', r.choice([-1, -1, 0, 1, 2, 3]), r.choice([-1, -1, 0, 1, 2, 3]))
    pl = w.sym('melee_player')
    nm = w.sym('melee_names')
    for side in range(2):
        n = r.choice([0, 1, 3, 10, 24, 25, 25])
        names = [-1] * 25
        counts = [0] * 27
        slots = list(range(25))
        if r.random() < 0.5:
            r.shuffle(slots)
        for k in range(n):
            cl = r.randrange(27)
            names[slots[k]] = cl
            counts[cl] += 1
        total = n
        if r.random() < 0.2:
            total = r.choice([0, n + 1, max(n - 1, 0), 30])
        if r.random() < 0.1:
            counts[r.randrange(27)] += r.choice([1, 20])
        w.uc.mem_write(pl + 0x38 * side, struct.pack('<28h', total, *counts))
        w.uc.mem_write(nm + 50 * side, struct.pack('<25h', *names))
    w.put('melee_edit_side', 'H', r.choice([0, 1]))
    cnt = r.choice([0, 0, 1, 2, 5])
    w.put('ui_button_count', 'i', cnt)
    bb = w.sym('ui_button_bar')
    for i in range(cnt + 3):
        x, y = r.randrange(0, 600), r.randrange(0, 450)
        w.uc.mem_write(bb + 0x1D * i, struct.pack('<iiiiBbbbBII', x, y, r.choice([20, 36, 60]), r.choice([20, 36, 80]),
                                                  r.choice([1, 1, 1, 0]), 7, 15, 0x4D, 0, 0, 0))
    w.put('melee_catalogue_hilite', 'h', r.choice([-1, 0, cnt]))
    w.put('tooltip_hover', 'h', -1)
    w.put('cursor_h', 'i', r.choice([8, 10, 12]))
    w.put('melee_catalogue_top', 'HH', r.choice([0, 3, 20, 24]), r.choice([0, 3, 20, 24]))
    w.put('melee_class_count', 'h', r.choice([0, 3, 7, 12, 25, 27]))
    w.put('melee_score', 'HH', r.choice([0, 50, 300]), r.choice([0, 50, 300]))
    w.put('dat_0c1698', 'HH', r.choice([0, 100, 300, 1000]), r.choice([0, 100, 300, 1000]))
    w.put('dat_0c1690', 'HH', r.choice([0, 1]), r.choice([0, 1]))
    ci = w.sym('melee_class_info')
    for i in range(27):
        w.uc.mem_write(ci + 0x16 * i + 0x12, struct.pack('<hH', r.choice([0, 1, 1, 1]), r.choice([5, 20, 60, 150])))
    pi = w.sym('player_input')
    for i in range(2):
        w.uc.mem_write(pi + 5 * i + 4, bytes([r.choice([0, 1, 2, 3, 4, 5, 6, 7])]))


def main():
    src, func = sys.argv[1], sys.argv[2]
    cf = CONF.get(func, {'args': [], 'exit': [ESC]})
    opt = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
    nev = opt('--events', None)
    real = REAL | set(cf.get('real', ())) | set(filter(None, opt('--real', '').split(',')))
    log = opt('--log', None)
    uncovered = '--uncovered' in sys.argv
    protos = declarations(source_text(src))

    orig_setup, orig_arg, orig_check = E.setup_world, E.arg_value, E.check

    def setup_world(w):
        orig_setup(w)
        setup_melee(w)
        if FUZZ and w.rnd.random() < 0.5:
            fuzz_globals(w)
        if cf.get('setup'):
            cf['setup'](w)
        w.exit = cf['exit']
        w.keys = KEYS + cf.get('keys', [])
        w.events_left = int(nev) if nev is not None else w.rnd.choice([0, 1, 2, 3, 5, 8, 12, 20, 30, 45, 60])

    def arg_value(w, typ):
        i = w.argi
        w.argi += 1
        if i < len(cf.get('args', [])):
            return cf['args'][i](w)
        t = typ.replace('const ', '').strip()
        if FUZZ and CONSTS and set(t.split()) <= E.INT_TYPES and w.rnd.random() < 0.5:
            v = w.rnd.choice(CONSTS)
            if 'char' in t:
                return v & 0xFF if 'unsigned' in t else ((v + 0x80) & 0xFF) - 0x80
            if 'short' in t:
                return v & 0xFFFF if 'unsigned' in t else ((v + 0x8000) & 0xFFFF) - 0x8000
            return v
        if not PLAIN and re.fullmatch(r'struct \w*ev(ent)?\s*\*', t):   # an event: type, key, pointer
            r = w.rnd
            k = [c for c in CONSTS if 0 <= c < 0x10000] or [0x1B, 0xD, 0x148]
            std = [1, 2, 4, 7, 8, 0x10, 0x20, 0x80, 0x100, 0x2000, 0x4000]
            ty = r.choice(std) if r.random() < 0.75 else r.choice(k)
            x, y = random_point(w) if r.random() < 0.5 else (r.randrange(640), r.randrange(480))
            a = w.alloc(0x20, 0)
            key = r.randrange(0, 0x17) if r.random() < 0.3 else r.choice(k + [0, 1, 2, 3, 0x1B])
            w.uc.mem_write(a, struct.pack('<IiihhI', ty, key, r.choice(k + [-1, 0, 1, 2, 3, 0x11, 0x22, 0x30, 0x44]),
                                          x, y, 0))
            return a
        if not PLAIN and t.endswith('*') and t[:-1].strip() not in ('struct surface', 'struct sprite') \
                and w.rnd.random() < 0.85:
            return pool_ptr(w) + w.rnd.choice([0, 0, 0, 0x20])
        return orig_arg(w, typ)

    def check(img, obj, text, f, runs=300, seed0=1, verbose=False, out=print):
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        import csv
        names = {a: n for k, a, n in B.load_names() if k == 'func'}
        for row in csv.DictReader(open(os.path.join(B.DATA, 'functions.csv'))):
            names.setdefault(int(row['entry'], 16), row.get('name') or 'sub_%06x' % int(row['entry'], 16))
        m = re.fullmatch(r'sub_([0-9a-f]{6})', f)
        orig = int(m.group(1), 16) if m else next(a for a, n in names.items() if n == f)
        end = E.func_end(orig)
        tgts = set()
        for ins in Cs(CS_ARCH_X86, CS_MODE_32).disasm(img.le.read(orig, end - orig), orig):
            if ins.mnemonic == 'call' and ins.op_str.startswith('0x'):
                tgts.add(int(ins.op_str, 16))
        GLOBALS[:] = data_refs(img, orig, end)
        CONSTS[:] = cmp_consts(img, orig, end)
        E.stubs.clear()
        for a in sorted(tgts):
            n = names.get(a, 'sub_%06x' % a)
            if n in real or a == orig:      # a recursive call runs the version itself
                continue
            E.stubs[a] = make_stub(n, protos.get(n), cf.get('stubs', {}))
            E.stub_names[a] = n
        out(f'{len(E.stubs)} callees stubbed; real: {sorted(n for a, n in names.items() if a in tgts and n in real)}')
        if log is not None:
            k = int(log)
            ret, params = E.prototype(text, f)
            regions = [(E.DATA, E.DATA_END), (E.SCRATCH, E.SCRATCH_END)]
            uc = E.make_uc(img)
            uc.mem_write(E.CODE, img.le.read(E.CODE, 0x81935))
            uc.mem_write(E.DATA, img.le.read(E.DATA, 0x7DAB0))
            snap = [(E.CODE, bytes(uc.mem_read(E.CODE, E.CODE_END - E.CODE))),
                    (E.DATA, bytes(uc.mem_read(E.DATA, E.DATA_END - E.DATA)))]
            a = E.run_once(img, orig, params, ret, seed0 * 100003 + k, regions, snap)
            out(f'run {k}: {a[0]} eax {a[1]} args {a[4]}')
            for t in a[3]:
                out(f'  {t}')
            return True
        got = {}
        orig_run = E.run_once

        def run_once(*a, **kw):
            if kw.get('cover'):
                got['cover'] = kw['cover']
            return orig_run(*a, **kw)
        E.run_once = run_once
        ok = orig_check(img, obj, text, f, runs, seed0, verbose, out)
        if uncovered and 'cover' in got:
            lo, hi, seen = got['cover']
            ins = [i.address for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(img.le.read(lo, hi - lo), lo)]
            spans, cur = [], None
            for a in ins:
                if a in seen:
                    cur = None
                elif cur is None:
                    cur = [a, a, 1]
                    spans.append(cur)
                else:
                    cur[1] = a
                    cur[2] += 1
            out('not executed: ' + ', '.join(f'{x:06x}-{y:06x}({n})' for x, y, n in spans))
        return ok

    E.LAZY = '--nolazy' not in sys.argv
    E.setup_world, E.arg_value, E.check = setup_world, arg_value, check
    sys.argv = ['equiv.py'] + [a for i, a in enumerate(sys.argv[1:], 1) if a not in ('--uncovered', '--plain', '--ptr', '--nolazy', '--fuzz')
                              and sys.argv[i - 1] != '--ptr']
    E.main()


if __name__ == '__main__':
    main()
