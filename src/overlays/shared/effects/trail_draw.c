/* cflags: -mvu0-use-vf0-vf3 @divpad -ffast-math -mno-split-addresses */
#include "common.h"
#include "vu0_zero.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    s8 texture;
    s8 blend_mode;
    u8 pad22[2];
    u8 f24;
    u8 pad25[3];
    f32 scroll_rate;
    u8 pad2C[0x3C - 0x2C];
    s32 f3C;
    u8 pad40[4];
    f32 max_fade_length;
    f32 fade_fraction;
} TrailStyle;

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    TrailStyle *look;
    Vec *points;
    u8 *f8;
    s32 capacity;
    s32 count;
    s32 head;
    f32 scroll;
    u8 pad1C[4];
    f32 total_length;
    f32 fade_length;
    f32 inverse_fade_length;
    f32 inverse_body_length;
    vu0_q f30;
    vu0_q f40;
} Trail;

typedef struct {
    u64 pair;
} __attribute__((packed)) Pair;

typedef struct {
    vu0_q *points;
    u32 *colors;
    Pair *uvs;
    u8 padC[4];
} Strip;

extern f32 trail_get_remaining_length(Trail *);
extern void trail_get_point_style(Trail *, s32, f32, s32 *, f32 *);
extern vu0_q trail_get_side_vector(Trail *, vu0_q, vu0_q, f32);
extern void trail_write_corners(Trail *, s32, vu0_q, vu0_q);
extern s32 trail_write_colors_uvs(Trail *, s32, s32, vu0_q *);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern Strip quad_corners;

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

/* The xyz dot product of a and b. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q weight, sum;
    f32 x;

    weight = vu0_ones();
    sum = vu0_sum_slot_xyz(vu0_mul(a, b), weight, &saved[0]);
    x = vu0_read_x(sum);
    saved[0] = sum;
    return x;
}

/* v scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The vector at v. */
static __inline__ vu0_q read(const vu0_q *v) {
    return *v;
}

/* Sets the vector at to. */
static __inline__ void put(vu0_q *to, vu0_q v) {
    *to = v;
}

/* Makes now the side of the strip. The result is below 0 if it points away from before, the last one. */
static __inline__ f32 turn_side(vu0_q *side, vu0_q now, const vu0_q *before) {
    vu0_q old = *before;

    *side = now;
    return dot(now, old);
}

/* Draws the strip that has been collected. */
static __inline__ void draw(TrailStyle *look, s32 count) {
    if (count >= 3) {
        gs_set_blend_mode(&quad_corners, look->blend_mode, 1, 1);
        gs_set_texture(&quad_corners, look->texture);
        draw_buffers_submit(&quad_corners, count, 1, 1);
    }
}

/*
 * Draws a trail as a strip of quads through its points, from the head backwards: the side vector of each point gives its two
 * corners, uv moves on with the way between the points, and a side that turns round starts a new strip from the last two corners.
 * With no way from the trail's end to its first point, width is read before it is set, as on the disc (0x54 of the frame).
 */
void trail_draw(void *unused, Trail *trail) {
    vu0_q uv[2];
    s32 color;
    f32 width;
    vu0_q direction, side, step;
    TrailStyle *look;
    Vec *point, *next;
    s32 count, i, index, n;
    f32 along, offset, far, total, rate;
    vu0_q to, move, work;

    for (n = 1; n != -1; n--) { /* the constructor of uv: two elements, nothing to do */
    }
    look = trail->look;
    count = 0;
    total = trail_get_remaining_length(trail);
    along = 0.0f;
    trail->total_length = total;
    trail->fade_length = 0.0f;
    if (look->f3C != 0) {
        trail->fade_length = total * look->fade_fraction;
        trail->fade_length = trail->fade_length > look->max_fade_length ? look->max_fade_length : trail->fade_length;
    }
    if (trail->fade_length > 0.0f) {
        trail->inverse_fade_length = 1.0f / trail->fade_length;
        trail->inverse_body_length = 1.0f / (trail->total_length - trail->fade_length);
    } else {
        trail->inverse_fade_length = 0.0f;
        trail->inverse_body_length = 1.0f / trail->total_length;
    }
    rate = look->scroll_rate;
    offset = rate > 0.0f ? trail->scroll - 7.0f : trail->scroll + 7.0f;
    uv[0] = vu0_zero_kept();
    step = vu0_zero_kept();
    work = vu0_zero_kept();
    uv[1] = work;
    if (look->f24 != 0) {
        uv[0] = vu0_set_x(uv[0], vu0_float_x(offset));
        uv[1] = vu0_set_x(uv[1], vu0_float_x(offset));
        uv[1] = vu0_set_y(uv[1], vu0_const_x(0x3F800000));
        step = vu0_set_x(vu0_zero_kept(), vu0_float_x(rate));
    } else {
        uv[1] = vu0_set_y(uv[1], vu0_float_x(offset));
        uv[0] = vu0_set_y(uv[0], vu0_float_x(offset));
        uv[1] = vu0_set_x(uv[1], vu0_const_x(0x3F800000));
        step = vu0_set_y(step, vu0_float_x(rate));
    }
    point = &trail->points[trail->head];
    work = *(vu0_q *)point;
    to = vu0_sub_xyz(trail->f30, work);
    far = length(to);
    if (far > 0.01f) {
        direction = unit_of(to);
        trail_get_point_style(trail, -1, 0.0f, &color, &width);
        along += far;
        put(&side, trail_get_side_vector(trail, direction, trail->f30, width));
        trail_write_corners(trail, 0, trail->f30, side);
        count = trail_write_colors_uvs(trail, 0, color, uv);
        move = vu0_scale_xyz(read(&step), vu0_float_x(far));
        uv[0] = vu0_add_xyz(uv[0], move);
        uv[1] = vu0_add_xyz(uv[1], move);
    } else {
        direction = trail->f40;
        side = trail_get_side_vector(trail, direction, trail->f30, width);
    }
    for (i = 1; i < trail->count; i++) {
        vu0_q before, now;

        index = (trail->head + trail->capacity - i) % trail->capacity;
        next = &trail->points[index];
        direction = *(vu0_q *)point;
        direction = vu0_sub_xyz(direction, *(vu0_q *)next);
        direction = vu0_scale_xyz(direction, vu0_float_x(1.0f / point->w));
        vu0_lerp_dead(direction, vu0_const_x(0x3F000000));
        before = side;
        trail_get_point_style(trail, index, along, &color, &width);
        now = trail_get_side_vector(trail, direction, *(vu0_q *)point, width);
        if (turn_side(&side, now, &before) < 0.0f) {
            draw(look, count);
            if (count != 0) {
                quad_corners.colors[0] = quad_corners.colors[count - 1];
                quad_corners.uvs[0] = quad_corners.uvs[count - 1];
                quad_corners.points[0] = quad_corners.points[count - 1];
                quad_corners.colors[1] = quad_corners.colors[count - 2];
                quad_corners.uvs[1] = quad_corners.uvs[count - 2];
                quad_corners.points[1] = quad_corners.points[count - 2];
                count = 2;
            }
            if (look->f24 != 0) {
                uv[0] = vu0_set_y(uv[0], vu0_float_x(1.0f - vec_y(uv[0])));
                uv[1] = vu0_set_y(uv[1], vu0_float_x(1.0f - vec_y(uv[1])));
            } else {
                uv[0] = vu0_set_x(uv[0], vu0_float_x(1.0f - vec_x(uv[0])));
                uv[1] = vu0_set_x(uv[1], vu0_float_x(1.0f - vec_x(uv[1])));
            }
        }
        trail_write_corners(trail, count, *(vu0_q *)point, now);
        count = trail_write_colors_uvs(trail, count, color, uv);
        move = vu0_scale_xyz(step, vu0_load_x(point->w));
        uv[0] = vu0_add_xyz(uv[0], move);
        uv[1] = vu0_add_xyz(uv[1], move);
        along += point->w;
        point = next;
    }
    if (trail->count >= 2) {
        trail_get_point_style(trail, index, along, &color, &width);
        side = trail_get_side_vector(trail, direction, *(vu0_q *)next, width);
        trail_write_corners(trail, count, *(vu0_q *)next, side);
        count = trail_write_colors_uvs(trail, count, color, uv);
    }
    draw(look, count);
}
