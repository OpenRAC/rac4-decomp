#include "common.h"
#include "names/game.h"

extern void color_mix(void *object, f32 value, s32 mask);

/* Blends the color half way toward 0x80000000 (black), darkening it. */
void color_darken_half(void *color)
{
    color_mix(color, 0.5f, (s32)0x80000000);
}
