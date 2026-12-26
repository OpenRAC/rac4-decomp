/* cflags: -ffast-math */
#include "overlay_object_flags.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x348];
    f32 cooldown;
    u8 pad34C[0x614 - 0x34C];
    u8 enabled;
} State;

typedef struct {
    u8 pad00[0xAC];
    State *state;
} Object;

extern u8 func_004887D8(s32, s32);

/* Switches items 1 and 3 of the moby on or off from the pvar flag at +0x614; while the flag is
   set, keeps the pvar value at +0x348 at 15 or more and calls func_004887D8. */
s32 bot_apply_hover_setup(Object *object)
{
    State *state = object->state;
    s32 result;

    moby_set_anim_mask_bit(object, 1, state->enabled == 0);
    result = moby_set_anim_mask_bit(object, 3, state->enabled == 0);
    if (state->enabled != 0) {
        state->cooldown = state->cooldown > 15.0f ? state->cooldown : 15.0f;
        result = func_004887D8((s32)object, 0);
    }
    return result;
}
