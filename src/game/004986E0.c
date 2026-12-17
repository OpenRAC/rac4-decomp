#include "common.h"

extern u32 func_00453C68(u32 color, u32 target, f32 blend);

/* Blends a colour halfway to white. */
u32 func_004986E0(u32 color)
{
    return func_00453C68(color, 0x80FFFFFF, 0.5f);
}
