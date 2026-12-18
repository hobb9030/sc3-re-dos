/* SC3.EXE 0x64C50-0x654BF: init_audio, sound_bank_close, cd_check_drive, shutdown_music,
   shutdown_audio, shutdown_sound, music_enable, sound_enable. */
#include "sound.h"

void init_audio(void)
{
    char music[0x90], sound[0x90];
    struct io_parms parms;
    char voice[0x10], music2[8];
    struct audio_slot *s;
    unsigned i;
    int mono, bit8, dma8, n;

    if (mdi_driver_installed || dig_driver_installed)
        return;
    ini_get_fallback(dat_0abd0c, 1, music, 0x90);
    ini_get_fallback(dat_0abd0c, 2, music2, 8);
    ini_get_fallback(dat_0abd14, 1, sound, 0x90);
    ini_get_fallback(dat_0abd1c, 1, voice, 0x10);
    atexit(shutdown_audio);
    for (i = 0; i < 16; i++) {
        s = &audio_slot_pool[i];
        s->age = 0;
        s->kind = 0;
        s->state = 0;
        s->locked = 0;
        s->id = 0;
        s->handle = 0;
        s->data = 0;
        s->size = 0;
        s->volume = 0;
    }
    if (str_prefix_match((signed char *)music, (signed char *)dat_0abd24) == 0) {
        printf(dat_0abd2c);
        AIL_set_preference(0xD, 0x7F);
        AIL_set_GTL_filename_prefix(dat_0abdf0);
        if (music[0]) {
            if (ini_get_fallback(dat_0abdf8, 0, 0, 0) == 0) {
                parms.io = ini_get_fallback(dat_0abdf8, 1, 0, 0);
                parms.irq = ini_get_fallback(dat_0abdf8, 2, 0, 0);
                parms.dma_8_bit = ini_get_fallback(dat_0abdf8, 3, 0, 0);
                parms.dma_16_bit = ini_get_fallback(dat_0abdf8, 4, 0, 0);
                mdi_driver = AIL_install_MDI_driver_file(music, &parms);
            } else {
                mdi_driver = AIL_install_MDI_driver_file(music, 0);
            }
            if (mdi_driver == 0) {
                printf(dat_0abe00, music);
                exit_game(0x14);
            }
        } else {
            switch (AIL_install_MDI_INI(&mdi_driver)) {
            case 0:
                break;
            case 1:
                goto no_music;
            case 2:
                printf(dat_0abe50);
                exit_game(0x14);
            default:
                goto no_music;
            }
        }
        mdi_driver_type = AIL_MDI_driver_type(mdi_driver);
        if ((music_bank_handle = open_handle(dat_0abedc, dat_0abee4)) == 0) {
            printf(dat_0abee8, dat_0abedc);
            exit_game(0x13);
        }
        if (!music_bank_open(music_bank_handle)) {
            printf(dat_0abf48);
            exit_game(0x10);
        }
        mem_set_purge(0x11, purge_music_buffer);
        mdi_driver_installed = 1;
    }
no_music:
    if (str_prefix_match((signed char *)sound, (signed char *)dat_0abd24) == 0) {
        mono = ini_get_fallback(dat_0abf7c, 0, 0, 0) == -1;
        bit8 = ini_get_fallback(dat_0abf84, 0, 0, 0) == -1;
        dma8 = ini_get_fallback(dat_0abf8c, 0, 0, 0) == -1;
        AIL_set_preference(1, 22050);
        AIL_set_preference(7, mono);
        AIL_set_preference(8, bit8);
        AIL_set_preference(9, dma8);
        AIL_set_preference(5, 0x7F);
        if (sound[0]) {
            if (ini_get_fallback(dat_0abf94, 0, 0, 0) == 0) {
                parms.io = ini_get_fallback(dat_0abf94, 1, 0, 0);
                parms.irq = ini_get_fallback(dat_0abf94, 2, 0, 0);
                parms.dma_8_bit = ini_get_fallback(dat_0abf94, 3, 0, 0);
                parms.dma_16_bit = ini_get_fallback(dat_0abf94, 4, 0, 0);
                dig_driver = AIL_install_DIG_driver_file(sound, &parms);
            } else {
                dig_driver = AIL_install_DIG_driver_file(sound, 0);
            }
            if (dig_driver == 0) {
                printf(dat_0abf9c, sound);
                exit_game(0x14);
            }
        } else {
            switch (AIL_install_DIG_INI(&dig_driver)) {
            case 0:
                break;
            case 1:
                goto done;
            case 2:
                printf(dat_0abff4);
                exit_game(0x14);
            default:
                goto done;
            }
        }
        if ((sound_bank_handle = open_asset_file(3, cd_drive_get())) == 0) {
            if (ini_get_fallback(dat_0ac084, 0, 0, 0) != -1) {
                printf(dat_0ac08c);
                exit_game(0x13);
            }
        } else {
            voice_count = file_read_word(sound_bank_handle);
            n = voice_count * 4;
            if ((voice_dir = low_alloc(n)) == 0) {
                printf(dat_0ac14c);
                exit_game(0x10);
            }
            ptr_set_owner(voice_dir, 0x10);
            file_read(sound_bank_handle, voice_dir, n);
        }
        mem_set_purge(0x12, purge_sample_buffer);
        dig_driver_installed = 1;
        if (str_prefix_match((signed char *)voice, (signed char *)dat_0abd24) == 0) {
            n = ini_get_fallback(dat_0ac194, 1, 0, 0);
            if (n != -1) {
                if (n < 0x113A)
                    voice_buf_size = 0x113A;
                else
                    voice_buf_size = n;
            }
            voice_buf[0] = low_alloc(voice_buf_size);
            voice_buf[1] = low_alloc(voice_buf_size);
            if (voice_buf[0] == 0 || voice_buf[1] == 0) {
                printf(dat_0ac1a0);
                exit_game(0x10);
            }
            ptr_set_owner(voice_buf[0], 0x10);
            ptr_set_owner(voice_buf[1], 0x10);
            voice_available = 1;
        }
    }
done:
    music_on = mdi_driver_installed;
    sound_on = dig_driver_installed;
    voice_on = voice_available;
}

void sound_bank_close(void)
{
    file_close(sound_bank_handle);
    sound_bank_handle = 0;
}

char cd_check_drive(int drive)
{
    int i, n;

    if (cd_find(drive) == 0 || cd_drive_get() != drive)
        return 0;
    if (dig_driver_installed) {
        i = 1;
        do {
            if ((sound_bank_handle = open_asset_file(3, drive)) != 0)
                break;
            i++;
            delay_ticks(500);
        } while (i < 5);
        if (sound_bank_handle == 0)
            return 0;
        if (file_read_word(sound_bank_handle) != voice_count
                || file_read(sound_bank_handle, voice_dir, n = voice_count * 4) != n) {
            file_close(sound_bank_handle);
            sound_bank_handle = 0;
            dig_driver_installed = 0;
            sound_on = 0;
            voice_available = 0;
            voice_on = 0;
        }
    }
    return 1;
}

void shutdown_music(void)
{
    if (music_bank_handle) {
        close_handle(music_bank_handle);
        music_bank_handle = 0;
        music_bank_close();
        if (mdi_driver)
            mdi_driver = 0;
    }
    mdi_driver_installed = 0;
    music_on = 0;
}

void shutdown_audio(void)
{
    music_stop(-2);
    sfx_stop(-2);
    shutdown_music();
    shutdown_sound();
}

void shutdown_sound(void)
{
    if (sound_bank_handle) {
        close_handle(sound_bank_handle);
        sound_bank_handle = 0;
        if (voice_dir) {
            free(voice_dir);
            voice_dir = 0;
            if (dig_driver)
                dig_driver = 0;
        }
    }
    dig_driver_installed = 0;
    sound_on = 0;
    free(voice_buf[0]);
    voice_buf[0] = 0;
    free(voice_buf[1]);
    voice_buf[1] = 0;
    voice_available = 0;
    voice_on = 0;
}

char music_enable(char on)
{
    char old;

    old = music_on;
    if (on != old) {
        if (on) {
            music_on = mdi_driver_installed;
            music_start();
        } else {
            music_stop(-2);
            music_on = 0;
        }
    }
    return old;
}

char sound_enable(char on)
{
    char old;

    old = sound_on;
    if (on != old) {
        if (on) {
            sound_on = dig_driver_installed;
        } else {
            sfx_stop(-2);
            sound_on = 0;
        }
    }
    return old;
}
