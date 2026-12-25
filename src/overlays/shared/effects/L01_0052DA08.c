/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern vu0_q D_0021E290[];
vu0_q *D_0021E2A0 = D_0021E290;
extern vu0_q D_0021E2B0[];
vu0_q *D_0021E2C0 = D_0021E2B0;
extern s32 draw_camera;
extern s32 func_00452D98(void *context, const vu0_q *position, f32 radius, f32 value);
extern f32 lerp_float(f32, f32, f32);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern s32 color_mix(s32, s32, f32);
extern void func_L00_005B7820(s32 *, vu0_q *, s32, s32, s32, s32, f32);

/* Draws the four flame layers at the engine joint of the object. */
void func_L01_0052DA08(u8 *moby) {
    vu0_q joint[4];
    vu0_q q[4];
    vu0_q nozzle[1];
    vu0_q pos[1];
    f32 scroll, side_mul, len_mul, alpha_mul, age, length, side;
    s32 i, color, alpha, lo;

    pos[0] = vu0_turn_point(*D_0021E2C0, (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));
    if (func_00452D98(&draw_camera, pos, (f32)*(s16 *)(moby + 0x32), 4.0f) != -1) {
        scroll = (f32)(game_frame_count % 6) / 6.0f;
        side_mul = lerp_float(0.75f, 1.0f, 1.0f);
        len_mul = lerp_float(0.0f, 1.0f, 1.0f);
        alpha_mul = lerp_float(0.5f, 1.0f, 1.0f);
        moby_joint_world_matrix(moby, 0, joint);
        {
            vu0_q w = joint[3];
            vu0_q v = vu0_turn4(*D_0021E2A0, joint);
            nozzle[0] = v;
            joint[3] = vu0_add_xyz(w, v);
        }
        for (i = 0; i < 4; i++) {
            age = (f32)((game_frame_count + i * 5) % 20) / 20.0f;
            age *= age;
            side = (age * -0.25f + 0.35f) * side_mul;
            length = age * 1.25f * len_mul + 0.25f;
            color = color_mix(0xC0804020, 0xC0804020, age);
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
            func_L00_005B7820(&draw_camera, q, 0x15, color, 5, 1, scroll + age);
        }
    }
}
