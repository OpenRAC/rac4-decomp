/* cflags: @divpad @stackargs -mvu0-use-vf0-vf8 -fno-rerun-loop-opt */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q points[4];
    s32 colors[4];
    f32 texcoords[4][2];
    u64 tags[4];
} Quad;

typedef struct {
    vu0_q position;
    u8 pad10[0x460];
} View;

extern s32 current_view;
extern u8 quad_corners;
extern View view_cameras[];

extern void quad_set_texture_state(Quad *, s32, s32, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern s32 color_mix(s32, s32, f32);

void shield_trail_draw(vu0_q *points, s32 total, s32 texture, s32 glow_texture, s32 end_color, s32 color, s32 glow_end_color,
                       s32 glow_color, s32 start, s32 end, s32 count, f32 width, f32 glow_width, f32 overlap) STACK_ARGS;

/* The way from the camera to one of the points. */
static __inline__ vu0_q from_camera_to(vu0_q *points, s32 i) {
    return vu0_sub_xyz(points[i], view_cameras[current_view].position);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* A point at the distance of another one, seen from the camera; one without a
   distance (the ratio's first value, 0) goes to the fallback. */
static __inline__ vu0_q at_distance(vu0_q v, f32 length, f32 other, vu0_q fallback) {
    f32 ratio = 0.0f;

    if (length != ratio) {
        ratio = other / length;
        fallback = vu0_scale_xyz(v, vu0_float_x(ratio));
    }
    return fallback;
}

/* Draws a ribbon through a ring of points, from one index to another, that turns to the camera and changes its colour on the
   way. A second, wider ribbon lies over it; its pieces overlap. The two empty loops are the constructors of the corners,
   which have nothing to do. */
void shield_trail_draw(vu0_q *points, s32 total, s32 texture, s32 glow_texture, s32 end_color, s32 color, s32 glow_end_color,
                       s32 glow_color, s32 start, s32 end, s32 count, f32 width, f32 glow_width, f32 overlap) {
    Quad quad, glow;
    vu0_q to_point, way, side, from_camera, last_from_camera, near, far, start_edge;
    s32 first, last, i, n;
    f32 step, t, length, last_length;

    for (n = 3; n != -1; n--) {
    }
    for (n = 3; n != -1; n--) {
    }
    quad_set_texture_state(&quad, texture, 1, 0x80);
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = color;
    quad.texcoords[0][0] = 0.0f;
    quad.texcoords[0][1] = 0.0f;
    quad.texcoords[1][0] = 0.0f;
    quad.texcoords[1][1] = 1.0f;
    quad.texcoords[2][0] = 1.0f;
    quad.texcoords[2][1] = 0.0f;
    quad.texcoords[3][0] = 1.0f;
    quad.texcoords[3][1] = 1.0f;
    quad_set_texture_state(&glow, glow_texture, 1, 0x80);
    glow.colors[0] = glow.colors[1] = glow.colors[2] = glow.colors[3] = glow_color;
    glow.texcoords[0][0] = 0.0f;
    glow.texcoords[0][1] = 0.0f;
    glow.texcoords[1][0] = 0.0f;
    glow.texcoords[1][1] = 1.0f;
    glow.texcoords[2][0] = 1.0f;
    glow.texcoords[2][1] = 0.0f;
    glow.texcoords[3][0] = 1.0f;
    glow.texcoords[3][1] = 1.0f;

    first = (start + 1) % total;
    to_point = from_camera_to(points, start);
    way = vu0_sub_xyz(points[first], points[start]);
    vu0_cross_onto_slot(&way, to_point);
    way = vu0_resize_slot(way, width);
    count--;
    step = 1.0f / count;
    quad.points[0] = vu0_add_xyz(points[start], way);
    quad.points[1] = vu0_sub_xyz(points[start], way);
    t = step;
    last = start;
    i = first;
    while (i != end) {
        to_point = from_camera_to(points, i);
        way = vu0_sub_xyz(points[i], points[last]);
        vu0_cross_onto_slot(&way, to_point);
        way = vu0_resize_slot(way, width);
        quad.points[2] = vu0_add_xyz(points[i], way);
        quad.points[3] = vu0_sub_xyz(points[i], way);
        quad.colors[2] = quad.colors[3] = color_mix(color, end_color, t);
        t += step;
        gfx_draw_textured_quad(&quad_corners, &quad, NULL, 0);
        last = i;
        i = (i + 1) % total;
        quad.points[0] = quad.points[2];
        quad.points[1] = quad.points[3];
        quad.colors[0] = quad.colors[1] = quad.colors[2];
    }

    i = start;
    t = step;
    last_from_camera = from_camera_to(points, i);
    i = first;
    last_length = length_of(last_from_camera);
    for (; i != end; i = (i + 1) % total) {
        vu0_q view, longer, far_edge, shift, cross;

        from_camera = from_camera_to(points, i);
        length = length_of(from_camera);
        if (last_length < length) {
            longer = at_distance(last_from_camera, last_length, length, from_camera);
            near = vu0_add_xyz(view_cameras[current_view].position, from_camera);
            far = vu0_add_xyz(view_cameras[current_view].position, longer);
        } else {
            longer = at_distance(from_camera, length, last_length, last_from_camera);
            near = vu0_add_xyz(view_cameras[current_view].position, longer);
            far = vu0_add_xyz(view_cameras[current_view].position, last_from_camera);
        }
        side = vu0_sub_xyz(far, near);
        shift = vu0_scale_xyz(side, vu0_load_x_spilled(overlap));
        far_edge = vu0_add_xyz(far, shift);
        start_edge = vu0_sub_xyz(near, shift);
        view = vu0_sub_xyz(view_cameras[current_view].position, start_edge);
        cross = vu0_cross_xyz(view, side, view);
        vu0_resize_into(side, cross, glow_width);
        glow.points[0] = vu0_add_xyz(start_edge, side);
        glow.points[1] = vu0_sub_xyz(start_edge, side);
        glow.points[2] = vu0_add_xyz(far_edge, side);
        glow.points[3] = vu0_sub_xyz(far_edge, side);
        glow.colors[2] = glow.colors[3] = color_mix(glow_color, glow_end_color, t);
        t += step;
        gfx_draw_textured_quad(&quad_corners, &glow, NULL, 0);
        last_length = length;
        last_from_camera = from_camera;
        glow.colors[0] = glow.colors[1] = glow.colors[2];
    }
    gs_set_register_cached(&quad_corners, 0x47, 0x5360B, 0);
}
