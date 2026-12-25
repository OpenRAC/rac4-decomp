/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

void **func_01EF3654(s32);
extern void **D_0016E5D4;
extern s32 D_001709D0[];

/* Returns the single 4-byte factory object with the virtual table D_001709D0, creating it in
   D_0016E5D4 on first use. */
void **func_01F0044C(void) {
    void **factory;

    if (D_0016E5D4 == NULL) {
        factory = func_01EF3654(4);
        *factory = D_001709D0;
        D_0016E5D4 = factory;
    }
    return D_0016E5D4;
}
