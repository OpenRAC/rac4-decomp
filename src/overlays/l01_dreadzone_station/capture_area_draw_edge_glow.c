/* cflags: -ffast-math  @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x6C];
    s32 group;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x20];
    s32 *cuboids;
    u8 pad24[0xC];
} Group;

typedef struct {
    u8 pad0[0x20];
    Group groups[1];
} GroupTable;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    f32 u, v;
} Place;

extern GroupTable *level_areas;
extern Cuboid *level_cuboids;
extern s32 draw_camera[2];
extern vu0_q camera_position[];
extern s32 game_frame_count;
extern vu0_q *quad_corners;
extern s32 *quad_colors;
extern f32 *quad_uvs;

f32 capture_area_glow_rise_height = 3.0f;
f32 capture_area_glow_drop_height = 1.5f;
f32 capture_area_glow_side_texture_length = 8.0f;
f32 capture_area_glow_rise_texture_span = -0.4f;
f32 capture_area_glow_drop_texture_span = 0.4f;
s32 capture_area_glow_scroll_frames = 0x78;
s32 capture_area_glow_texture_id = 0x20;
s32 capture_area_glow_max_alpha = 0x40;
f32 capture_area_glow_fade_start_distance = 52.0f;
f32 capture_area_glow_fade_end_distance = 64.0f;
extern vu0_q D_003AB760[];
vu0_q *capture_area_glow_corners_ptr = D_003AB760;

extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern s32 lerp_int(s32, s32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/* A vector turned by three axes. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *axes) {
    s32 acc;

    return vu0_turn_acc(v, axes, acc);
}

/* A quadword from its two halves. */
static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The length of a vector; its root stands apart from the division behind it. */
static __inline__ f32 distance_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Puts a point of a cuboid, given in its own axes, in the world. */
static __inline__ void put_point(vu0_q *out, vu0_q p, Cuboid *cuboid) {
    *out = vu0_turn_point(p, cuboid->axes, cuboid->position);
}

/* The z axis, from the unit w. */
static __inline__ vu0_q up_axis(vu0_q unit) {
    vu0_q r[1];

    r[0] = vu0_rotate_lanes(unit);
    return r[0];
}

/* Draws a glow round the edge of a cuboid: a strip of four sides that fades out upwards and one that fades out downwards. It is
 * weaker far from the camera and its texture scrolls. */
void capture_area_draw_edge_glow(Moby *moby) {
    Cuboid *cuboid = &level_cuboids[level_areas->groups[moby->vars->group].cuboids[0]];

    if (effect_sphere_is_visible(draw_camera, &cuboid->position, capture_area_glow_fade_end_distance,
                      length(turned(pack(vu0_xy_const(0x3F800000, 0x3F800000), vu0_z_const(0x3F800000)), cuboid->axes))) != -1) {
        f32 scroll = (f32)(game_frame_count % capture_area_glow_scroll_frames) / (f32)capture_area_glow_scroll_frames;
        f32 distance = distance_of(vu0_sub_xyz(camera_position[0], cuboid->position));
        f32 fade;
        s32 color;
        s32 i, n, count;
        f32 step;
        vu0_q unit;

        if (distance < capture_area_glow_fade_start_distance) {
            fade = 1.0f;
        } else {
            fade = (distance - capture_area_glow_fade_start_distance) / (capture_area_glow_fade_end_distance - capture_area_glow_fade_start_distance);
            fade = fade > 1.0f ? 1.0f : fade;
            fade = fade < 0.0f ? 0.0f : fade;
            fade = 1.0f - fade;
        }
        color = (lerp_int(0, capture_area_glow_max_alpha, fade) << 24) | 0x2020C0;
        gs_set_texture(&quad_corners, capture_area_glow_texture_id);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        n = 4;
        step = capture_area_glow_side_texture_length;
        for (i = 0; i < 4; i++) {
put_point(&quad_corners[i * 2], capture_area_glow_corners_ptr[i], cuboid);
            quad_colors[i * 2] = color;
            quad_uvs[i * 4] = step * (f32)i + -8.0f;
            quad_uvs[i * 4 + 1] = scroll;
        }
        count = (n + 1) * 2;
        quad_corners[n * 2] = quad_corners[0];
        quad_colors[n * 2] = quad_colors[0];
        *(Place *)&quad_uvs[n * 4] = *(Place *)&quad_uvs[n * 4 - 4];
        quad_uvs[n * 4] += step;
        unit = vu0_unit_r();
        for (i = 0; i < 4; i++) {
            vu0_q up = up_axis(unit);

            up = vu0_scale_xyz(up, vu0_load_x(capture_area_glow_rise_height));
            quad_corners[i * 2 + 1] = vu0_add_xyz(quad_corners[i * 2], up);
            quad_colors[i * 2 + 1] = color & 0xFFFFFF;
            quad_uvs[i * 4 + 2] = quad_uvs[i * 4];
            quad_uvs[i * 4 + 3] = quad_uvs[i * 4 + 1] + capture_area_glow_rise_texture_span;
        }
        quad_corners[n * 2 + 1] = quad_corners[1];
        quad_colors[n * 2 + 1] = quad_colors[1];
        *(Place *)&quad_uvs[n * 4 + 2] = *(Place *)&quad_uvs[n * 4 - 2];
        quad_uvs[n * 4 + 2] += step;
        draw_buffers_submit(&quad_corners, count, 1, 1);
        unit = vu0_unit_r();
        for (i = 0; i < 4; i++) {
            vu0_q up = up_axis(unit);

            up = vu0_scale_xyz(up, vu0_load_x(capture_area_glow_drop_height));
            quad_corners[i * 2 + 1] = vu0_sub_xyz(quad_corners[i * 2], up);
            quad_colors[i * 2 + 1] = color & 0xFFFFFF;
            quad_uvs[i * 4 + 2] = quad_uvs[i * 4];
            quad_uvs[i * 4 + 3] = quad_uvs[i * 4 + 1] + capture_area_glow_drop_texture_span;
        }
        quad_corners[n * 2 + 1] = quad_corners[1];
        quad_colors[n * 2 + 1] = quad_colors[1];
        *(Place *)&quad_uvs[n * 4 + 2] = *(Place *)&quad_uvs[n * 4 - 2];
        quad_uvs[n * 4 + 2] += step;
        draw_buffers_submit(&quad_corners, count, 1, 1);
    }
}
