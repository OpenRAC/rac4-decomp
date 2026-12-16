/* cflags: -fno-gcse */
#include "common.h"

extern const f32 D_001A0198[];

s32 func_0014BBE0__pal(f32 *values, f32 *output, f32 center, f32 floor)
{
    f32 lower;
    f32 upper;
    f32 maximum;
    f32 current;
    u32 index;
    u32 maximumIndex;

    lower = center * 0.75f;
    upper = center * 1.333f;
    index = 0;
    while (D_001A0198[index] < lower) {
        index++;
    }

    maximum = values[index];
    maximumIndex = index;
    do {
        current = values[index];
        if (maximum < current) {
            maximum = current;
            maximumIndex = index;
        }
        index += 1U;
    } while ((s32)index < 0x4A && D_001A0198[index] <= upper);

    if (maximum < floor) {
        *output = (floor + maximum) * 0.5f;
    } else {
        *output = maximum;
    }
    return (s32)maximumIndex;
}
