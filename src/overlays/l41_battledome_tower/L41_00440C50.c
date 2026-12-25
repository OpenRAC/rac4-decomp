#include "common.h"

/* Returns a value for a selector: 0 for 10, 1 for 1, -1 for 0, and 10 for anything else. */
f32 func_L41_00440C50(s32 selector)
{
    switch (selector) {
    case 10:
        return 0.0f;
    case 1:
        return 1.0f;
    case 0:
        return -1.0f;
    default:
        return 10.0f;
    }
}
