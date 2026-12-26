/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 u;
    f32 v;
} Uv;

extern vu0_q *D_00221270;
extern struct {
    s32 *colors;
    Uv *uvs;
} ribbon_strip_colors;
extern vu0_q camera_position;
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern s32 color_mix(s32, s32, f32);
extern void matrix_cofactor(vu0_q *, const vu0_q *);
extern void matrix_make_rotation_z(vu0_q *, f32);

/* A vector turned by three rows. */
static __inline__ vu0_q turned_by(vu0_q v, const vu0_q *m, s32 *acc) {
    return vu0_turn_acc(v, m, *acc);
}

/* A point turned and moved by a matrix of four rows. */
static __inline__ vu0_q placed(vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q r[1];

    r[0] = vu0_turn4_row(v, m[0], m[1], m[2], m[3], *acc);
    return r[0];
}

/* The dot product of x, y and z. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector made one long. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The same, in the vector's own slot. */
static __inline__ vu0_q unit2(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* How much of the colour a point has whose normal and line of sight are given. */
static __inline__ f32 facing(vu0_q normal, vu0_q sight, f32 start, f32 slope) {
    return (fabs_asm(dot(normal, sight)) - start) * slope;
}

/* v with x and z set to a point of the unit circle and y to 0. */
static __inline__ vu0_q on_circle(vu0_q v, f32 angle) {
    f32 pair[2];
    f32 x, z;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    x = pair[0];
    z = pair[1];
    return vu0_set_xyz(v, vu0_join(vu0_pair_mixed(x, 0.0f), vu0_pair_mixed(z, 0.0f)));
}

/* Stores a point turned and moved by a matrix of four rows. */
static __inline__ void place_at(vu0_q *to, vu0_q v, const vu0_q *m, s32 *acc) {
    vu0_q r[1];

    r[0] = vu0_turn4_row(v, m[0], m[1], m[2], m[3], *acc);
    *to = r[0];
}

/* Stores a point. */
static __inline__ void keep(vu0_q *to, vu0_q v) {
    const vu0_q *from = &v;

    *to = *from;
}

/* Draws a sphere, or a cap of one, under a matrix as strips from the pole down, up to ten rings. The colour depends on how
 * squarely a point faces the camera; a negative count draws the rings without the fade from ring to ring. */
void draw_sphere(void *context, vu0_q *matrix, s32 texture, f32 scroll, s32 color, s32 rings, s32 blend_mode, f32 facing_start, f32 facing_slope) {
    vu0_q turned[3];
    vu0_q spin[3];
    vu0_q pos;
    vu0_q place;
    vu0_q normal;
    vu0_q sight;
    f32 step;
    f32 fade;
    f32 fade_step;
    f32 angle;
    s32 faded;
    s32 i;
    s32 acc;
    f32 amount;
    s32 vertex_count;
    s32 left;
    s32 whole;
    s32 tint;
    f32 one;
    f32 turn;
    vu0_q level;

    vertex_count = 22;
    matrix_cofactor(turned, matrix);
    vu0_transpose3(turned, turned);
    step = 0.31415927f;
    gs_set_texture(&D_00221270, texture);
    gs_set_blend_mode(&D_00221270, blend_mode, 1, 1);
    switch (blend_mode) {
    case 0:
    case 1:
    case 5:
    case 9:
        faded = color & ~0xFFFFFF;
        break;
    default:
        faded = color & 0xFFFFFF;
        break;
    }
    whole = (s32)scroll;
    scroll = scroll - (f32)whole + 7.0f;

    pos = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0x3F800000));
    {
        s32 shade;

        place = vu0_to_quad(placed(pos, matrix, &acc));
        normal = turned_by(pos, turned, &acc);
        level = unit(normal);
        sight = vu0_sub_xyz(vu0_from_quad(place), camera_position);
        sight = unit(sight);
        amount = facing(level, sight, facing_start, facing_slope);
        amount = fmin_asm(amount, 1.0f);
        amount = amount < 0.0f ? 0.0f : amount;
        shade = color_mix(faded, color, amount);
        for (i = 0; i < vertex_count; i++) {
            ribbon_strip_colors.uvs[i].u = (f32)((i / 2) & 1);
            if ((i ^ 1) & 1) {
                keep(&D_00221270[i], place);
                ribbon_strip_colors.colors[i] = shade;
                ribbon_strip_colors.uvs[i].v = scroll;
            }
        }
    }
    matrix_make_rotation_z(spin, 0.62831855f);
    if (rings < 0) {
        fade_step = 0.0f;
        rings = -rings;
    } else {
        fade_step = 1.0f / (f32)rings;
    }
    fade = 0.0f;
    if (rings > 10) {
        rings = 10;
    }
    i = rings;
    angle = fade;
    while (i != 0) {
        {
            left = i - 1;
            angle += step;
            fade += fade_step;
            pos = on_circle(pos, angle);
            tint = color_mix(color, faded, fade);
            scroll -= 1.0f;
            for (i = 1; i < vertex_count; i += 2) {
                place_at(&D_00221270[i], pos, matrix, &acc);
                one = 1.0f;
                normal = turned_by(pos, turned, &acc);
                normal = unit2(normal);
                sight = vu0_sub_xyz(D_00221270[i], camera_position);
                sight = unit2(sight);
                turn = fabs_asm(dot(normal, sight));
                amount = (turn - facing_start) * facing_slope;
                amount = amount > one ? one : amount;
                amount = amount < 0.0f ? 0.0f : amount;
                ribbon_strip_colors.colors[i] = color_mix(faded, tint, amount);
                ribbon_strip_colors.uvs[i].v = scroll;
                pos = vu0_turn_self(pos, spin);
            }
            draw_buffers_submit(&D_00221270, vertex_count, 1, 1);
            i = left;
        }
        if (i == 0) {
            break;
        }
        {
            left = i - 1;
            angle += step;
            fade += fade_step;
            pos = on_circle(pos, angle);
            tint = color_mix(color, faded, fade);
            scroll -= 1.0f;
            for (i = 0; i < vertex_count; i += 2) {
                place_at(&D_00221270[i], pos, matrix, &acc);
                one = 1.0f;
                normal = turned_by(pos, turned, &acc);
                normal = unit2(normal);
                sight = vu0_sub_xyz(D_00221270[i], camera_position);
                sight = unit2(sight);
                turn = fabs_asm(dot(normal, sight));
                amount = (turn - facing_start) * facing_slope;
                amount = amount > one ? one : amount;
                amount = amount < 0.0f ? 0.0f : amount;
                ribbon_strip_colors.colors[i] = color_mix(faded, tint, amount);
                ribbon_strip_colors.uvs[i].v = scroll;
                pos = vu0_turn_self(pos, spin);
            }
            draw_buffers_submit(&D_00221270, vertex_count, 1, 1);
            i = left;
        }
    }
}
