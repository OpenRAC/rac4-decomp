#include "common.h"

s32 func_00465B40(s32, s32);
extern s32 D_23AB18_[];
#define D_23AB18 (D_23AB18_[0])

/* Calls func_00465B40 with D_23AB18 and -1 and returns 0. */
s32 func_004CB270(void) {
    func_00465B40(D_23AB18, -1);
    return 0;
}
