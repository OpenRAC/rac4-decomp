/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct EasedHeightVars {
    u8 pad0[0x64];
    f32 ease_phase;
    u8 pad68[0x4];
    f32 base_height;
} EasedHeightVars;

typedef struct EasedHeightMoby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    EasedHeightVars *vars;
} EasedHeightMoby;

extern f32 math_ease_cosine(f32 value);

// Sets the z of f10 to fAC->f6C - 5.5 * `math_ease_cosine`(fAC->f64) (x, y and w are kept).
void moby_set_eased_height(EasedHeightMoby *obj)
{
    EasedHeightVars *data = obj->vars;
    f32 z = data->base_height + math_ease_cosine(data->ease_phase) * -5.5f;
    vu0_q pos = obj->position;
    vu0_q depth;

    /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
    __asm__("qmtc2.ni %2, %1\n\tvaddx.z %0, $vf0, %1x"
            : "+j"(pos), "=&j"(depth)
            : "r"((s64)*(s32 *)&z));
    obj->position = pos;
}
