#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void flush_cache(s32);
extern s32 snd_queue_command_50(u32 word0, u32 word1, u32 word2, u32 word3, u32 word4);
extern void screen_fade_to_black(s32, s32);
extern void fill_words(void *p, s32 v, s32 n);
extern void message_stop_playback(void);
extern void audio_stop_all(s32 wait);
extern s32 audio_group_fade_levels[];
extern u8 sound_system[];
extern s16 D_00206990[];
extern s32 D_00221E00;
extern s32 movie_data_size;
extern s32 movie_subtitle_file_entry;
extern s32 movie_language;
extern s32 D_00221E10;
extern s32 movie_saved_music_track;

/* Stops sound, stores a five-word request, switches to state 4, runs the request to completion
   and then sets the six screen alpha values to 0x400. */
void tip_movie_load(s32 start, s32 size, s32 entry, s32 language, s32 special) {
    sound_system[0x43] |= 8;
    snd_queue_command_50(2, 0, 0, 0, 0);
    flush_cache(0);
    D_00221E00 = start;
    movie_data_size = size;
    movie_subtitle_file_entry = entry;
    movie_language = language;
    D_00221E10 = special;
    screen_fade_to_black(4, 1);
    movie_saved_music_track = D_00206990[0];
    audio_stop_all(1);
    fill_words(audio_group_fade_levels, 0x400, 0x18);
    message_stop_playback();
}
