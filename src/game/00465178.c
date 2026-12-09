#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 mode;
    s32 fC;
    s32 f10;
    u8 pad14[4];
    s16 f18;
    u8 pad1A[6];
    s32 f20;
    u8 pad24[0x1A0];
    s32 f1C4, f1C8, f1CC, f1D0, f1D4;
} Type1;

extern Type1 D_00171948[];
extern void func_00464AF8(s32);
extern void func_00465DF8(s32);

/* Choose the next state for an idle transition. */
void func_00465178(void)
{
    Type1 *state = D_00171948;

    if (state->f1C4 == 2 && state->f1CC < 0) {
        if (state->f1D4) {
            func_00465DF8(0);
            func_00464AF8(14);
        } else if (state->mode != 2) {
            func_00464AF8(4);
        } else if (state->f18 == -2) {
            if (state->fC + state->f20 < 400) {
                func_00464AF8(21);
            } else {
                func_00464AF8(14);
            }
        } else if (state->f18 >= -1) {
            func_00464AF8(18);
        }
    }
}
