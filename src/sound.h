/* Music, sound effects and voice through Miles AIL 3.5, SC3.EXE 0x64C50-0x66A5B.
   Music is XMIDI from the music bank (GM.XMI), effects and voices come from the sound
   bank (VOCDATA on the CD): a directory of offsets, records of 0x32 bytes, ADPCM or PCM
   data. Loaded music and effects live in 16 slots (audio_slot_pool), reused oldest first;
   the memory manager may purge them (owners 0x11 music, 0x12 samples). */
#ifndef SOUND_H
#define SOUND_H

#include <stdio.h>
#include <string.h>
#include <i86.h>

#pragma pack(1)
struct audio_slot {                 /* 0x16 bytes */
    unsigned short age;             /* +0x00: grows while the slot is not playing */
    short kind;                     /* +0x02: 1 music, 2 sample */
    unsigned char state;            /* +0x04: 0 free, 2 loaded, 3 playing */
    char locked;                    /* +0x05: playing, not to be purged */
    short id;                       /* +0x06: sequence or sound number */
    int handle;                     /* +0x08: AIL sequence or sample handle */
    void *data;                     /* +0x0C: music: memory; sample: movable handle */
    int size;                       /* +0x10 */
    unsigned short volume;          /* +0x14: volume of an effect when it started */
};

struct io_parms {                   /* AIL IO_PARMS, 0x18 bytes */
    short io, irq, dma_8_bit, dma_16_bit;
    long reserved[4];
};

struct voice_rec {                  /* a record of the sound bank, 0x32 bytes */
    unsigned short format;          /* +0x00: 0 PCM, else the ADPCM kind */
    int packed;                     /* +0x02: size in the bank */
    char wav[0x28];                 /* +0x06: RIFF/WAVE header ... */
    int length;                     /* +0x2E: ... whose last field is the size of the data */
};
#pragma pack()

extern char mdi_driver_installed, dig_driver_installed, voice_available;
extern char music_on, sound_on, voice_on;
extern unsigned char music_level, sound_level, voice_level;
extern int music_bank_handle;
extern int sound_bank_handle;
extern int voice_count;
extern unsigned *voice_dir;
extern void *voice_buf[2];
extern unsigned voice_buf_size, voice_remaining;

#pragma pack(1)
struct voice_stream {               /* 6 bytes */
    int sample;
    unsigned short decoder;
};
#pragma pack()
extern struct voice_stream voice_streams[4];
extern struct audio_slot audio_slot_pool[16];
extern int mdi_driver, dig_driver;
extern short music_current;
extern void *(*ail_alloc_fn)(unsigned size);
extern void (*ail_free_fn)(void *p);

int  cd_find(int pref);
int  cd_drive_get(void);
void delay_ticks(int n);
int  open_asset_file(int kind, int n);
unsigned file_read_word(int fh);
int  file_read(int fh, void *buf, unsigned n);
void file_close(int fh);
void close_handle(int n);
int  read_handle(int n, char *buf, int count);
int  seek_handle(int n, long pos, int how);
int  free(void *p);
int  mem_free(unsigned *h);
void music_bank_close(void);
int  music_bank_size(int n);
void *music_bank_load_sequence(int bank, int n);

unsigned *mem_alloc(int size);
void mem_set_owner(unsigned *h, int owner);
void ptr_set_owner(void *p, int owner);
int  mem_lock(unsigned *h);
int  mem_unlock(unsigned *h);
void *malloc(unsigned size);
int  adpcm_decode_block(void *src, void *dst, int n, unsigned short kind);

int __cdecl AIL_allocate_sample_handle(int driver);
int __cdecl AIL_init_sample(int h);
int __cdecl AIL_set_sample_volume(int h, int volume);
int __cdecl AIL_sample_buffer_ready(int h);
int __cdecl AIL_load_sample_buffer(int h, int buf, void *data, unsigned n);
int __cdecl AIL_set_preference(int n, int value);
int __cdecl AIL_set_GTL_filename_prefix(char *prefix);
int __cdecl AIL_install_MDI_INI(int *driver);
int __cdecl AIL_install_MDI_driver_file(char *name, struct io_parms *parms);
int __cdecl AIL_MDI_driver_type(int driver);
int __cdecl AIL_install_DIG_INI(int *driver);
int __cdecl AIL_install_DIG_driver_file(char *name, struct io_parms *parms);
int __cdecl AIL_stop_sample(int h);
int __cdecl AIL_sample_status(int h);
int __cdecl AIL_set_sample_file(int h, void *file, int block);
int __cdecl AIL_register_EOS_callback(int h, void *fn);
int __cdecl AIL_set_sample_loop_count(int h, int count);
int __cdecl AIL_start_sample(int h);
int __cdecl AIL_set_sample_playback_rate(int h, int rate);
int __cdecl AIL_set_sample_pan(int h, int pan);
int __cdecl AIL_release_sample_handle(int h);
int __cdecl AIL_set_XMIDI_master_volume(int driver, int volume);
int __cdecl AIL_register_trigger_callback(int seq, void *fn);
int __cdecl AIL_set_sequence_volume(int seq, int volume, int ms);
int __cdecl AIL_allocate_sequence_handle(int driver);
int __cdecl AIL_init_sequence(int seq, void *data, int track);
int __cdecl AIL_set_sequence_loop_count(int seq, int count);
int __cdecl AIL_start_sequence(int seq);
int __cdecl AIL_sequence_status(int seq);
int __cdecl AIL_stop_sequence(int seq);
int __cdecl AIL_release_sequence_handle(int seq);


char riff_setup_sample(void *hdr, int h, int *first, unsigned *len);
unsigned short adpcm_decoder_new(unsigned short kind, int size, void *data);
void *adpcm_decoder_free(unsigned short d);
int  adpcm_decode_stream(unsigned short d, unsigned n, void *dst);
int  poll_event(void);
unsigned riff_duration_ms(void *wav);
void *low_alloc(int size);
int  open_handle(char *name, char *mode);
long handle_length(int n);
extern char dat_0abee4[];           /* "rb" */
int  ini_get_fallback(char *key, int index, char *out, int outmax);
int  str_prefix_match(signed char *s, signed char *prefix);
int  atexit(void (*fn)(void));
void exit_game(int code);
char music_bank_open(int fh);
int  mem_set_purge(int n, int (*fn)(void *p));
extern int mdi_driver_type;
extern char dat_0abd0c[], dat_0abd14[], dat_0abd1c[], dat_0abd24[], dat_0abd2c[], dat_0abdf0[],
            dat_0abdf8[], dat_0abe00[], dat_0abe50[], dat_0abedc[], dat_0abee8[], dat_0abf48[],
            dat_0abf7c[], dat_0abf84[], dat_0abf8c[], dat_0abf94[], dat_0abf9c[], dat_0abff4[],
            dat_0ac084[], dat_0ac08c[], dat_0ac14c[], dat_0ac194[], dat_0ac1a0[];

/* sound.c, snd*.c, wip/sndwip.c */
void init_audio(void);
void sound_bank_close(void);
char cd_check_drive(int drive);
void shutdown_music(void);
void shutdown_audio(void);
void shutdown_sound(void);
char music_enable(char on);
char sound_enable(char on);
char music_enabled(void);
char sound_enabled(void);
char voice_enabled(void);
int purge_music_buffer(void *p);
int purge_sample_buffer(void *p);
struct audio_slot *audio_slot_find(int kind, short id);
struct audio_slot *audio_slot_alloc(void);
int music_sequence_size(short n);
void music_sequence_load(struct audio_slot *s);
int voice_record_field(short n);
void sample_load(struct audio_slot *s);
struct audio_slot *audio_slot_prepare(unsigned kind, short id, int load);
unsigned char music_volume(void);
unsigned char set_music_volume(unsigned char v);
void music_play_with_trigger(short n, void *fn);
void music_set_playing_volume(short n, unsigned char v);
void music_set_sequence_volume(short n, unsigned char v, int ms);
void music_preload(short n);
void music_preload_list(short *list, int n);
void music_select(short n);
int music_is_playing(short n);
unsigned char voice_volume(void);
unsigned char set_voice_volume(unsigned char v);
int voice_stream_open(void *hdr, int *first, unsigned *len);
void sample_stop_release(int h);
int voice_play(short n);
void voice_stop(int h);
int voice_play_blocking(short n, void (__cdecl *fn)(int h));
unsigned char sound_volume(void);
unsigned char set_sound_volume(unsigned char v);
void __cdecl sample_eos_callback(int h);
void sfx_lock(short n);
void sfx_unlock(short n);
void sfx_prepare(short n);
void sfx_prepare_list(short *list, int n);
unsigned sfx_duration_ms(short n);
void sfx_set_volume(short n, unsigned char v);
void sfx_set_params(short n, int rate, int volume, int pan);
int sfx_is_playing(short n);
void *ail_mem_alloc(int size);
void ail_mem_free(void *p);
void *__cdecl ail_mem_alloc_lock(unsigned size);
void __cdecl ail_mem_free_lock(void *p, unsigned size);
int __cdecl ail_alloc_real(unsigned paras, void **ptr, unsigned *seg);
void __cdecl ail_free_real(void *p);
int __cdecl dpmi_lock_region(char *a, char *b);
int __cdecl dpmi_unlock_region(char *a, char *b);
void __cdecl ail_vmm_lock(void *p, unsigned size);
void __cdecl ail_vmm_unlock(void *p, unsigned size);
void *__cdecl ail_file_read(char *name, void *buf);
long __cdecl ail_file_size(char *name);
char voice_enable(char on);
void voice_stream_feed(int h, void *src, unsigned n);
char voice_stream_refill(int h);
void play_sfx(short n, int loops, void *eos);
void sfx_fade(short n, unsigned char v, int ms);
struct audio_slot *music_start(void);
void music_stop(short n);
void sfx_stop(short n);
void audio_slot_free(struct audio_slot *s);
unsigned voice_dir_lookup(short n);

#endif
