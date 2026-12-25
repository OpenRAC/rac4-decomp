/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

f32 D_002218A0 = 0.25f;
extern vu0_q D_00221850[];
vu0_q *D_00221860 = D_00221850;
f32 D_00221864 = 10.0f;
s32 D_0022186C = 6;
f32 D_00221894 = 0.75f;
f32 D_00221898 = 0.0f;
f32 D_0022189C = 0.5f;
s32 engine_flame_joints[2] = { 4, 5 };
extern vu0_q D_003A3150[];
vu0_q *D_00221844 = D_003A3150;
s32 engine_flame_layers = 4;
s32 D_00221870 = 20;
f32 D_00221880 = 0.5f;
f32 D_00221878 = 1.0f;
f32 D_00221884 = 0.2f;
f32 D_0022187C = 4.0f;
s32 D_00221888 = (s32)0x80406080;
s32 D_0022188C = (s32)0xD0204080;
s32 D_00221868 = 21;
s32 D_00221890 = 4;
extern s32 game_frame_count;
extern s32 D_00222928;
extern s32 func_00452D98(void *context, const vu0_q *position, f32 radius, f32 value);
extern f32 lerp_float(f32, f32, f32);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern s32 color_mix(s32, s32, f32);
extern void func_L00_005B7820(s32 *, vu0_q *, s32, s32, s32, s32, f32);

/* Draws the flame layers at the two engine joints of the object. */
void vehicle_draw_engine_flames(u8 *moby) {
    vu0_q m[4];
    vu0_q q[4];
    vu0_q nozzle_offset[1];
    vu0_q pos[1];
    f32 thrust_strength, scroll, side_mul, len_mul, alpha_mul, age, length, side;
    s32 i, j, n, color, alpha, lo;
    u8 odd;

    thrust_strength = *(f32 *)(*(u8 **)(moby + 0xAC) + 0x1FC);
    if (thrust_strength < 0.0f) {
        thrust_strength *= -D_002218A0;
    }
    /* the engine offset turned by the object's matrix, plus its position */
    pos[0] = vu0_turn_point(*D_00221860, (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));
    if (func_00452D98(&D_00222928, pos, (f32)*(s16 *)(moby + 0x32), D_00221864) != -1) {
        scroll = (f32)(game_frame_count % D_0022186C) / (f32)D_0022186C;
        side_mul = lerp_float(D_00221894, 1.0f, thrust_strength);
        len_mul = lerp_float(D_00221898, 1.0f, thrust_strength);
        alpha_mul = lerp_float(D_0022189C, 1.0f, thrust_strength);
        for (i = 0; i < 2; i++) {
            moby_joint_world_matrix(moby, engine_flame_joints[i], m);
            nozzle_offset[0] = vu0_turn4(D_00221844[i], m);
            m[3] = vu0_add_xyz(m[3], nozzle_offset[0]);
            for (j = 0; j < engine_flame_layers; j++) {
                n = D_00221870;
                age = (f32)((game_frame_count + n / engine_flame_layers * j) % n) / (f32)n;
                odd = i & 1;
                if (odd) {
                    age += 0.5f;
                    if (1.0f < age) age -= 1.0f;
                }
                age *= age;
                side = ((D_00221884 - D_00221880) * age + D_00221880) * side_mul;
                length = (D_0022187C - D_00221878) * age * len_mul + D_00221878;
                color = color_mix(D_00221888, D_0022188C, age);
                lo = color & 0xFFFFFF;
                alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul);
                color = lo | (alpha << 24);
                {
                    vu0_q len_v = vu0_float_x(length);
                    vu0_q c = vu0_scale_xyz(m[0], len_v);
                    vu0_q s = vu0_float_x(side);
                    vu0_q a = vu0_scale_xyz(m[2], s);
                    vu0_q b = vu0_scale_xyz(m[1], s);
                    vu0_q d = vu0_sub_xyz(m[3], c);
                    q[0] = a;
                    q[1] = b;
                    q[3] = d;
                    q[2] = c;
                }
                func_L00_005B7820(&D_00222928, q, D_00221868, color, D_00221890, 0, scroll + age + (f32)(i & 1) * 0.5f);
            }
        }
    }
}
