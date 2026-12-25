/* cflags: @divpad -mvu0-use-vf0-vf4 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

extern s32 D_L00_00222350;
extern s32 *quad_colors;
extern f32 *D_L00_00222358;
f32 D_L00_0021E4C0[4] = {-0.5f, -0.5f, 0.5f, 0.5f};
f32 D_L00_0021E4D0[4] = {0.5f, -0.5f, 0.5f, -0.5f};
extern vu0_q D_00230380[];
f32 D_L00_0021E520 = 0.02f;
f32 D_L00_0021E524 = 0.02f;
s32 D_L00_0021E528 = 0x80F0F0F;
s32 D_L00_0021E52C = 0xFF080808;
f32 D_L00_0021E530 = -0.006f;
f32 D_L00_0021E534 = 0.0001f;

extern s32 func_L00_005BDC20(void *);
extern void func_0044DD10(void *, u64);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_0044E158(void *, s32);
extern s32 func_00472E70(s32, s32);

static inline void set_colors(s32 color)
{
    quad_colors[0] = color;
    quad_colors[1] = color;
    quad_colors[2] = color;
    quad_colors[3] = color;
}

/* Draw a band of light across the panel with the given corners, lifted a little towards the camera, and slide
   it along by the object's speed. Past the end it starts again after a random delay, during which nothing is drawn. */
void func_L00_005AE9A0(u8 *glint, vu0_q *corners, u64 texture)
{
    vu0_q normal, view, origin, a, b, sum, saved[1];
    f32 lift, facing;
    s32 acc;

    if (func_L00_005BDC20(glint + 0x33) == 0 || *(f32 *)(glint + 0x38) != 0.0f) {
        return;
    }
    if (texture != 0) {
        func_0044DD10(&D_L00_00222350, texture);
    }
    if (glint[0x31]) {
        gs_set_blend_mode(&D_L00_00222350, 0, 2, 1);
        set_colors(D_L00_0021E52C);
    } else {
        gs_set_blend_mode(&D_L00_00222350, 2, 2, 1);
        set_colors(D_L00_0021E528);
    }
    origin = corners[0];
    a = vu0_sub_xyz(corners[1], origin);
    view = vu0_sub_xyz(D_00230380[0], origin);
    b = vu0_sub_xyz(corners[2], origin);
    normal = vu0_cross_acc(a, b, a, acc);
    lift = D_L00_0021E534;
    sum = vu0_sum_acc(vu0_mul(normal, view), vu0_ones(), acc);
    saved[0] = sum;
    facing = vu0_read_x(sum);
    if (!(facing > 0.0f)) {
        lift = -lift;
    }
    normal = vu0_resize_at(&normal, lift);
    ((vu0_q *)D_L00_00222350)[0] = vu0_add_xyz(vu0_lerp_acc(corners[0], corners[1], vu0_float_x(*(f32 *)(glint + 0x34) - D_L00_0021E520), acc), normal);
    ((vu0_q *)D_L00_00222350)[1] = vu0_add_xyz(vu0_lerp_acc(corners[0], corners[1], vu0_float_x(*(f32 *)(glint + 0x34) + D_L00_0021E520), acc), normal);
    ((vu0_q *)D_L00_00222350)[2] = vu0_add_xyz(vu0_lerp_acc(corners[2], corners[3], vu0_float_x(*(f32 *)(glint + 0x34) - D_L00_0021E520), acc), normal);
    ((vu0_q *)D_L00_00222350)[3] = vu0_add_xyz(vu0_lerp_acc(corners[2], corners[3], vu0_float_x(*(f32 *)(glint + 0x34) + D_L00_0021E520), acc), normal);
    D_L00_00222358[0] = *(f32 *)(glint + 0x24) * D_L00_0021E4C0[0] + 0.5f + D_L00_0021E524;
    D_L00_00222358[2] = *(f32 *)(glint + 0x24) * D_L00_0021E4C0[1] + 0.5f + D_L00_0021E524;
    D_L00_00222358[4] = *(f32 *)(glint + 0x24) * D_L00_0021E4C0[2] + 0.5f - D_L00_0021E524;
    D_L00_00222358[6] = *(f32 *)(glint + 0x24) * D_L00_0021E4C0[3] + 0.5f - D_L00_0021E524;
    D_L00_00222358[1] = *(f32 *)(glint + 0x28) * func_00475FB0(D_L00_0021E4D0[0], D_L00_0021E4D0[1], *(f32 *)(glint + 0x34) - D_L00_0021E520) + 0.5f;
    D_L00_00222358[3] = *(f32 *)(glint + 0x28) * func_00475FB0(D_L00_0021E4D0[1], D_L00_0021E4D0[0], *(f32 *)(glint + 0x34) - D_L00_0021E520) + 0.5f;
    D_L00_00222358[5] = *(f32 *)(glint + 0x28) * func_00475FB0(D_L00_0021E4D0[2], D_L00_0021E4D0[3], *(f32 *)(glint + 0x34) - D_L00_0021E520) + 0.5f;
    D_L00_00222358[7] = *(f32 *)(glint + 0x28) * func_00475FB0(D_L00_0021E4D0[3], D_L00_0021E4D0[2], *(f32 *)(glint + 0x34) - D_L00_0021E520) + 0.5f;
    func_0044E158(&D_L00_00222350, 1);
    *(f32 *)(glint + 0x34) += D_L00_0021E530;
    if (*(f32 *)(glint + 0x34) <= D_L00_0021E520) {
        *(f32 *)(glint + 0x34) += 1.0f;
        glint[0x33] = (func_00472E70(0x3C, 0xF0) * 5 + 2) / 6;
    }
    if (*(f32 *)(glint + 0x34) >= 1.0f - D_L00_0021E520) {
        *(f32 *)(glint + 0x34) = 1.0f - D_L00_0021E520;
    }
}
