#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern s32 func_00454480(s32, s32, f32);

/* Returns a color that cycles through three blends over 150 frames, with the given alpha in the
   top byte. */
s32 color_cycle_get(s32 alpha)
{
    f32 phase = (f32)(game_frame_count % 150) / 150.0f;
    s32 color;
    if (phase < 0.333f) {
        color = func_00454480(0x00804020, 0x00208040, phase * 3.0f);
    } else if (phase < 0.667f) {
        color = func_00454480(0x00208040, 0x00402080, (phase - 0.333f) * 3.0f);
    } else {
        color = func_00454480(0x00402080, 0x00804020, (phase - 0.667f) * 3.0f);
    }
    color &= 0x00FFFFFF;
    return color | (alpha << 24);
}
