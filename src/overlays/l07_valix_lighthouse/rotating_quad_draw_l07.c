/* cflags: -mvu0-use-vf0-vf9 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q axes[3];
} Moby;

extern vu0_q *quad_corners;
extern s32 *quad_colors;
extern f32 *quad_uvs;
extern vu0_q rotating_quad_corner_offsets[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/* One row of a matrix from three floats, with 0 in w. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of the turn about x, y and z. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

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
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The product of two matrices of three rows. */
static __inline__ void times_axes(vu0_q *m, const vu0_q *axes) {
    vu0_q x = axes[0];
    vu0_q y = axes[1];
    vu0_q z = axes[2];
    s32 acc;

    m[0] = vu0_turn_row(m[0], x, y, z, acc);
    m[1] = vu0_turn_row(m[1], x, y, z, acc);
    m[2] = vu0_turn_row(m[2], x, y, z, acc);
}

/* Degrees to radians. */
static __inline__ f32 radians(f32 degrees) {
    degrees *= 0.017453292f; return degrees;
}

/* Draws a flat picture three times at a moby, turned by -20, 100 and 220 degrees about its own axes. */
void rotating_quad_draw_l07(Moby *moby) {
    s32 i, j;
    f32 pitch = 0.0f;
    f32 yaw;

    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 0xD);
    quad_colors[0] = 0xFF000000;
    quad_colors[1] = 0xFF000000;
    quad_colors[2] = 0x80000000;
    quad_colors[3] = 0x80000000;
    quad_uvs[0] = 0.0f;
    quad_uvs[1] = 0.0f;
    quad_uvs[2] = 0.0f;
    quad_uvs[3] = 1.0f;
    quad_uvs[4] = 1.0f;
    quad_uvs[5] = 0.0f;
    quad_uvs[6] = 1.0f;
    quad_uvs[7] = 1.0f;
    for (i = 0; i < 3; i++) {
        vu0_q m[3];
        f32 angle[4];

        if (i == 0) {
            yaw = radians(-20.0f);
        } else if (i == 1) {
            yaw = radians(100.0f);
        } else {
            yaw = radians(220.0f);
        }
        angle[0] = pitch;
        angle[1] = 0.0f;
        angle[2] = yaw;
        angle[3] = 0.0f;
        euler_basis(m, angle);
        times_axes(m, moby->axes);
        for (j = 0; j < 4; j++) {
            vu0_q p = vu0_add_xyz(vu0_turn_xyz(rotating_quad_corner_offsets[j], m), moby->position);

            p = vu0_add_x(p, vu0_const_x(0));
            p = vu0_add_y(p, vu0_const_x(0));
            quad_corners[j] = vu0_add_z(p, vu0_const_x(0));
        }
        draw_buffers_submit(&quad_corners, 4, 1, 1);
    }
}
