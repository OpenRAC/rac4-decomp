/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

extern f32 artillery_marker_corner_signs[][2];
extern f32 math_cos(f32);
extern f32 math_sin(f32);

/* Writes the four corners of a flat quad centered on the point at +0x20 of the data, scaled by
   `scale` and turned by `angle`. */
void artillery_marker_set_corners_l05(u8 *data, vu0_q *corners, f32 scale, f32 angle) {
    f32 c = math_cos(angle);
    f32 s = math_sin(angle);
    s32 i;

    for (i = 0; i < 4; i++) {
        f32 x = artillery_marker_corner_signs[i][0];
        f32 y = artillery_marker_corner_signs[i][1];
        {
            vu0_q p = *(vu0_q *)(data + 0x20);
            f32 dx = (x * c - y * s) * scale;
            f32 dy = (y * c + x * s) * scale;
            *corners = p;
            *corners = p = vu0_add_x(p, vu0_float_x(dx));
            *corners = vu0_add_y(p, vu0_float_x(dy));
        }
        corners++;
    }
}
