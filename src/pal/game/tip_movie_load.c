#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void flush_cache(s32);
extern s32 screen_fade_to_black(s32, s32);
extern void audio_stop_all(s32), fill_words(void *, s32, s32), message_stop_playback(void);
extern u8 sound_system[];
extern s32 D_00221F00, movie_data_size, movie_language, D_00221F10, movie_saved_music_track;
extern u32 *movie_subtitle_file_entry;
extern s16 D_00206A18[];
extern u32 audio_group_fade_levels[];

/* Stops sound, stores a five-word request, switches to state 4, runs the request to completion
   and then sets the six screen alpha values to 0x400. */
void tip_movie_load(u32 offset, u32 bytes, u32 *entry, s32 mode, s32 special)
{
    sound_system[0x43] |= 8;
    snd_queue_command_50(2, 0, 0, 0, 0);
    flush_cache(0);
    D_00221F00 = offset;
    movie_data_size = bytes;
    movie_subtitle_file_entry = entry;
    movie_language = mode;
    D_00221F10 = special;
    screen_fade_to_black(4, 1);
    movie_saved_music_track = D_00206A18[0];
    audio_stop_all(1);
    fill_words(audio_group_fade_levels, 0x400, 0x18);
    message_stop_playback();
}
