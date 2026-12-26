#include "common.h"
#include "names/game.h"

extern u32 color_mix(u32 color, u32 target, f32 blend);

/* Blends a colour halfway to white. */
u32 color_lighten_half(u32 color)
{
    return color_mix(color, 0x80FFFFFF, 0.5f);
}
