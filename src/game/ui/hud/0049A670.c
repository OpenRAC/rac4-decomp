#include "common.h"

typedef struct {
    u32 pad00;
    u32 requested;
    u8 pad08[8];
} OverlayRequest;

extern OverlayRequest D_00306D20[];

/* Sets or clears bits of a context's requested overlay mask. */
void func_0049A670(s32 context, u32 mask, s32 enable)
{
    OverlayRequest *slot = &D_00306D20[context];
    if (enable) {
        slot->requested |= mask;
    } else {
        slot->requested &= ~mask;
    }
}
