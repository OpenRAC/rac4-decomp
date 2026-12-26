/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    u64 zero;
    u64 texture;
    u64 clamp;
    u64 primitive;
} Quad;

typedef struct {
    vu0_q start;
    vu0_q end;
    u8 pad20[0x38 - 0x20];
    f32 age;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern vu0_q camera_position[];
extern u8 quad_corners[4];
extern f32 pulse_beam_quad_uvs[4][2];
s32 D_002210D8 = 0x30;
u32 pulse_beam_color = 0x60FF1010;
extern f32 rand_range_signed(f32, f32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);

/* Copies a vector. */
static __inline__ void set(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* A vector scaled to a length; saved[0] keeps the squared length. A zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length, vu0_q *saved) {
    vu0_q out;
    vu0_q r, product, weight, sum;
    s32 acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    sum = vu0_sum_acc(product, weight, acc);
    r = v;
    saved[0] = sum;
    if (vu0_resize_test(length, sum, q)) {
        vu0_resize_product(out, r, q);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* The same, for the side at the far end of the beam. */
static __inline__ vu0_q resized_at_end(vu0_q v, f32 length, vu0_q *saved) {
    register vu0_q out __asm__("vf2"); /* FAKEMATCH: a pin; the result conflicts with no other VU register, so global-alloc takes $vf1. */
    vu0_q r, product, weight, sum;
    s32 acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    sum = vu0_sum_acc(product, weight, acc);
    r = v;
    saved[0] = sum;
    if (vu0_resize_test(length, sum, q)) {
        vu0_resize_product(out, r, q);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* The difference of two points. */
static __inline__ void set_difference(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* Draws a beam between two points as two strips that face the camera: a wide one in the beam's colour and a narrow bright
 * one. Both flicker in width and shrink after the first 32 frames. The empty loop is the constructor of the corners. */
void pulse_beam_draw(Moby *moby) {
    Quad quad;
    vu0_q saved[2];
    vu0_q view, wide_start, wide_end, core_view, core_start, core_end;
    vu0_q side, line;
    Vars *vars;
    f32 width;
    s32 i, n;

    for (n = 3; n != -1; n--) {
    }
    vars = moby->vars;
    width = 0.65f;
    if (32.0f < vars->age) {
        f32 frames = 6.0f;
        width = (1.0f - (vars->age - 32.0f) / frames) * 0.65f;
        width = width < 0.001f ? 0.001f : width;
    }
    line = vu0_sub_xyz(vars->start, vars->end);
    side = vu0_sub_xyz(vars->start, camera_position[0]);
    set_difference(&view, &vars->end, &camera_position[0]);
    side = vu0_cross_xyz(side, vu0_copy(line), side);
    {
        vu0_q scaled = resized(side, (rand_range_signed(0.1f, 0.3f) + 0.65f) * width, saved);
        set(&wide_start, &scaled);
    }
    side = vu0_cross_xyz(view, line, view);
    {
        vu0_q scaled = resized_at_end(side, (rand_range_signed(0.1f, 0.3f) + 0.65f) * width, saved);
        set(&wide_end, &scaled);
    }
    quad.texture = texture_cache_get_tex0(0x3E, 1);
    quad.clamp = 0xFF9000000260;
    quad.primitive = ((u64)D_002210D8 << 32) | 0x48;
    quad.zero = 0;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = pulse_beam_color;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = pulse_beam_quad_uvs[i][0];
        quad.uv[i][1] = pulse_beam_quad_uvs[i][1];
    }
    quad.v[0] = vu0_sub_xyz(vars->start, wide_start);
    quad.v[1] = vu0_add_xyz(vars->start, wide_start);
    quad.v[2] = vu0_sub_xyz(vars->end, wide_end);
    quad.v[3] = vu0_add_xyz(vars->end, wide_end);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    line = vu0_sub_xyz(vars->start, vars->end);
    side = vu0_sub_xyz(vars->start, camera_position[0]);
    set_difference(&core_view, &vars->end, &camera_position[0]);
    side = vu0_cross_xyz(side, line, side);
    {
        vu0_q scaled = resized(side, (rand_range_signed(0.05f, 0.15f) + 0.325f) * width, saved);
        set(&core_start, &scaled);
    }
    side = vu0_cross_xyz(core_view, line, core_view);
    {
        vu0_q scaled = resized_at_end(side, (rand_range_signed(0.05f, 0.15f) + 0.325f) * width, saved);
        set(&core_end, &scaled);
    }
    quad.texture = texture_cache_get_tex0(0x3F, 1);
    quad.clamp = 0xFF9000000260;
    quad.primitive = ((u64)D_002210D8 << 32) | 0x48;
    quad.zero = 0;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = 0x60DDDDDD;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = pulse_beam_quad_uvs[i][0];
        quad.uv[i][1] = pulse_beam_quad_uvs[i][1];
    }
    quad.v[0] = vu0_sub_xyz(vars->start, core_start);
    quad.v[1] = vu0_add_xyz(vars->start, core_start);
    quad.v[2] = vu0_sub_xyz(vars->end, core_end);
    quad.v[3] = vu0_add_xyz(vars->end, core_end);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
}
