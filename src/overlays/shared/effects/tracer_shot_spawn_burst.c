/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern vu0_q camera_position;
extern s32 D_00222B50[2];
extern u8 *particle_texture_table[];
extern u8 *D_00298ADC[];
extern u8 *D_00298AC4[];
extern u8 *D_00298AC8[];
extern f32 math_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 rand_int(s32, s32);
extern vu0_q vector_random_in_box(f32);
extern void particle_spawn_white_streak(vu0_q *, vu0_q *, s32, f32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *particle_spawn_shrinking_spark(vu0_q *, s32, f32, f32, s32, s32, s32, void *, s32, s32, s32, s32);

/* Spawns the burst where an energy bolt ends: sparks thrown towards the camera, a few glares and five coloured particle
 * bursts. velocity is read before it is set, as on the disc: only its w is left. */
void tracer_shot_spawn_burst(vu0_q *position, s32 color_a, s32 color_b, s32 color_c, f32 size, s32 color_d, s32 color_e) {
    struct {
        f32 x, y;
    } pair;
    vu0_q velocity;
    vu0_q aim;
    vu0_q to_camera;
    s32 vf15;
    vu0_q lanes;
    vu0_q spread;
    f32 rate;
    f32 yaw;
    f32 width;
    f32 speed;
    f32 angle;
    s32 life;
    s32 i;
    s32 j;
    u8 *spark;
    u8 *particle;

    to_camera = vu0_sub_xyz(camera_position, *position);
    yaw = math_atan2(vec_x(to_camera), vec_y(to_camera));
    for (i = 5; i >= 0; i--) {
        life = rand_range_signed(2.0f, 5.0f);
        width = rand_range(0.6f, 1.0f) * 0.3f;
        speed = rand_range(9.0f, 12.0f) * 0.3f;
        angle = angle_add(yaw, rand_range_signed(0.0f, 1.3962634f));
        rate = speed * 0.016666668f;
        lanes = vu0_call_c60(angle, vf15);
        pair.x = vec_x(lanes);
        pair.y = vec_x(__builtin_prot3w(lanes));
        velocity = vu0_set_xyz(velocity, vu0_pack(vu0_pair_floats(pair.y * rate, pair.x * rate), vu0_pair_const(0, 0)));
        speed = rand_range(0.0f, 12.0f) * 0.3f;
        velocity = vu0_set_z(velocity, vu0_float_x(speed * 0.016666668f));
        particle_type_61_spawn(position, &velocity, rand_int(30, 50), color_b, life, 0x7F, 0x7F, width * 210000.0f, 630.0f, 0.0040555559f, 1);
        life = -(life * 2);
        spark = particle_type_61_spawn(position, &velocity, rand_int(30, 50), color_b, life, 0x30, 0x30, width * 6.0f * 210000.0f, 1260.0f, 0.0040555559f, 0);
        if (spark != 0) {
            spark[2] = *particle_texture_table[0xD4 / 4];
        }
    }
    aim = vu0_sub_xyz(camera_position, *position);
    aim = vu0_resize_at(&aim, rand_range(0.05f, 0.1f));
    for (j = 5; j >= 0; j--) {
        spread = vector_random_in_box(0.03f);
        aim = vu0_add_xyz(aim, spread);
        particle_spawn_white_streak(position, &aim, rand_int(25, 40), 0.0040555559f);
    }
    particle_spawn_shrinking_spark(position, 0x28, 0.1f, 0.85f, color_c, 2, 4, D_00222B50, 0, 1, 6, 1);
    particle = particle_spawn_shrinking_spark(position, 0x1E, 0.4f, 1.75f, color_d, 2, 0, D_00222B50, 0, 0, 6, 1);
    if (particle != 0) {
        particle[2] = D_00298ADC[0][2];
    }
    particle_spawn_shrinking_spark(position, 0x28, 0.15f, 1.35f, color_e, 0, 2, D_00222B50, 0, 4, 6, 1);
    particle = particle_spawn_shrinking_spark(position, 0x1B, 0.5f, size, color_a, 2, 0, D_00222B50, 3, 0, 6, 1);
    if (particle != 0) {
        particle[2] = D_00298AC4[0][2];
    }
    particle = particle_spawn_shrinking_spark(position, 0x1B, 0.3f, size - 0.5f, color_a, 1, -2, D_00222B50, 3, 4, 6, 1);
    if (particle != 0) {
        particle[2] = D_00298AC8[0][4];
    }
}
