/* Not matching yet: SIZE ours 72 / disc 88. Tests all three lanes above the bound. The vector spills to the stack.
 * Reproduce with python tools/check_func.py --version pal func_L00_00698BF0 nonmatching/pal/shared/func_L00_00698BF0.c --diff
 */
#include "common.h"

typedef int Quadword __attribute__((mode(TI)));

typedef union {
    Quadword packed;
    f32 lane[4];
} Coordinates;

s32 func_L00_00698BF0(Quadword packed, f32 bound) {
    Coordinates point;
    point.packed = packed;
    return bound < point.lane[0] && bound < point.lane[1] && bound < point.lane[2];
}
