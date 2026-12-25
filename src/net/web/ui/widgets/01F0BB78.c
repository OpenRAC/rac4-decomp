/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

void **func_01EF3654(s32);
extern void **D_0016E66C;
extern s32 D_00171050[];

/* Returns the single factory of the 0xC8-byte widget, creating it on first use. */
void **func_01F0BB78(void) {
    void **factory;

    if (D_0016E66C == NULL) {
        factory = func_01EF3654(4);
        *factory = D_00171050;
        D_0016E66C = factory;
    }
    return D_0016E66C;
}
