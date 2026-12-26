/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 registers[4];
} Quad;

typedef struct {
    s32 timer;
} Data;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Data *data;
    u8 padB0[0xF0 - 0xB0];
    f32 angle;
} Moby;

s32 artillery_marker_frames = 0;
s32 artillery_marker_texture = 0;
f32 artillery_marker_radius = 0.0f;
extern s32 quad_corners;
extern f32 artillery_marker_uvs[][2];
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void artillery_marker_set_corners_l05(Data *, Quad *, f32, f32);
extern void quad_set_blended_color(Quad *, u32, u32, f32);
extern void quad_set_color(Quad *, u32);

/* Returns the vector (0, 0, 0, 1). */
static __inline__ vu0_q unit_w(void) {
    vu0_q v;
    __asm__("vmove.xyzw %0, $vf0" : "=j"(v));
    return v;
}

/* Writes the 4 by 4 identity matrix. */
static __inline__ void unit_matrix(vu0_q *matrix) {
    vu0_q w = unit_w();
    vu0_q z = vu0_rotate_lanes(w);
    vu0_q y = vu0_rotate_lanes(z);
    vu0_q x = vu0_rotate_lanes(y);

    matrix[3] = w;
    matrix[2] = z;
    matrix[1] = y;
    matrix[0] = x;
}

/* Draws the object's textured quad: while it charges up, two spinning copies fade in, flash and settle into the steady one. */
void artillery_marker_draw_l05(Moby *moby) {
    Quad quad;
    vu0_q matrix[4];
    Data *data;
    f32 t;
    f32 blend;
    f32 rest;
    s32 left;
    s32 i;

    for (left = 3; left != -1; left--) {
    }
    data = moby->data;
    if (moby->state < 3) {
        return;
    }
    if (moby->state == 3) {
        t = 1.0f - (f32)data->timer / (f32)artillery_marker_frames;
    } else {
        t = 1.0f;
    }
    unit_matrix(matrix);
    quad.registers[1] = texture_cache_get_tex0(artillery_marker_texture, 1);
    quad.registers[2] = 0xFF9000000260UL;
    quad.registers[3] = 0x8000000048UL;
    quad.registers[0] = 0;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = artillery_marker_uvs[i][0];
        quad.uv[i][1] = artillery_marker_uvs[i][1];
    }
    switch (moby->state) {
    case 3:
        if (t >= 0.0f && t < 0.5f) {
            blend = (t - 0.0f) * 2.0f;
            quad_set_blended_color(&quad, 0x20C03030, 0x80C03030, blend);
            rest = 1.0f - blend;
            artillery_marker_set_corners_l05(data, &quad, artillery_marker_radius + rest * artillery_marker_radius * 0.5f, moby->angle + rest * 0.7853981852531433f);
            gfx_draw_textured_quad(&quad_corners, &quad, matrix, 0);
            artillery_marker_set_corners_l05(data, &quad, artillery_marker_radius - rest * artillery_marker_radius * 0.5f, moby->angle + rest * -0.7853981852531433f);
            gfx_draw_textured_quad(&quad_corners, &quad, matrix, 0);
        }
        if (t >= 0.5f && t < 0.9f) {
            blend = (t - 0.5f) / 0.3999999761581421f;
            quad_set_blended_color(&quad, 0x6000F0F0, 0x0000F0F0, blend);
            artillery_marker_set_corners_l05(data, &quad, artillery_marker_radius + blend * artillery_marker_radius * 0.05f, moby->angle);
            gfx_draw_textured_quad(&quad_corners, &quad, matrix, 0);
        }
        if (t >= 0.5f && t < 1.0f) {
            blend = (t - 0.5f) * 2.0f;
            quad_set_blended_color(&quad, 0x80800080, 0x04F00060, blend);
            artillery_marker_set_corners_l05(data, &quad, artillery_marker_radius + blend * artillery_marker_radius * 0.25f, moby->angle + blend * 0.2617993950843811f);
            gfx_draw_textured_quad(&quad_corners, &quad, matrix, 0);
            artillery_marker_set_corners_l05(data, &quad, artillery_marker_radius - blend * artillery_marker_radius * 0.25f, moby->angle + blend * -0.2617993950843811f);
            gfx_draw_textured_quad(&quad_corners, &quad, matrix, 0);
        }
        if (t >= 0.5f && t < 0.7f) {
            quad_set_blended_color(&quad, 0x102040D0, 0x802050F0, (t - 0.5f) / 0.19999998807907104f);
            artillery_marker_set_corners_l05(data, &quad, artillery_marker_radius, moby->angle);
            gfx_draw_textured_quad(&quad_corners, &quad, matrix, 0);
        }
        if (t < 0.7f) {
            break;
        }
    case 4:
    case 5:
        quad_set_color(&quad, 0x802050F0);
        artillery_marker_set_corners_l05(data, &quad, artillery_marker_radius, moby->angle);
        gfx_draw_textured_quad(&quad_corners, &quad, matrix, 0);
        break;
    }
}
