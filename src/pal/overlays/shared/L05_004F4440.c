/* cflags: @divpad */
#include "common.h"

#include "pal/cathedral_effect.h"
#include "names/pal/game.h"

extern f32 func_00454370(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern void func_L05_004F4370(CathedralEffectObject *);

/* Move the effect toward its target angles and magnitude over the remaining duration. */
void func_L05_004F4440(CathedralEffectObject *object)
{
    CathedralEffectState *state = object->fAC;
    f32 duration = (f32)state->f46C;
    f32 fraction = 1.0f / duration;
    f32 delta;

    delta = func_00454370(state->f458, state->f464);
    state->f464 = func_00454328(state->f464, delta * fraction);
    delta = func_00454370(state->f45C, state->f468);
    state->f468 = func_00454328(state->f468, delta * fraction);
    state->f460 = lerp_float(state->f460, state->f454, fraction);
    func_L05_004F4370(object);
}
