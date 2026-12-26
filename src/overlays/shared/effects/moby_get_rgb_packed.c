#include "common.h"
#include "names/levels.h"

extern void func_005E3660(s32, s32 *, s32 *, s32 *);

// Pack three values returned by func_005E3660 into one word with bit 31 set.
s32 moby_get_rgb_packed(s32 input) {
    s32 red;
    s32 green;
    s32 blue;
    s32 flag;

    func_005E3660(input, &red, &green, &blue);
    flag = 0x80000000;
    return (blue << 16) | ((green << 8) | flag) | red;
}
