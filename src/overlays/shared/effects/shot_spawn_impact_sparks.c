/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    vu0_q velocity;
    f32 start;
    f32 end;
    f32 spin;
    f32 angle;
    s32 value;
    s32 pad34;
    u32 color;
    s32 life;
    s32 duration;
    void *owner;
    u8 pad48[8];
} Particle;

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range_signed(f32, f32);

extern s32 D_002239D0;
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_fading_ember(vu0_q *, vu0_q *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern vu0_q vector_random_components_in_range(f32, f32);

typedef struct {
    u8 pad00[0x2CD0];
    vu0_q position;
} Target;

/* Throws 15 particles from the origin, spread around the heading toward the position at +0x2CD0
   of the target. */
void shot_spawn_impact_sparks(const vu0_q *origin, const Target *target)
{
    vu0_q pos, velocity;
    vu0_q delta = vu0_sub_xyz(target->position, *origin);
    f32 heading = math_atan2(vec_x(delta), vec_y(delta));
    s32 i;

    for (i = 0; i < 15; i++) {
        f32 speed = rand_range(0.5f, 1.0f);
        s32 spin = (s32)rand_range_signed(1.0f, 2.0f);
        f32 pitch, yaw, size;
        vu0_q offset;

        /* Keep both size draws. Only the second size is passed to the emitter. */
        size = rand_range(0.05f, 0.2f) * 210000.0f;
        pitch = rand_range(0.0f, 1.39626336f);
        yaw = angle_add(heading, rand_range_signed(0.0f, 1.39626336f));
        velocity = vector_from_angles(&D_002239D0, speed * 0.016666668f, yaw, pitch);

        offset = vector_random_components_in_range(0.0f, 0.1f);
        pos = vu0_add_xyz(*origin, offset);
        size = rand_range(0.05f, 0.2f) * 210000.0f;
        particle_spawn_fading_ember(&pos, &velocity, 30, 127, 0x7F7F7F, spin, size, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
