/* cflags: @divpad -mvu0-use-vf0-vf4 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern s32 D_00222250;
extern s32 *D_00222254;
extern f32 *D_00222258;
f32 D_0021E440[4] = {-0.5f, -0.5f, 0.5f, 0.5f};
f32 D_0021E450[4] = {0.5f, -0.5f, 0.5f, -0.5f};
extern vu0_q D_L00_0022CA80[];
f32 D_0021E4A0 = 0.02f;
f32 D_0021E4A4 = 0.02f;
s32 D_0021E4A8 = 0x80F0F0F;
s32 D_0021E4AC = 0xFF080808;
f32 D_0021E4B0 = -0.005f;
f32 D_0021E4B4 = 0.0001f;

extern s32 func_L00_005BCA48(void *);
extern void func_0044D668(void *, u64);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern f32 lerp_float(f32, f32, f32);
extern void draw_buffers_submit_quad(void *, s32);
extern s32 rand_int(s32, s32);

static inline void set_colors(s32 color)
{
    D_00222254[0] = color;
    D_00222254[1] = color;
    D_00222254[2] = color;
    D_00222254[3] = color;
}

/* Draw a band of light across the panel with the given corners, lifted a little towards the camera, and slide
   it along by the object's speed. Past the end it starts again after a random delay, during which nothing is drawn. */
void func_L00_005AD9B8(u8 *glint, vu0_q *corners, u64 texture)
{
    vu0_q normal, view, origin, a, b, sum, saved[1];
    f32 lift, facing;
    s32 acc;

    if (func_L00_005BCA48(glint + 0x33) == 0 || *(f32 *)(glint + 0x38) != 0.0f) {
        return;
    }
    if (texture != 0) {
        func_0044D668(&D_00222250, texture);
    }
    if (glint[0x31]) {
        gs_set_blend_mode(&D_00222250, 0, 2, 1);
        set_colors(D_0021E4AC);
    } else {
        gs_set_blend_mode(&D_00222250, 2, 2, 1);
        set_colors(D_0021E4A8);
    }
    origin = corners[0];
    a = vu0_sub_xyz(corners[1], origin);
    view = vu0_sub_xyz(D_L00_0022CA80[0], origin);
    b = vu0_sub_xyz(corners[2], origin);
    normal = vu0_cross_acc(a, b, a, acc);
    lift = D_0021E4B4;
    sum = vu0_sum_acc(vu0_mul(normal, view), vu0_ones(), acc);
    saved[0] = sum;
    facing = vu0_read_x(sum);
    if (!(facing > 0.0f)) {
        lift = -lift;
    }
    normal = vu0_resize_at(&normal, lift);
    ((vu0_q *)D_00222250)[0] = vu0_add_xyz(vu0_lerp_acc(corners[0], corners[1], vu0_float_x(*(f32 *)(glint + 0x34) - D_0021E4A0), acc), normal);
    ((vu0_q *)D_00222250)[1] = vu0_add_xyz(vu0_lerp_acc(corners[0], corners[1], vu0_float_x(*(f32 *)(glint + 0x34) + D_0021E4A0), acc), normal);
    ((vu0_q *)D_00222250)[2] = vu0_add_xyz(vu0_lerp_acc(corners[2], corners[3], vu0_float_x(*(f32 *)(glint + 0x34) - D_0021E4A0), acc), normal);
    ((vu0_q *)D_00222250)[3] = vu0_add_xyz(vu0_lerp_acc(corners[2], corners[3], vu0_float_x(*(f32 *)(glint + 0x34) + D_0021E4A0), acc), normal);
    D_00222258[0] = *(f32 *)(glint + 0x24) * D_0021E440[0] + 0.5f + D_0021E4A4;
    D_00222258[2] = *(f32 *)(glint + 0x24) * D_0021E440[1] + 0.5f + D_0021E4A4;
    D_00222258[4] = *(f32 *)(glint + 0x24) * D_0021E440[2] + 0.5f - D_0021E4A4;
    D_00222258[6] = *(f32 *)(glint + 0x24) * D_0021E440[3] + 0.5f - D_0021E4A4;
    D_00222258[1] = *(f32 *)(glint + 0x28) * lerp_float(D_0021E450[0], D_0021E450[1], *(f32 *)(glint + 0x34) - D_0021E4A0) + 0.5f;
    D_00222258[3] = *(f32 *)(glint + 0x28) * lerp_float(D_0021E450[1], D_0021E450[0], *(f32 *)(glint + 0x34) - D_0021E4A0) + 0.5f;
    D_00222258[5] = *(f32 *)(glint + 0x28) * lerp_float(D_0021E450[2], D_0021E450[3], *(f32 *)(glint + 0x34) - D_0021E4A0) + 0.5f;
    D_00222258[7] = *(f32 *)(glint + 0x28) * lerp_float(D_0021E450[3], D_0021E450[2], *(f32 *)(glint + 0x34) - D_0021E4A0) + 0.5f;
    draw_buffers_submit_quad(&D_00222250, 1);
    *(f32 *)(glint + 0x34) += D_0021E4B0;
    if (*(f32 *)(glint + 0x34) <= D_0021E4A0) {
        *(f32 *)(glint + 0x34) += 1.0f;
        glint[0x33] = rand_int(0x3C, 0xF0);
    }
    if (*(f32 *)(glint + 0x34) >= 1.0f - D_0021E4A0) {
        *(f32 *)(glint + 0x34) = 1.0f - D_0021E4A0;
    }
}
