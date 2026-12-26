/* cflags: -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x20]; s16 offset; } Info;

extern Info *weapon_def_get(s32, s32);

/* Moves the value down to the target less the item's offset, when the target is positive and below the value or within half of it (at least five). */
void weapon_override_float_value(s32 item, f32 *value, f32 target)
{
    Info *info = weapon_def_get(item, 0);
    f32 current = *value;
    f32 band;
    f32 distance;

    band = current * 0.5f;
    target -= (f32)info->offset;
    band = band > 5.0f ? band : 5.0f;
    distance = fabs_asm(current - target);
    if (0.0f < target) {
        if (target < current || distance < band) {
            *value = target;
        }
    }
}
