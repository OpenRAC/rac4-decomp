/* BYTES 19/208 (9 words differ).
 * The first branch load and shared limit-table address setup differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_0054ADC8 nonmatching/game/func_0054ADC8.c --diff
 */
#include "common.h"

typedef struct {
    s32 time;
    s32 type;
    s32 subtype;
    s32 level;
} State;

extern u8 D_00171B40[];

s32 func_0054ADC8(const State *state)
{
    if (state->type == 1 && D_00171B40[0x21] < state->subtype)
        return 0;
    if (state->type == 2 && D_00171B40[0x22] < state->subtype)
        return 0;
    if (state->type == 3 && D_00171B40[0x23] < state->subtype)
        return 0;
    if (state->type == 4 && D_00171B40[0x24] < state->subtype)
        return 0;
    if (state->type == 5 && D_00171B40[0x25] < state->subtype)
        return 0;
    return *(s16 *)(D_00171B40 + 0x36) >= state->level;
}
