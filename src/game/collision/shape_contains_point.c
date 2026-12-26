/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u16 kind;
    u8 pad2[0xA];
    s32 index;
} NavShape;

extern s32 level_cuboids;
extern s32 level_spheres;
extern s32 level_cylinders;
extern s32 view_contains_point(s32, vu0_q *, vu0_q *);
extern s32 point_in_spline_xy(vu0_q, s32, s32);

static __inline__ f32 square(vu0_q v) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ f32 flat_square(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* Whether a point lies in a shape: a box, a ball or a tube, of size 1 in its own axes, or an area with a border. */
s32 shape_contains_point(NavShape *shape, vu0_q *point, vu0_q *local) {
    s32 shape_tables[4] = { 0, level_cuboids, level_spheres, level_cylinders };

    if (shape->kind < 4) {
        s32 inside = view_contains_point(shape_tables[shape->kind] + (shape->index << 7), point, local);
        vu0_q place;

        if (shape->kind == 1) {
            return inside;
        }
        if (shape->kind == 2) {
            inside = 1;
            if (!(square(*local) < 1.0f)) {
                inside = 0;
            }
            return inside;
        }
        inside = 0;
        place = *local;
        if (fabs_asm(vec_z(place)) < 1.0f && flat_square(place) < 1.0f) {
            inside = 1;
        }
        return inside;
    }
    return point_in_spline_xy(*point, shape->index, 0);
}
