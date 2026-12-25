#include "common.h"
#include "names/pal/game.h"

/* Brighten and clamp RGB channels while retaining the original alpha. */
u32 color_brighten(u32 color)
{
    u32 a = color & 0xFF000000;
    u32 r = color & 0xFF;
    u32 g = (color & 0xFF00) >> 8;
    u32 b = (color >> 16) & 0xFF;

    r = (u32)(r * 1.5f);
    if (r > 0xFF) r = 0xFF;
    g = (u32)(g * 1.5f);
    if (g > 0xFF) g = 0xFF;
    b = (u32)(b * 1.5f);
    if (b > 0xFF) b = 0xFF;
    return a | (b << 16) | (g << 8) | r;
}
