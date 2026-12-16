#include "common.h"

/* The callback argument carries a 32-bit destination in its low word. */
void func_L00_00601798(s32 value, s64 argument)
{
    s32 *destination = (s32 *)(s32)argument;

    if (destination != NULL) {
        *destination = value;
    }
}
