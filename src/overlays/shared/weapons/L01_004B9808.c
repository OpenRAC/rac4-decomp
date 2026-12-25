/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad00[0x10];
    f32 f10;
    f32 f14;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

extern s32 quad_corners[2];
extern s32 draw_camera[2];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void func_004FE1B8(vu0_q *, f32);
extern void func_L01_004B99D0(f32 *, f32 *, s32, s32);
extern u32 func_L01_004B9AB0(s32, u32);
extern u32 func_L01_004B9B48(s32, u32);
extern void func_L01_00555320(void *, vu0_q *, void (*)(f32 *, f32 *, s32, s32), u32 (*)(s32, u32), s32, s32, f32);

/* The product of two matrices of three rows, w cleared. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    s32 acc;
    vu0_q x = vu0_turn_row_clear(a[0], b, acc);
    vu0_q y = vu0_turn_row_clear(a[1], b, acc);
    vu0_q z = vu0_turn_row_clear(a[2], b, acc);

    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* Draws the two rings of a moby, each turned by its own angle; the second one is wider and thinner. */
void func_L01_004B9808(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q turn[3];
    vu0_q first[4];
    vu0_q second[4];

    gs_set_texture(quad_corners, 0x16);
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    func_004FE1B8(turn, vars->f10);
    multiply(first, turn, moby->fC0);
    first[3] = moby->f10;
    func_L01_00555320(draw_camera, first, func_L01_004B99D0, func_L01_004B9AB0, 4, 0x10, 0.0f);
    func_004FE1B8(turn, vars->f14);
    multiply(second, turn, moby->fC0);
    second[3] = moby->f10;
    {
        vu0_q thin = vu0_const_x(0x3F666666);

        second[0] = vu0_scale_xyz(second[0], vu0_const_x(0x40000000));
        second[1] = vu0_scale_xyz(second[1], thin);
        second[2] = vu0_scale_xyz(second[2], thin);
    }
    func_L01_00555320(draw_camera, second, func_L01_004B99D0, func_L01_004B9B48, 4, 0x10, 0.0f);
}
