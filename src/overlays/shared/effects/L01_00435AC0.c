#include "common.h"
#include "pal/object_data.h"
#include "names/game.h"
#include "names/level_01.h"

f32 D_L01_00221428 = 0.0f;
f32 D_L01_0022142C = 1.5707964f;
f32 D_L01_00221430 = 3.1415927f;
f32 D_L01_00221434 = 0.0f;
f32 D_L01_00221438 = 0.0f;
f32 D_L01_0022143C = 0.0f;

extern s32 draw_camera;

extern f32 rand_range(f32 low, f32 high);
extern f32 angle_add(f32 angle, f32 step);
extern void draw_billboard(const f32 *position, s32 texture, u32 color, s32 style,
                          f32 size, f32 depth, f32 rotation);
extern void func_00450220(void *, const f32 *, s32, s32, u32,
                          f32, f32, f32, f32, f32, f32, s32);

/* Draws a glowing ball at the moby from spinning billboards and sprites, sized by the float at
   +0x18 of its data. The six spin angles advance by random steps each call. */
void func_L01_00435AC0(u8 *moby) {
    const f32 *vars = (const f32 *)((PalObject *)moby)->data;
    const f32 *position = (const f32 *)(moby + 0x10);

    D_L01_00221428 = angle_add(D_L01_00221428, rand_range(-1.0f, -2.0f) * 0.017453292f);
    D_L01_00221434 = angle_add(D_L01_00221434, rand_range(-2.0f, -4.0f) * 0.017453292f);
    D_L01_0022142C = angle_add(D_L01_0022142C, rand_range(-1.0f, -3.0f) * 0.017453292f);
    D_L01_00221438 = angle_add(D_L01_00221438, rand_range(-3.0f, -5.0f) * 0.017453292f);
    D_L01_00221430 = angle_add(D_L01_00221430, rand_range(-1.0f, -3.0f) * 0.017453292f);
    D_L01_0022143C = angle_add(D_L01_0022143C, rand_range(-1.0f, -4.0f) * 0.017453292f);

    draw_billboard(position, 0x49, 0x7F400505, 0, vars[6] * 1.2f * 2.0f, 0.01f, D_L01_00221438);
    draw_billboard(position, 0x49, 0x7F200505, 0, vars[6] * 1.1f * 2.0f, 0.01f, -D_L01_0022143C);
    draw_billboard(position, 0x49, 0x7F400505, 0, vars[6] * 0.9f * 2.0f, 0.01f, D_L01_00221434);
    draw_billboard(position, 0x49, 0x7F200505, 0, vars[6] * 2.0f, 0.01f, -D_L01_00221434);
    draw_billboard(position, 0x4A, 0x7F400505, 0, vars[6] * 1.2f * 2.0f, 0.01f, -D_L01_00221438);
    draw_billboard(position, 0x4A, 0x7F200505, 0, vars[6] * 1.1f * 2.0f, 0.01f, D_L01_0022143C);
    draw_billboard(position, 0x4A, 0x7F400505, 0, vars[6] * 0.9f * 2.0f, 0.01f, -D_L01_00221434);
    draw_billboard(position, 0x4A, 0x7F200505, 0, vars[6] * 2.0f, 0.01f, D_L01_00221434);

    func_00450220(&draw_camera, position, 0x47, 0x48, 0x35FF0032, vars[6] * 1.4f * 2.0f,
                  1.0f, 1.0f, D_L01_00221428, -D_L01_00221434, 0.0f, 0);
    func_00450220(&draw_camera, position, 0x47, 0x48, 0x35804020, vars[6] * 1.4f * 2.0f,
                  1.0f, 1.0f, -D_L01_0022142C, D_L01_00221438, 0.05f, 0);
    func_00450220(&draw_camera, position, 0x47, 0x48, 0x357F2020, vars[6] * 1.4f * 2.0f,
                  1.0f, 1.0f, D_L01_00221430, -D_L01_0022143C, 0.1f, 0);
}
