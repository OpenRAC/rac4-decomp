#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[0x5F0];
    void *actor;
    u8 pad5F4[0x14];
    s16 f608;
} StationVars;

typedef struct {
    u8 pad00[0xAC];
    StationVars *vars;
} StationObject;

extern void moby_joint_world_position_pal(void *, s32, vu0_q *);
extern void *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Spawn an effect at the linked object with intensity set by the remaining duration. */
void func_L01_0045D738(StationObject *object)
{
    vu0_q position;
    vu0_q velocity;
    StationVars *state = object->vars;
    f32 amount = 1.0f - state->f608 / 100.0f;

    moby_joint_world_position_pal(state->actor, 3, &position);
    amount *= 210000.0f;
    qzero(&velocity);
    particle_spawn_size_color_blend(&position, &velocity, 2, 0, 0x80204080, 0x80204080, amount, amount, 0.0f, 0);
}
