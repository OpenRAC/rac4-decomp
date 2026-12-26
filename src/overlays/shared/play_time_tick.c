#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 input_idle_timeout_reached;
extern s32 save_play_time_frames;
extern s32 game_settings[];

/* Unless `input_idle_timeout_reached` is set, counts `save_play_time_frames` up by 1, or by 11 on every 50th tick while `game_settings` is set. */
void play_time_tick(void) {
    if (input_idle_timeout_reached == 0) {
        s32 v = save_play_time_frames;
        save_play_time_frames = v + 1;
        if ((v + 1) % 50 == 0 && game_settings[0] != 0) {
            save_play_time_frames = v + 11;
        }
    }
}
