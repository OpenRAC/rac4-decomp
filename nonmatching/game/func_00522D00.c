/* SIZE ours 272 / disc 276.
 * The fallback shares its state constant instead of loading it twice; float and integer argument moves also swap.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00522D00 nonmatching/game/func_00522D00.c --diff
 */
#include "common.h"

extern s32 func_00522E18(u8 *self, s32 mode, s32 *first, s32 *second);
extern void func_00473868(u8 *entry, s32 state, s32 duration, f32 speed);

void func_00522D00(u8 *self, s32 mode, s32 speed, f32 duration)
{
    s32 states[2];
    u8 *first;
    u8 *second;

    if (*(s32 *)(self + 0x2404) != 2)
        return;
    first = *(u8 **)(self + 0x23E0);
    second = *(u8 **)(self + 0x23E4);
    if (!first || !second)
        return;

    if (func_00522E18(self, mode, &states[0], &states[1]) && mode) {
        if (first[0x54] != states[0]) {
            f32 rate = speed;
            s32 frames = duration;
            func_00473868(first, states[0], frames, rate);
            func_00473868(second, states[1], frames, rate);
        }
    } else {
        if (first[0x54] != 1)
            func_00473868(first, 1, 7, 0.0f);
        if (second[0x54] != 1)
            func_00473868(second, 1, 7, 0.0f);
    }
}
