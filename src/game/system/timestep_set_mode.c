/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/system/timestep_set_mode.c, with the US names. */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 game_settings[];
extern f32 frame_time_scale;
extern f32 hero_motion_rate_scale;
extern f32 D_0021DDF0;
extern f32 seconds_per_frame;
extern f32 seconds_per_frame_squared;
extern f32 seconds_per_frame_cubed;
extern s32 D_0021DE00;
extern f32 frame_delta_seconds;

/* Sets the game's time step constants for one of four modes: the speed scale 1, 1.2, 2 or 4, and
   the matching seconds per frame (1/60, 1/50, 1/30, 1/15), along with its square and other
   derived constants. */
void timestep_set_mode(s32 mode) {
    game_settings[0] = mode;
    if (mode == 0) {
        frame_time_scale = 1.0f;
        hero_motion_rate_scale = 1.0f;
        D_0021DDF0 = 1.0f;
        seconds_per_frame = 0.0166666675f;
        seconds_per_frame_squared = 0.000277777785f;
        seconds_per_frame_cubed = 4.62962953e-06f;
        D_0021DE00 = 5;
        frame_delta_seconds = 0.0166666675f;
    } else if (mode == 1) {
        frame_time_scale = 1.20000005f;
        hero_motion_rate_scale = 1.44000006f;
        D_0021DDF0 = 0.833333313f;
        seconds_per_frame = 0.0200000014f;
        seconds_per_frame_squared = 0.000400000019f;
        seconds_per_frame_cubed = 7.99999998e-06f;
        D_0021DE00 = 6;
        frame_delta_seconds = 0.0199999996f;
    } else if (mode == 2) {
        frame_time_scale = 2.0f;
        hero_motion_rate_scale = 2.0f;
        D_0021DDF0 = 2.0f;
        seconds_per_frame = 0.0333333351f;
        seconds_per_frame_squared = 0.00111111114f;
        seconds_per_frame_cubed = 3.70370362e-05f;
        D_0021DE00 = 10;
        frame_delta_seconds = 0.0333333351f;
    } else if (mode == 3) {
        frame_time_scale = 4.0f;
        hero_motion_rate_scale = 4.0f;
        D_0021DDF0 = 4.0f;
        seconds_per_frame = 0.0666666701f;
        seconds_per_frame_squared = 0.00444444455f;
        seconds_per_frame_cubed = 0.00029629629f;
        D_0021DE00 = 20;
        frame_delta_seconds = 0.0666666701f;
    }
}
