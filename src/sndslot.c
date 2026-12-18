/* SC3.EXE 0x654E0-0x65B8F: music_enabled, sound_enabled, voice_enabled, purge_music_buffer,
   purge_sample_buffer, audio_slot_find, audio_slot_free, audio_slot_alloc, music_sequence_size,
   music_sequence_load, voice_dir_lookup, voice_record_field, sample_load, audio_slot_prepare,
   music_volume, set_music_volume, music_play_with_trigger, music_set_playing_volume,
   music_set_sequence_volume, music_preload, music_preload_list, music_select. */
#include "sound.h"

char music_enabled(void)
{
    return music_on;
}

char sound_enabled(void)
{
    return sound_on;
}

char voice_enabled(void)
{
    return voice_on;
}

int purge_music_buffer(void *p)
{
    struct audio_slot *s;
    unsigned i;

    for (s = audio_slot_pool, i = 0; i < 16; i++, s++)
        if (s->kind == 1 && s->state != 3 && p == s->data) {
            audio_slot_free(s);
            return 1;
        }
    return 0;
}

int purge_sample_buffer(void *p)
{
    struct audio_slot *s;
    unsigned i;

    for (s = audio_slot_pool, i = 0; i < 16; i++, s++)
        if (s->kind == 2 && s->state != 3 && p == s->data && !s->locked) {
            audio_slot_free(s);
            return 1;
        }
    return 0;
}

struct audio_slot *audio_slot_find(int kind, short id)
{
    struct audio_slot *s, *p;
    unsigned i;

    for (p = audio_slot_pool, i = 0; i < 16; i++, p++) {
        s = p;
        if (kind == s->kind && (id == s->id || id == -1 || id == -2 && s->state == 3))
            return s;
    }
    return 0;
}

void audio_slot_free(struct audio_slot *s)
{
    if (s == 0)
        return;
    if (s->state) {
        switch (s->kind) {
        case 1:
            music_stop(s->id);
            free(s->data);
            break;
        case 2:
            sfx_stop(s->id);
            mem_free(s->data);
            break;
        }
        s->data = 0;
        s->size = 0;
    }
    s->age = 0;
    s->kind = 0;
    s->state = 0;
    s->locked = 0;
    s->id = 0;
    s->volume = 0;
}

struct audio_slot *audio_slot_alloc(void)
{
    struct audio_slot *s, *best;
    unsigned i;
    int oldest;

    for (i = 0; i < 16; i++)
        if (!audio_slot_pool[i].locked)
            audio_slot_pool[i].age++;
    best = 0;
    oldest = 0;
    for (i = 0; i < 16; i++) {
        s = &audio_slot_pool[i];
        if (s->age > oldest && s->state != 3) {
            best = s;
            oldest = audio_slot_pool[i].age;
        }
    }
    audio_slot_free(best);
    return best;
}

int music_sequence_size(short n)
{
    if (!mdi_driver_installed)
        return 0;
    return music_bank_size(n);
}

void music_sequence_load(struct audio_slot *s)
{
    void *p;

    p = music_bank_load_sequence(music_bank_handle, s->id);
    if (p) {
        s->data = p;
        s->size = music_bank_size(s->id);
        s->state = 2;
    }
}

unsigned voice_dir_lookup(short n)
{
    if (dig_driver_installed && n >= 0 && n < voice_count)
        return voice_dir[n];
    return 0;
}

int voice_record_field(short n)
{
    struct voice_rec r;
    unsigned off;

    off = voice_dir_lookup(n);
    if (off == 0)
        return 0;
    seek_handle(sound_bank_handle, off, 0);
    if ((unsigned)read_handle(sound_bank_handle, (char *)&r, sizeof(r)) < 1)
        return 0;
    return r.length;
}

void sample_load(struct audio_slot *s)
{
    struct voice_rec r;
    int size;
    unsigned *h;
    char *p;
    void *packed;
    unsigned off;

    off = voice_dir_lookup(s->id);
    if (off == 0)
        return;
    seek_handle(sound_bank_handle, off, 0);
    if ((unsigned)read_handle(sound_bank_handle, (char *)&r, sizeof(r)) < 1)
        return;
    size = r.length + 0x2C;
    h = mem_alloc(size);
    if (h == 0)
        return;
    mem_set_owner(h, 0x12);
    mem_lock(h);
    p = (char *)*h;
    memcpy(p, r.wav, 0x2C);
    p += 0x2C;
    if (r.format == 0) {
        read_handle(sound_bank_handle, p, r.length);
    } else {
        packed = malloc(r.packed);
        if (packed == 0) {
            mem_free(h);
            return;
        }
        ptr_set_owner(packed, 0x12);
        if ((unsigned)read_handle(sound_bank_handle, packed, r.packed) < r.packed) {
            free(packed);
            mem_free(h);
            return;
        }
        adpcm_decode_block(packed, p, r.packed, r.format);
        free(packed);
    }
    mem_unlock(h);
    s->data = h;
    s->state = 2;
    s->size = size;
}

struct audio_slot *audio_slot_prepare(unsigned kind, short id, int load)
{
    struct audio_slot *s;

    s = audio_slot_find(kind, id);
    if (s) {
        s->age = 0;
        if (s->state == 4) {
            s->state = 2;
        } else if (s->kind == 2 && s->state == 3) {
            AIL_stop_sample(s->handle);
            AIL_release_sample_handle(s->handle);
            s->handle = 0;
            s->state = 2;
            mem_unlock(s->data);
        }
    } else {
        s = audio_slot_alloc();
        if (s == 0)
            return 0;
        s->state = 1;
        s->kind = kind;
        s->id = id;
    }
    if (load && s->state == 1) {
        switch (kind) {
        case 1:
            music_sequence_load(s);
            break;
        case 2:
            sample_load(s);
            break;
        }
    }
    return s;
}

unsigned char music_volume(void)
{
    return music_level;
}

unsigned char set_music_volume(unsigned char v)
{
    if (!music_on)
        return 0;
    music_level = v < 0x7F ? v : 0x7F;
    AIL_set_XMIDI_master_volume(mdi_driver, music_level);
    return music_level;
}

void music_play_with_trigger(short n, void *fn)
{
    struct audio_slot *s;

    if (!music_on)
        return;
    music_current = n;
    s = music_start();
    if (s && s->state == 3)
        AIL_register_trigger_callback(s->handle, fn);
}

void music_set_playing_volume(short n, unsigned char v)
{
    struct audio_slot *s;

    if (!music_on)
        return;
    s = audio_slot_find(1, n);
    if (s && s->state == 3)
        AIL_set_sequence_volume(s->handle, v < 0x7F ? v : 0x7F, 0);
}

void music_set_sequence_volume(short n, unsigned char v, int ms)
{
    struct audio_slot *s;

    if (!music_on)
        return;
    s = audio_slot_find(1, n);
    if (s)
        AIL_set_sequence_volume(s->handle, v < 0x7F ? v : 0x7F, ms);
}

void music_preload(short n)
{
    if (music_on)
        audio_slot_prepare(1, n, 1);
}

void music_preload_list(short *list, int n)
{
    int i;

    if (!music_on)
        return;
    for (i = 0; i < n; i++)
        audio_slot_prepare(1, list[i], 1);
}

void music_select(short n)
{
    if (music_on)
        music_current = n;
}
