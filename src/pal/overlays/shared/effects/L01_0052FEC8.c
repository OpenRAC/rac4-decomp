/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern vu0_q D_L01_0021E310[];
vu0_q *D_L01_0021E320 = D_L01_0021E310;
extern vu0_q D_L01_0021E330[];
vu0_q *D_L01_0021E340 = D_L01_0021E330;
extern s32 draw_camera;
extern s32 func_004535C0(void *context, const vu0_q *position, f32 radius, f32 value);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_0046D160(void *, s32, vu0_q *);
extern s32 func_00454480(s32, s32, f32);
extern void func_L00_005B89A0(s32 *, vu0_q *, s32, s32, s32, s32, f32);

/* Draws the four flame layers at the engine joint of the object. */
void func_L01_0052FEC8(u8 *moby) {
    vu0_q joint[4];
    vu0_q q[4];
    vu0_q nozzle[1];
    vu0_q pos[1];
    f32 scroll, side_mul, len_mul, alpha_mul, age, length, side;
    s32 i, color, alpha, lo;

    pos[0] = vu0_turn_point(*D_L01_0021E340, (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));
    if (func_004535C0(&draw_camera, pos, (f32)*(s16 *)(moby + 0x32), 4.0f) != -1) {
        scroll = (f32)(game_frame_count % 5) / 5.0f;
        side_mul = func_00475FB0(0.75f, 1.0f, 1.0f);
        len_mul = func_00475FB0(0.0f, 1.0f, 1.0f);
        alpha_mul = func_00475FB0(0.5f, 1.0f, 1.0f);
        func_0046D160(moby, 0, joint);
        {
            vu0_q w = joint[3];
            vu0_q v = vu0_turn4(*D_L01_0021E320, joint);
            nozzle[0] = v;
            joint[3] = vu0_add_xyz(w, v);
        }
        for (i = 0; i < 4; i++) {
            age = (f32)((game_frame_count + i * 4) % 17) / 17.0f;
            age *= age;
            side = (age * -0.25f + 0.35f) * side_mul;
            length = age * 1.25f * len_mul + 0.25f;
            color = func_00454480(0xC0804020, 0xC0804020, age);
            lo = color & 0xFFFFFF;
            alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul);
            color = lo | (alpha << 24);
            {
                vu0_q c = vu0_scale_xyz(joint[2], vu0_float_x(length));
                vu0_q s = vu0_float_x(side);
                vu0_q a = vu0_scale_xyz(joint[0], s);
                vu0_q b = vu0_scale_xyz(joint[1], s);
                vu0_q d = vu0_sub_xyz(joint[3], c);
                q[0] = a;
                q[1] = b;
                q[3] = d;
                q[2] = c;
            }
            func_L00_005B89A0(&draw_camera, q, 0x15, color, 5, 1, scroll + age);
        }
    }
}
