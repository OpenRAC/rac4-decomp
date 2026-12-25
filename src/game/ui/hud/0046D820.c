#include "common.h"

extern void func_004E7450(s32 *);
extern s32 D_001170D0[];
extern s32 D_266A88[];

/* Returns the moby in HUD slot index after setting up the HUD's GS state. */
s32 func_0046D820(s32 index) {
    func_004E7450(D_001170D0);
    return D_266A88[index];
}
