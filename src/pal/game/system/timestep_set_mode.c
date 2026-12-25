#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 D_00171DB8[];
extern f32 frame_time_scale;
extern f32 D_0021DE74;
extern f32 D_0021DE78;
extern f32 seconds_per_frame;
extern f32 seconds_per_frame_squared;
extern f32 D_0021DE84;
extern s32 D_0021DE88;
extern f32 D_0021DE8C;

/* Sets the game's time step constants for one of four modes: the speed scale 1, 1.2, 2 or 4, and
   the matching seconds per frame (1/60, 1/50, 1/30, 1/15), along with its square and other
   derived constants. */
void timestep_set_mode(s32 mode) {
    D_00171DB8[0] = mode;
    if (mode == 0) {
        frame_time_scale = 1.0f;
        D_0021DE74 = 1.0f;
        D_0021DE78 = 1.0f;
        seconds_per_frame = 0.0166666675f;
        seconds_per_frame_squared = 0.000277777785f;
        D_0021DE84 = 4.62962953e-06f;
        D_0021DE88 = 5;
        D_0021DE8C = 0.0166666675f;
    } else if (mode == 1) {
        frame_time_scale = 1.20000005f;
        D_0021DE74 = 1.44000006f;
        D_0021DE78 = 0.833333313f;
        seconds_per_frame = 0.0200000014f;
        seconds_per_frame_squared = 0.000400000019f;
        D_0021DE84 = 7.99999998e-06f;
        D_0021DE88 = 6;
        D_0021DE8C = 0.0199999996f;
    } else if (mode == 2) {
        frame_time_scale = 2.0f;
        D_0021DE74 = 2.0f;
        D_0021DE78 = 2.0f;
        seconds_per_frame = 0.0333333351f;
        seconds_per_frame_squared = 0.00111111114f;
        D_0021DE84 = 3.70370362e-05f;
        D_0021DE88 = 10;
        D_0021DE8C = 0.0333333351f;
    } else if (mode == 3) {
        frame_time_scale = 4.0f;
        D_0021DE74 = 4.0f;
        D_0021DE78 = 4.0f;
        seconds_per_frame = 0.0666666701f;
        seconds_per_frame_squared = 0.00444444455f;
        D_0021DE84 = 0.00029629629f;
        D_0021DE88 = 20;
        D_0021DE8C = 0.0666666701f;
    }
}
