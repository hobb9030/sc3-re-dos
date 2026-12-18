/* SC3.EXE 0x66630-0x66A5A: sfx_set_params, sfx_is_playing, sfx_stop, ail_mem_alloc,
   ail_mem_free, ail_mem_alloc_lock, ail_mem_free_lock, ail_alloc_real, ail_free_real,
   dpmi_lock_region, dpmi_unlock_region, ail_vmm_lock, ail_vmm_unlock, ail_file_read,
   ail_file_size. */
#include "sound.h"

void sfx_set_params(short n, int rate, int volume, int pan)
{
    struct audio_slot *s;

    if (!sound_on)
        return;
    s = audio_slot_find(2, n);
    if (s == 0)
        return;
    if (rate > 0)
        AIL_set_sample_playback_rate(s->handle, rate);
    if (volume >= 0) {
        if (volume >= 0x7F)
            volume = 0x7F;
        s->volume = volume;
        AIL_set_sample_volume(s->handle, (sound_level * s->volume + 0x7F) >> 7);
    }
    if (pan >= 0)
        AIL_set_sample_pan(s->handle, pan);
}

int sfx_is_playing(short n)
{
    struct audio_slot *s;

    if (sound_on && (s = audio_slot_find(2, n)) != 0 && s->handle && (AIL_sample_status(s->handle) & 4))
        return 1;
    return 0;
}

void sfx_stop(short n)
{
    struct audio_slot *s;
    unsigned i;

    if (!dig_driver_installed)
        return;
    for (i = 0; i < 16; i++) {
        s = &audio_slot_pool[i];
        if (s->kind == 2 && (n == s->id || n == -1 || n == -2) && s->state == 3) {
            AIL_stop_sample(s->handle);
            AIL_release_sample_handle(s->handle);
            s->handle = 0;
            s->state = 4;
            mem_unlock(s->data);
        }
    }
}

void *ail_mem_alloc(int size)
{
    void *p;

    p = low_alloc(size);
    if (p)
        ptr_set_owner(p, 0x10);
    return p;
}

void ail_mem_free(void *p)
{
    free(p);
}

void *__cdecl ail_mem_alloc_lock(unsigned size)
{
    void *p;

    p = ail_alloc_fn(size);
    if (p)
        ail_vmm_lock(p, size);
    return p;
}

void __cdecl ail_mem_free_lock(void *p, unsigned size)
{
    if (p) {
        ail_vmm_unlock(p, size);
        ail_free_fn(p);
    }
}

int __cdecl ail_alloc_real(unsigned paras, void **ptr, unsigned *seg)
{
    void *p;

    p = low_alloc(paras << 4);
    if (p == 0)
        return 0;
    ptr_set_owner(p, 0x10);
    *seg = ((unsigned)p >> 4 & 0xFFFF) << 16;
    *ptr = p;
    return 1;
}

void __cdecl ail_free_real(void *p)
{
    free(p);
}

int __cdecl dpmi_lock_region(char *a, char *b)
{
    union REGS r, o;
    char *lo, *hi;
    unsigned n;

    lo = a < b ? a : b;
    hi = a > b ? a : b;
    n = hi - lo + 1;
    r.x.eax = 0x600;
    r.x.ebx = (unsigned)lo >> 16;
    r.x.ecx = (unsigned)lo & 0xFFFF;
    r.x.esi = n >> 16;
    r.x.edi = n & 0xFFFF;
    int386(0x31, &r, &o);
    return o.x.cflag == 0;
}

int __cdecl dpmi_unlock_region(char *a, char *b)
{
    union REGS r, o;
    char *lo, *hi;
    unsigned n;

    lo = a < b ? a : b;
    hi = a > b ? a : b;
    n = hi - lo + 1;
    r.x.eax = 0x601;
    r.x.ebx = (unsigned)lo >> 16;
    r.x.ecx = (unsigned)lo & 0xFFFF;
    r.x.esi = n >> 16;
    r.x.edi = n & 0xFFFF;
    int386(0x31, &r, &o);
    return o.x.cflag == 0;
}

void __cdecl ail_vmm_lock(void *p, unsigned size)
{
    dpmi_lock_region(p, (char *)p + size);
}

void __cdecl ail_vmm_unlock(void *p, unsigned size)
{
    dpmi_unlock_region(p, (char *)p + size);
}

void *__cdecl ail_file_read(char *name, void *buf)
{
    long len;
    void *p;
    int fh;

    len = ail_file_size(name);
    if (len == -1)
        return 0;
    p = buf == 0 ? ail_alloc_fn(len) : buf;
    if (p == 0)
        return 0;
    fh = open_handle(name, dat_0abee4);
    if (fh == 0) {
        ail_free_fn(p);
        return 0;
    }
    if (read_handle(fh, p, len) != len) {
        ail_free_fn(p);
        return 0;
    }
    close_handle(fh);
    return p;
}

long __cdecl ail_file_size(char *name)
{
    int fh;
    long len;

    fh = open_handle(name, dat_0abee4);
    if (fh == 0)
        return -1;
    len = handle_length(fh);
    close_handle(fh);
    return len;
}
