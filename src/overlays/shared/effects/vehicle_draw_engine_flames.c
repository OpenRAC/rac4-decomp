/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

f32 vehicle_engine_flame_reverse_scale = 0.25f;
extern vu0_q vehicle_engine_flame_cull_offset[];
vu0_q *vehicle_engine_flame_cull_offset_ptr = vehicle_engine_flame_cull_offset;
f32 vehicle_engine_flame_cull_radius = 10.0f;
s32 vehicle_engine_flame_scroll_frames = 6;
f32 vehicle_engine_flame_idle_width_scale = 0.75f;
f32 vehicle_engine_flame_idle_length_scale = 0.0f;
f32 vehicle_engine_flame_idle_alpha_scale = 0.5f;
s32 engine_flame_joints[2] = { 4, 5 };
extern vu0_q vehicle_engine_flame_offsets[];
vu0_q *vehicle_engine_flame_offsets_ptr = vehicle_engine_flame_offsets;
s32 engine_flame_layers = 4;
s32 vehicle_engine_flame_cycle_frames = 20;
f32 vehicle_engine_flame_start_width = 0.5f;
f32 vehicle_engine_flame_start_length = 1.0f;
f32 vehicle_engine_flame_end_width = 0.2f;
f32 vehicle_engine_flame_end_length = 4.0f;
s32 vehicle_engine_flame_start_color = (s32)0x80406080;
s32 vehicle_engine_flame_end_color = (s32)0xD0204080;
s32 vehicle_engine_flame_texture = 21;
s32 vehicle_engine_flame_rings = 4;
extern s32 game_frame_count;
extern s32 draw_camera;
extern s32 effect_sphere_is_visible(void *context, const vu0_q *position, f32 radius, f32 value);
extern f32 lerp_float(f32, f32, f32);
extern void moby_joint_world_matrix(void *, s32, vu0_q *);
extern s32 color_mix(s32, s32, f32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);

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
        thrust_strength *= -vehicle_engine_flame_reverse_scale;
    }
    /* the engine offset turned by the object's matrix, plus its position */
    pos[0] = vu0_turn_point(*vehicle_engine_flame_cull_offset_ptr, (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));
    if (effect_sphere_is_visible(&draw_camera, pos, (f32)*(s16 *)(moby + 0x32), vehicle_engine_flame_cull_radius) != -1) {
        scroll = (f32)(game_frame_count % vehicle_engine_flame_scroll_frames) / (f32)vehicle_engine_flame_scroll_frames;
        side_mul = lerp_float(vehicle_engine_flame_idle_width_scale, 1.0f, thrust_strength);
        len_mul = lerp_float(vehicle_engine_flame_idle_length_scale, 1.0f, thrust_strength);
        alpha_mul = lerp_float(vehicle_engine_flame_idle_alpha_scale, 1.0f, thrust_strength);
        for (i = 0; i < 2; i++) {
            moby_joint_world_matrix(moby, engine_flame_joints[i], m);
            nozzle_offset[0] = vu0_turn4(vehicle_engine_flame_offsets_ptr[i], m);
            m[3] = vu0_add_xyz(m[3], nozzle_offset[0]);
            for (j = 0; j < engine_flame_layers; j++) {
                n = vehicle_engine_flame_cycle_frames;
                age = (f32)((game_frame_count + n / engine_flame_layers * j) % n) / (f32)n;
                odd = i & 1;
                if (odd) {
                    age += 0.5f;
                    if (1.0f < age) age -= 1.0f;
                }
                age *= age;
                side = ((vehicle_engine_flame_end_width - vehicle_engine_flame_start_width) * age + vehicle_engine_flame_start_width) * side_mul;
                length = (vehicle_engine_flame_end_length - vehicle_engine_flame_start_length) * age * len_mul + vehicle_engine_flame_start_length;
                color = color_mix(vehicle_engine_flame_start_color, vehicle_engine_flame_end_color, age);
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
                tube_draw(&draw_camera, q, vehicle_engine_flame_texture, color, vehicle_engine_flame_rings, 0, scroll + age + (f32)(i & 1) * 0.5f);
            }
        }
    }
}
