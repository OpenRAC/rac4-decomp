#include "common.h"

typedef struct { u8 pad[0x11D], f11D, f11E, f11F, f120; } Type1;
typedef struct { u8 pad[0x1D], f1D; u8 pad2[0x46]; Type1 *f64; } Type2;
typedef struct { u8 pad[12]; s32 fC; u8 pad2[0x2C5]; u8 f2D5, f2D6; } Type3;
extern Type2 *D_002233A4;
extern Type3 D_00172160[];
/* Updates menu request flags for a nonzero command. */
void func_L00_00779DD0(s32 command)
{
    Type2 *state = D_002233A4;
    Type1 *flags = state->f64;
    if (state->f1D == 0 && command != 0) {
        D_00172160->f2D5 = 1;
        if (flags->f11D != 0) {
            flags->f11E = 1;
            flags->f11D = 0;
            D_00172160->fC = command;
        } else if (flags->f11F != 0) {
            flags->f120 = 1;
            flags->f11F = 0;
            D_00172160->fC = command;
            D_00172160->f2D6 = 1;
        }
    }
}
