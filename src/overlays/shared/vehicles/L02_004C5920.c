#include "common.h"

/* Returns 1 for surface types 5, 6, 8 and 0xC, which the hoverbike barely bounces off and cannot
   jump from. */
s32 func_L02_004C5920(s32 kind)
{
    switch (kind) {
    case 5:
    case 6:
    case 8:
    case 0xC:
        return 1;
    default:
        return 0;
    }
}
