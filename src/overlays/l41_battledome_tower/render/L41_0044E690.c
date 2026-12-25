/* cflags: -mno-split-addresses */
#include "common.h"

/* US port of the matched PAL arena effect wrapper. */

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad08[0x18];
    f32 f20;
} ArenaEffectState;

typedef struct {
    u8 pad00[0x32];
    s16 height;
    u8 pad34[0x78];
    ArenaEffectState *state;
} ArenaEffectObject;

extern u8 D_L41_002225A8[];
extern s32 func_00452D98(void *context, const f32 *position, f32 radius, f32 value);
extern void func_L41_0044DFC8(void *obj, f32 scale);
extern void func_L41_0044E300(void *obj, f32 arg1, f32 arg2);

static inline s32 query_arena_effect(ArenaEffectObject *obj, ArenaEffectState *state) {
    return func_00452D98(D_L41_002225A8, &state->f20, (f32)obj->height, state->f4 * 2.0f);
}

/* Draws the disc fully and the cone from the timer value down to 0, when the sphere is visible. */
void func_L41_0044E690(ArenaEffectObject *moby) {
    ArenaEffectState *vars = moby->state;

    if (vars == NULL || query_arena_effect(moby, vars) == -1) {
        return;
    }
    func_L41_0044DFC8(moby, 1.0f);
    func_L41_0044E300(moby, vars->f0, 0.0f);
}


