/* cflags: -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[3];
    u8 f23;
    u8 pad24[0x32 - 0x24];
    s16 f32;
    u8 pad34[0xC0 - 0x34];
    vu0_q fC0[3];
} Moby;

extern vu0_q D_00221D10[];
vu0_q *D_00221D20 = D_00221D10;
extern vu0_q D_00221D30[];
vu0_q *D_00221D40 = D_00221D30;
extern s32 game_frame_count;
extern s32 draw_camera;

extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern s32 color_mix(s32, s32, f32);
extern s32 func_00453CB0(vu0_q *, f32);
extern f32 lerp_float(f32, f32, f32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void func_L00_005B7820(s32 *, vu0_q *, s32, s32, s32, s32, f32);

/* The part that a is of b. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* Draws the exhaust of an engine as four flames one inside the other, each at its own step of growing longer and thinner;
 * a flame whose bounding sphere is out of view is left out. */
void func_L01_004A6980(Moby *moby) {
    vu0_q bone[4], flame[4];
    vu0_q tip[1], point, centre;
    f32 frame, width, height, alpha, share;
    s32 i;

    point = vu0_turn_point(*D_00221D40, moby->fC0, moby->f10);
    if (func_00452D98(&draw_camera, &point, moby->f32, 4.0f) == -1) {
        return;
    }
    frame = ratio(game_frame_count % 6, 6.0f);
    width = lerp_float(0.75f, 1.0f, 1.0f);
    height = lerp_float(0.0f, 1.0f, 1.0f);
    alpha = lerp_float(0.5f, 1.0f, 1.0f);
    share = moby->f23 * 0.0078125f;
    alpha *= share;
    moby_joint_world_matrix(moby, 6, bone);
    alpha = alpha < 1.0f ? alpha : 1.0f;
    alpha = alpha > 0.0f ? alpha : 0.0f;
    {
        vu0_q end = bone[3];
        vu0_q v = vu0_turn4(*D_00221D20, bone);

        tip[0] = v;
        bone[3] = vu0_add_xyz(end, v);
    }
    for (i = 0; i < 4; i++) {
        f32 step = (game_frame_count + i * 5) % 20;
        f32 period = 20.0f;
        f32 age = step / period;
        f32 across, along, grown, offset, radius;
        s32 color, rgb;

        age = age * age;
        across = (age * -0.25f + 0.35f) * width;
        grown = age * 1.25f;
        along = grown * height + 0.25f;
        if (across < along) {
            radius = (along + across * across / along) * 0.5f;
            offset = radius;
        } else {
            radius = across;
            offset = along;
        }
        centre = vu0_set_w(vu0_sub_xyz(bone[3], vu0_scale_xyz(bone[2], vu0_float_x(offset))), vu0_w_float(radius));
        if (func_00453CB0(&centre, 1e20f) != -1) {
            color = color_mix(0xC0804020, 0xC0804020, age);
            rgb = color & 0xFFFFFF;
            color = rgb | (s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha) << 24;
            {
                vu0_q back = vu0_scale_xyz(bone[2], vu0_float_x(along));
                vu0_q size = vu0_float_x(across);
                vu0_q x = vu0_scale_xyz(bone[0], size);
                vu0_q y = vu0_scale_xyz(bone[1], size);
                vu0_q start = vu0_sub_xyz(bone[3], back);

                flame[0] = x;
                flame[1] = y;
                flame[3] = start;
                flame[2] = back;
            }
            func_L00_005B7820(&draw_camera, flame, 0x15, color, 5, 1, frame + age);
        }
    }
}
