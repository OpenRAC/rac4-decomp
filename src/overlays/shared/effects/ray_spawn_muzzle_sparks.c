/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern vu0_q camera_position[];
extern s32 D_002239D0;
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void *particle_spawn_fading_ember(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);

/* Throws 15 grey sparks from origin, spread about the direction to a fixed point. */
void ray_spawn_muzzle_sparks(vu0_q *origin) {
    vu0_q position, velocity;
    vu0_q delta;
    f32 angle, speed, tilt, yaw;
    f32 x, y, z;
    f32 scale;
    s32 spin, i;

    delta = vu0_sub_xyz(camera_position[0], *origin);
    angle = math_atan2(vec_x(delta), vec_y(delta));
    for (i = 14; i >= 0; i--) {
        speed = rand_range(0.5f, 1.0f);
        spin = rand_range_signed(1.0f, 2.0f);
        rand_range(0.05f, 0.2f);
        scale = 210000.0f;
        tilt = rand_range(0.0f, 1.3962634f);
        yaw = angle_add(angle, rand_range_signed(0.0f, 1.3962634f));
        velocity = vector_from_angles(&D_002239D0, speed * 0.016666668f, yaw, tilt);
        x = rand_range_signed(0.0f, 0.1f);
        y = rand_range_signed(0.0f, 0.1f);
        z = rand_range_signed(0.0f, 0.1f);
        position = vu0_add_xyz(*origin, vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        particle_spawn_fading_ember(&position, &velocity, 30, 0x7F, 0x7F7F7F, spin, rand_range(0.05f, 0.2f) * scale, 500.0f, 1.0f,
                      0.0f, 2.0f);
    }
}
