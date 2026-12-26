/* cflags: @divpad -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef union { vu0_q q; f32 f[4]; } Center;

extern s32 water_area_count[];
extern s32 D_00221E6C[];
extern Center water_height_map_circle;
extern s32 water_surface_at(f32, f32, f32, f32 *);


static __inline__ s32 inRange(vu0_q pos)
{
    vu0_q saved[2];
    vu0_q d;

    d = vu0_sub_xyz(pos, water_height_map_circle.q);
    d = vu0_sum_xy(vu0_square(d));
    d = vu0_sqrt(d, saved);
    return vu0_read_x(d) < vu0_lane_w(water_height_map_circle.q);
}

static __inline__ void setUp(vu0_q *normal)
{
    union { vu0_q q; f32 x; } t;
    vu0_q up = vu0_rotated_axis();

    *normal = up;
    t.q = up;
}

/* Returns the surface height at pos, setting the normal straight up when it is the flat surface or pos itself. */
f32 water_surface_height(vu0_q pos, vu0_q *normal)
{
    f32 height;

    if (water_area_count[0] != 0) {
        height = vec_z(pos);
        if (water_surface_at(vec_x(pos), vec_y(pos), vec_z(pos), &height) != 0) {
            return height;
        }
    }
    if (D_00221E6C[0] != 0) {
        if (fabs_asm(vec_z(pos) - vec_z(water_height_map_circle.q)) < 0.5f) {
            if ((u8)inRange(pos)) {
                if (normal != 0) {
                    setUp(normal);
                }
                return vu0_lane_z(water_height_map_circle.q);
            }
        }
    }
    if (normal != 0) {
        setUp(normal);
    }
    return vec_z(pos);
}
