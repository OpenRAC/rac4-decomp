#include "common.h"
#include "names/pal/levels.h"
extern s32 hazard_emitter_is_open(void *object);

f32 func_L10_004DDA90(void *object)
{
    s32 active = hazard_emitter_is_open(object);
    f32 result = 1.0f;
    if (active == 0)
        result = 0.0f;
    return result;
}
