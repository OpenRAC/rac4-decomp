/* cflags: @divpad */
#include "common.h"

#include "pal/cathedral_effect.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 angle_sub_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern void flying_rider_move_to_offset(CathedralEffectObject *);

/* Move the effect toward its target angles and magnitude over the remaining duration. */
void flying_rider_approach_angles(CathedralEffectObject *object)
{
    CathedralEffectState *state = object->fAC;
    f32 duration = (f32)state->f46C;
    f32 fraction = 1.0f / duration;
    f32 delta;

    delta = angle_sub_pal(state->f458, state->f464);
    state->f464 = angle_add_pal(state->f464, delta * fraction);
    delta = angle_sub_pal(state->f45C, state->f468);
    state->f468 = angle_add_pal(state->f468, delta * fraction);
    state->f460 = lerp_float(state->f460, state->f454, fraction);
    flying_rider_move_to_offset(object);
}
