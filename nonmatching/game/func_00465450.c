/* SIZE ours 216 / disc 220.
 * Clear the callback after it runs, as retail does. Ready-flag allocation and
 * the state base differ. The draft's word-sized D_0021F16C conflicts with the
 * halfword definition in src/game/00465530.c.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00465450 nonmatching/game/func_00465450.c --diff
 */
#include "common.h"

extern s32 D_00171948[];
extern s32 D_0021DADC, D_0021DAE4;
extern u32 D_0021EDD4;
s32 D_0021F16C = 0;
void (*D_0021F158)(void) = NULL;
extern void func_00464AF8(s32);

/* Complete or defer a pending selection based on its entry and flags. */
void func_00465450(void)
{
    s32 *state = D_00171948;
    u16 *selected = (u16 *)D_00171948;
    s32 ready;
    if (state[0x1C4 / 4] != 2 || state[0x1CC / 4] >= 0) {
        return;
    }
    ready = (!D_0021EDD4 && state[D_0021F16C * 8 + 0x34 / 4] == -1) ||
            D_0021DADC || (D_0021DAE4 & 0x4000);
    if (ready) {
        void (*callback)(void);
        D_0021DAE4 &= ~0x4000;
        callback = D_0021F158;
        if (callback) {
            callback();
            D_0021F158 = NULL;
        }
        selected[0x18 / 2] = D_0021F16C;
        func_00464AF8(25);
    } else {
        func_00464AF8(31);
    }
}
