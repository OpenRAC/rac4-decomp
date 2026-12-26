/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

s32 pad_idle_frames = 0;
extern void *first_player_pad[];
extern s32 game_frame_count;
extern s32 play_time_frames;

/* Count frames in `pad_idle_frames` while the entry at `first_player_pad` has all five float fields zero; bump two counters. */
void play_time_tick_with_pad_idle(void) {
    u8 *temp_v1;

    temp_v1 = first_player_pad[0];
    if (*(s32 *)(temp_v1 + 0x1A0) != 0) {
        pad_idle_frames = 0;
    } else if (*(f32 *)(temp_v1 + 0x108) != 0.0f) {
        pad_idle_frames = 0;
    } else if (*(f32 *)(temp_v1 + 0x10C) != 0.0f) {
        pad_idle_frames = 0;
    } else if (*(f32 *)(temp_v1 + 0x100) != 0.0f) {
        pad_idle_frames = 0;
    } else if (*(f32 *)(temp_v1 + 0x104) != 0.0f) {
        pad_idle_frames = 0;
    } else {
        pad_idle_frames = pad_idle_frames + 1;
    }
    game_frame_count = game_frame_count + 1;
    play_time_frames = play_time_frames + 1;
}
