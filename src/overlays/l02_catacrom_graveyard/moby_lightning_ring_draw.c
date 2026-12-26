/* cflags: -mvu0-use-vf0-vf7 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xF8 - 0x20];
    f32 yaw;
} Moby;

extern vu0_q *lightning_ring_core_vertices;
extern vu0_q *lightning_ring_glow_vertices;
extern vu0_q view_cameras[];
extern vu0_q lightning_ring_points[];
extern vu0_q lightning_ring_core_colors[];
extern vu0_q lightning_ring_glow_colors[];
extern vu0_q lightning_ring_uvs[];
extern u8 quad_corners[4];

extern f32 angle_add(f32, f32);
extern vu0_q vector_random_in_box(f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);

static __inline__ vu0_q flat_direction(vu0_q v, f32 angle, f32 speed) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(pair[1] * speed, pair[0] * speed), vu0_pair_const(0, 0)));
}

static __inline__ void place_point(vu0_q *point, s32 i, s32 last, const vu0_q *to, const vu0_q *step) {
    if (i == last) {
        *point = *to;
    } else {
        *point = vu0_add_xyz(point[-1], *step);
    }
}

static __inline__ void corner_at(vu0_q *v, vu0_q centre, f32 angle, f32 radius) {
    *v = flat_direction(*v, angle, radius);
    *v = vu0_add_xyz(centre, *v);
}

static __inline__ vu0_q side_of(vu0_q toward, vu0_q along) {
    return vu0_cross_xyz(along, toward, along);
}

/* Draws a ring of six jagged arcs of light round a moby, each a line of count points with random bends between two corners,
 * as a thin and a wide ribbon that face the camera. The corners are read before they are set, as on the disc: only their w is
 * left. */
void moby_lightning_ring_draw(Moby *moby, s32 count, f32 radius, f32 turn) {
    vu0_q centre, from, step;
    vu0_q to;
    s32 total = 0;
    s32 side;
    f32 angle, part;

    centre = moby->position;
    centre = vu0_add_z(centre, vu0_const_x(0x3EE66666));
    angle = angle_add(moby->yaw, turn);
    part = 1.0f / (count - 1);
    from = flat_direction(from, angle, radius);
    from = vu0_add_xyz(centre, from);
    for (side = 0; side < 6; side++) {
        s32 i, j, k;
        vu0_q *points = lightning_ring_points;

        corner_at(&to, centre, angle = angle_add(angle, 1.0471976f), radius);
        step = vu0_scale_xyz(vu0_sub_xyz(to, from), vu0_float_x(part));
        points[0] = from;
        for (i = 1; i < count; i++) {
            place_point(&lightning_ring_points[i], i, count - 1, &to, &step);
        }
        for (j = 1; j < count - 1; j++) {
            vu0_q bend = vector_random_in_box(0.11f);

            lightning_ring_points[j] = vu0_add_xyz(lightning_ring_points[j], bend);
        }
        for (k = 0; k < count; k++) {
            if (k != 0 || total == 0) {
                vu0_q across = side_of(vu0_sub_xyz(view_cameras[0], lightning_ring_points[k]), step);

                across = vu0_resize_at(&across, 0.02f);
                lightning_ring_core_vertices[total] = vu0_add_xyz(lightning_ring_points[k], across);
                lightning_ring_core_vertices[total + 1] = vu0_sub_xyz(lightning_ring_points[k], across);
                across = vu0_scale_lit(across, 8.0f);
                lightning_ring_glow_vertices[total] = vu0_add_xyz(lightning_ring_points[k], across);
                lightning_ring_glow_vertices[total + 1] = vu0_sub_xyz(lightning_ring_points[k], across);
                total += 2;
            }
        }
        from = to;
    }
    gs_set_blend_mode(quad_corners, 0, 1, 1);
    gs_set_texture(quad_corners, 0x2B);
    draw_arrays_submit(quad_corners, total, lightning_ring_core_vertices, lightning_ring_core_colors, lightning_ring_uvs, 1, 1);
    gs_set_texture(quad_corners, 0x2B);
    draw_arrays_submit(quad_corners, total, lightning_ring_glow_vertices, lightning_ring_glow_colors, lightning_ring_uvs, 1, 1);
}
