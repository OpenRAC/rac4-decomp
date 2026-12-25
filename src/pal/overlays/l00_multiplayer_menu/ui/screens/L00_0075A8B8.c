/* cflags: @ee29 -O2 -G8 -Wuninitialized */
#include "common.h"

extern s16 func_L00_005C9580(void);
extern s32 D_0022168C;

/* Sets D_0022168C to 6 when func_L00_005C9580 returns 2 and to 7 otherwise, and returns the
   value written. */
s32 func_L00_0075A8B8(void) {
    s32 result;
    if (func_L00_005C9580() == 2) {
        D_0022168C = result = 6;
    } else {
        D_0022168C = result = 7;
    }
    return result;
}
