#include "pal/moby_yaw.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad00[0x20C];
    Target *target;
    u8 pad210[0x22C - 0x210];
    f32 angularVelocity;
} AimState;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    AimState *data;
    u8 padB0[0xBC - 0xB0];
    s16 oclass;
    u8 padBE[0xF8 - 0xBE];
    f32 yaw;
} AimObject;

extern f32 angle_approach_accel_pal(f32 *pos, f32 target, f32 *vel, f32 step, f32 accel, f32 maxSpeed, s32 mode);

f32 D_L01_002220F0 = 90.0f;

/* Turn towards the target, applying a class-specific offset in degrees. */
void node_vehicle_turn_to_target(AimObject *object)
{
    AimState *state = object->data;
    Target *target = state->target;

    if (target != NULL) {
        vu0_q position = target->position;
        vu0_q origin = object->position;
        f32 heading = math_atan2_pal(vec_x(position) - vec_x(origin), vec_y(position) - vec_y(origin));
        s16 kind = object->oclass;
        f32 offset;

        if (kind == 0x20C7 || kind == 0x2107)
            offset = D_L01_002220F0 * 0.017453292f;
        else
            offset = 0.0f;

        heading = angle_add_pal(heading, offset);
        angle_approach_accel_pal(&object->yaw, heading, &state->angularVelocity,
                           0.00502654864f, 0.00502654864f, 0.251327425f, 0);
    }
}
