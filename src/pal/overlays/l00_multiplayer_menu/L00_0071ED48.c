#include "common.h"

/* Store the two coordinates in the object. */
void func_L00_0071ED48(u8 *object, f32 x, f32 y)
{
    *(f32 *)(object + 0x260) = x;
    *(f32 *)(object + 0x264) = y;
}
