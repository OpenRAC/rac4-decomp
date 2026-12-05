/* Not matching yet. SIZE ours 96 / disc 100.
 * Reproduce with
 * python tools/check_func.py --version pal func_L05_004F0C38 nonmatching/pal/shared/func_L05_004F0C38.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0xF4];
    s32 fF4;
    s32 fF8;
    u8 padFC[0xC];
    u8 f108;
} PrivateState;

extern void func_00474368(u8 *object, s32 state, s32 param);

s32 func_L05_004F0C38(u8 *object, s32 field1, s32 field2)
{
    PrivateState *state = *(PrivateState **)(object + 0xAC);

    s32 changed = 0;

    if (state->fF4 == 0 && object[0x20] != 5) {
        object[0x30] = 0xFF;
        state->f108 = 1;
        state->fF4 = field1;
        state->fF8 = field2;
        func_00474368(object, 2, -1);
        changed = 1;
    }
    return changed;
}
