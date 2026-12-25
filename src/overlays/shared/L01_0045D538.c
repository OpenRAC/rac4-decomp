#include "common.h"

typedef struct T2 { char _p0[0x615]; u8 f615; char _p616[2]; u8 variant; } T2;
typedef struct T1 { char _p0[0xAC]; T2 *fAC; } T1;

extern s64 func_L01_0045C0A0(void *);

/* Tells whether choice 1 to 6 is allowed: 1 to 3 always; 4 to 6 when the moby passes
   func_L01_0045C0A0, or else from the pvar flag at +0x615 (4) or variant 1 (5) or 2 (6) at
   +0x618. */
s32 func_L01_0045D538(T1 *moby, s32 choice) {
    T2 *pvars = moby->fAC;
    s64 in_special_state = func_L01_0045C0A0(moby);

    switch (choice) {
    case 1:
    case 2:
    case 3:
        return 1;
    case 4: {
        s32 t = 0;
        if (in_special_state != 0 || pvars->f615 != 0) t = 1;
        return t;
    }
    case 5: {
        s32 t = 0;
        if (in_special_state != 0 || pvars->variant == 1) t = 1;
        return t;
    }
    case 6: {
        s32 t = 0;
        if (in_special_state != 0 || pvars->variant == 2) t = 1;
        return t;
    }
    }
    return 0;
}
