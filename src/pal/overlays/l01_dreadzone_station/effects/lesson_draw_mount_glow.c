/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q row[4];
    u8 pad[0x40];
} Frame;

typedef struct {
    u8 pad0[0xC];
    s32 frame;
    u8 pad10[0x54];
    s32 age;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Frame *level_cuboids;
extern s32 game_frame_count;
extern vu0_q camera_position[];
extern s32 quad_corners;
extern s32 draw_camera;
s32 lesson_mount_glow_spin_period = 0x64;
s32 lesson_mount_glow_texture_id = 0x20;
s32 lesson_mount_glow_max_alpha = 0x40;
f32 lesson_mount_glow_near_distance = 52.0f;
f32 lesson_mount_glow_far_distance = 64.0f;
extern s32 effect_sphere_is_visible(s32 *, const vu0_q *, f32, f32);
extern s32 lerp_int(s32, s32, f32);
extern void gs_set_texture_pal(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_disc_rim_band(void *, const vu0_q *, s32, s32, f32, f32, s32, f32, s32, s32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The same beside an integer division, whose remainder waits in HI. */
static __inline__ f32 distance_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Copies the three rows of a basis and gives the matrix a unit fourth row. */
static __inline__ void copy_basis(vu0_q *out, const vu0_q *rows) {
    out[0] = rows[0];
    out[1] = rows[1];
    out[2] = rows[2];
    vu0_store_unit(&out[3]);
}

static __inline__ void scale_row(vu0_q *row, vu0_q scale) {
    *row = vu0_scale_xyz(*row, scale);
}

/* Draws the glow of a moby's mounting point, fading with distance, while the point is on screen; it pulses with the
 * frame counter and settles back into place as it ages. */
void lesson_draw_mount_glow(Moby *moby) {
    Vars *vars = moby->vars;
    const Frame *frame = &level_cuboids[vars->frame];
    const vu0_q *position = &frame->row[3];
    vu0_q size = vu0_xy_const(0x3F800000, 0x3F800000);
    f32 radius = length_of(vu0_turn(vu0_join(size, vu0_z_const(0x3F800000)), frame->row));

    if (effect_sphere_is_visible(&draw_camera, position, lesson_mount_glow_far_distance, radius) != -1) {
        vu0_q m[4];
        vu0_q xy, offset, wide, back;
        f32 spin = (f32)-(game_frame_count % lesson_mount_glow_spin_period) / lesson_mount_glow_spin_period;
        f32 distance = distance_of(vu0_sub_xyz(camera_position[0], frame->row[3]));
        f32 fade, period;
        s32 color;

        if (distance < lesson_mount_glow_near_distance) {
            fade = 1.0f;
        } else {
            fade = (distance - lesson_mount_glow_near_distance) / (lesson_mount_glow_far_distance - lesson_mount_glow_near_distance);
            fade = fade > 1.0f ? 1.0f : fade;
            fade = fade < 0.0f ? 0.0f : fade;
            fade = 1.0f - fade;
        }
        color = (lerp_int(0, lesson_mount_glow_max_alpha, fade) << 24) | 0x2020C0;
        gs_set_texture_pal(&quad_corners, lesson_mount_glow_texture_id);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        xy = vu0_xy_const(0x3E19999A, 0xBE99999A);
        offset = vu0_join(xy, vu0_z_const(0));
        copy_basis(m, frame->row);
        m[3] = vu0_add_xyz(frame->row[3], offset);
        wide = vu0_const_x(0x3FE66666);
        scale_row(&m[0], wide);
        scale_row(&m[1], wide);
        scale_row(&m[2], vu0_const_x(0x40C00000));
        xy = vu0_xy_const(0, 0);
        back = vu0_join(xy, vu0_z_const(0xC0C00000));
        period = 100.0f;
        m[3] = vu0_add_xyz(m[3], vu0_scale_xyz(back, vu0_float_x(1.0f - vars->age / period)));
        draw_disc_rim_band(&draw_camera, m, color, 0, spin, 0.0f, 0x10, 1.0f, 0, 1);
    }
}
