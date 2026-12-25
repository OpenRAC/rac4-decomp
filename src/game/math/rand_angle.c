#include "common.h"
#include "names/game.h"

extern s32 func_00163408(void);

/* Returns a random angle in radians between -pi and pi. */
f32 rand_angle(void) {
    return (f32)(func_00163408() - 0x4000) * 3.1415927f * (1.0f / 16384.0f);
}
