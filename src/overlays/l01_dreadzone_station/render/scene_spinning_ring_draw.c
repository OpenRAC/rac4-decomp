/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x9F];
    vu0_q basis[3];
} Moby;

extern Moby *D_0023F7F0[];
extern s32 game_frame_count;
extern vu0_q camera_position[];
extern s32 quad_corners;
extern s32 draw_camera;
s32 scene_ring_spin_period = 0x78;
s32 scene_ring_texture_id = 0x20;
s32 scene_ring_max_alpha = 0x40;
f32 scene_ring_fade_near = 52.0f;
f32 scene_ring_fade_far = 64.0f;
f32 scene_ring_fade = 1.0f;
extern s32 effect_sphere_is_visible(s32 *, vu0_q *, f32, f32);
extern s32 lerp_int(s32, s32, f32);
extern void gs_set_texture(void *, s32);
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

/* Draws the spinning ring around the object when it is in view, fainter with the distance to the camera. */
void scene_spinning_ring_draw(void) {
    Moby *moby = D_0023F7F0[0];
    vu0_q *position = &moby->position;
    vu0_q size = vu0_xy_const(0x3F800000, 0x3F800000);
    f32 radius = length_of(vu0_turn(vu0_join(size, vu0_z_const(0x3F800000)), moby->basis));

    if (effect_sphere_is_visible(&draw_camera, position, scene_ring_fade_far, radius) != -1) {
        vu0_q m[4];
        vu0_q xy, offset, wide;
        f32 spin = (f32)-(game_frame_count % scene_ring_spin_period) / scene_ring_spin_period;
        f32 distance = distance_of(vu0_sub_xyz(camera_position[0], moby->position));
        f32 fade;
        s32 color;

        if (distance < scene_ring_fade_near) {
            fade = 1.0f;
        } else {
            fade = (distance - scene_ring_fade_near) / (scene_ring_fade_far - scene_ring_fade_near);
            fade = fade > 1.0f ? 1.0f : fade;
            fade = fade < 0.0f ? 0.0f : fade;
            fade = 1.0f - fade;
        }
        color = (lerp_int(0, scene_ring_max_alpha, fade) << 24) | 0x2020C0;
        if (moby->state >= 12) {
            scene_ring_fade -= 0.02f;
        }
        gs_set_texture(&quad_corners, scene_ring_texture_id);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        xy = vu0_xy_const(0x3E19999A, 0xBE99999A);
        offset = vu0_join(xy, vu0_z_const(0));
        copy_basis(m, moby->basis);
        m[3] = vu0_add_xyz(moby->position, offset);
        wide = vu0_const_x(0x3FE66666);
        scale_row(&m[0], wide);
        scale_row(&m[1], wide);
        scale_row(&m[2], vu0_const_x(0x40C00000));
        draw_disc_rim_band(&draw_camera, m, color, 0, spin, 0.0f, 0x10, 1.0f, 0, 1);
    }
}
