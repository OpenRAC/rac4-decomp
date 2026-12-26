#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x14];
    f32 speed;
    f32 stepX, stepY;
    u8 pad20[0x18];
    f32 swing;
    s32 period;
    f32 corners[4][2];
} Vars;

extern s32 game_frame_count;
extern f32 frame_delta_seconds;
extern f32 water_volume_corner_scroll_directions[][2];

/* The fraction of a number. */
static __inline__ f32 fraction(f32 x) {
    return x - (s32)x;
}

/* Scrolls the four texture corners, each in its own direction, and lets them swing to and fro; only the fraction of
 * each coordinate is kept. */
void water_volume_scroll_corners(void *moby, Vars *vars) {
    s32 vf15;
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 *way = water_volume_corner_scroll_directions[i];
        f32 *corner = vars->corners[i];
        f32 x, y, step;
        f32 pair[2];

        step = frame_delta_seconds * vars->speed;
        x = fraction(corner[0] + (way[0] * step + vars->stepX));
        y = fraction(corner[1] + (way[1] * step + vars->stepY));
        corner[0] = x;
        corner[1] = y;
        if (vars->swing != 0.0f) {
            vu0_sin_cos(((f32)(game_frame_count % vars->period) / (f32)vars->period - 0.5f) * 2.0f * 3.14159274f, pair, vf15);
            x = fraction(x + way[0] * vars->swing * pair[1]);
            y = fraction(y + way[1] * vars->swing * pair[0]);
            corner[0] = x;
            corner[1] = y;
        }
    }
}
