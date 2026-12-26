#include "common.h"
#include "pal/cathedral_effect.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_joint_world_position_pal(void *, s32, vu0_q *);
extern void *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Spawn an effect at the linked object with intensity set by the remaining duration. */
void flying_rider_draw_charge_glow(CathedralEffectObject *object)
{
    vu0_q position;
    vu0_q velocity;
    CathedralEffectState *state = object->fAC;
    f32 amount = 1.0f - state->f46C / 100.0f;

    moby_joint_world_position_pal(state->f450, 0, &position);
    amount *= 210000.0f;
    qzero(&velocity);
    particle_spawn_size_color_blend(&position, &velocity, 2, 0, 0x80204080, 0x80204080, amount, amount, 0.0f, 0);
}
