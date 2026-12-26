/* cflags: @stackargs @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/game_data.h"

/* A place in a texture or on the screen. */
typedef struct {
    f32 x, y;
} Place;

/* What a strip is drawn from: its points, their colours, their places in the texture, and a list to work in. The list
 * holds the rim's points and, behind them, where they are on the screen. */
extern vu0_q *D_00221270;
extern u32 *ribbon_strip_colors;
extern Place *ribbon_strip_uvs;
extern vu0_q *D_0022127C;

extern void view_project_point_to_screen(vu0_q, Place *);
extern void matrix_make_rotation_x(vu0_q *, f32);
extern void view_project_points(vu0_q *, Place *, s32);
extern f32 lerp_float(f32, f32, f32);
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);

void draw_screen_warp_disc(void *unused, const vu0_q *place, s32 count, f32 zoom, f32 angle, u32 rim_color, u32 middle_color, u32 rim_color2, u32 middle_color2, s32 texture, s32 texture2) STACK_ARGS;

/* The smaller one of two numbers. */
static __inline__ s32 smaller(s32 a, s32 b) {
    return b <= a ? b : a;
}

/* The three rows of a turn by three angles. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    vu0_q lanes, xy;
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* Draws a disc of count segments at a place, seen through the screen: two layers with a texture and two colours each,
 * the first stretched from the middle of the disc on the screen by zoom. angle turns the disc round its axis. */
void draw_screen_warp_disc(void *unused, const vu0_q *place, s32 count, f32 zoom, f32 angle, u32 rim_color, u32 middle_color, u32 rim_color2, u32 middle_color2, s32 texture, s32 texture2) {
    vu0_q frame[4];
    vu0_q turn[3];
    vu0_q world[4];
    Place middle, half;
    vu0_q angles;
    s32 segments, length;
    vu0_q *rim;
    Place *seen;
    vu0_q centre, spoke;
    s32 i;
    s32 second = 66; /* the pair with which the second layer starts */

    frame[0] = place[0];
    frame[1] = place[1];
    frame[2] = place[2];
    frame[3] = place[3];
    segments = smaller(64, count);
    if (segments < 3) {
        return;
    }
    angles = vu0_zero();
    angles = vu0_set_x(angles, vu0_float_x(angle));
    length = segments * 2 + 1;
    rim = D_0022127C;
    seen = (Place *)&rim[length];
    euler_rows(turn, (f32 *)&angles);
    {
        vu0_q x = frame[0], y = frame[1], z = frame[2];
        s32 acc;

        world[0] = vu0_turn_row(turn[0], x, y, z, acc);
        world[1] = vu0_turn_row(turn[1], x, y, z, acc);
        world[2] = vu0_turn_row(turn[2], x, y, z, acc);
        world[3] = frame[3];
    }
    centre = vu0_add_xyz(world[3], world[0]);
    view_project_point_to_screen(centre, &middle);
    {
        vu0_q step[3];
        s32 k;

        spoke = vu0_join(vu0_pair_const_q(0, 0x3F800000), vu0_pair_const_q(0, 0x3F800000));
        matrix_make_rotation_x(step, -6.2831855f / (f32)segments);
        for (k = 0; k <= segments; k++) {
            vu0_q point[1];
            s32 acc;

            point[0] = vu0_turn4_row(spoke, world[0], world[1], world[2], world[3], acc);
            rim[k] = point[0];
            spoke = vu0_turn4_row(spoke, step[0], step[1], step[2], vu0_unit_r(), acc);
        }
    }
    view_project_points(rim, seen, segments + 1);
    {
        Place *places, *places2;
        u32 *colors, *colors2;
        vu0_q *points;

        places = ribbon_strip_uvs;
        colors = ribbon_strip_colors;
        points = D_00221270;
        places2 = &places[second * 2];
        colors2 = &colors[second * 2];

        for (i = 0; i <= segments; i++) {
            points[0] = centre;
            points[1] = rim[i];
            colors[0] = middle_color;
            colors[1] = rim_color;
            places[1] = seen[i];
            if (i == 0) {
                places[0].x = middle.x;
                places[0].y = middle.y;
            } else {
                half.x = (places[-1].x + places[1].x) * 0.5f;
                half.y = (places[-1].y + places[1].y) * 0.5f;
                places[0].x = lerp_float(middle.x, half.x, zoom);
                places[0].y = lerp_float(middle.y, half.y, zoom);
            }
            colors2[0] = middle_color2;
            colors2[1] = rim_color2;
            places2[0].x = 0.5f;
            places2[0].y = 1.0f;
            places2[1].x = i & 1;
            places2[1].y = 0.0f;
            points += 2;
            colors += 2;
            colors2 += 2;
            places2 += 2;
            places += 2;
        }
    }
    gs_set_texture(&D_00221270, texture);
    gs_set_blend_mode(&D_00221270, 8, 4, 1);
    draw_arrays_submit(&D_00221270, length, &D_00221270[1], &ribbon_strip_colors[second * 2 + 1], &ribbon_strip_uvs[second * 2 + 1], 1, 1);
    gs_set_texture(&D_00221270, texture2);
    gs_set_blend_mode(&D_00221270, 10, 2, 1);
    draw_arrays_submit(&D_00221270, length, &D_00221270[1], &ribbon_strip_colors[1], &ribbon_strip_uvs[1], 1, 1);
}
