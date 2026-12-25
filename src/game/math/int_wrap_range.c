#include "common.h"
#include "names/game.h"

/* Wraps value into the range low to high by adding or subtracting the range's size. */
s32 int_wrap_range(s32 arg0, s32 value, s32 low, s32 high) {
    s32 range = high - low + 1;
    s32 result = value;
    if (result < low) {
        result += range;
        while (result < low) {
            result += range;
        }
    }
    while (high < result) {
        result -= range;
    }
    return result;
}
