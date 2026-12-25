/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

void **func_01EF3654(s32);
extern void **D_0016F6B0;
extern s32 D_00171138[];

/* Returns the single factory of the 0xB4-byte widget, creating it on first use. */
void **func_01F0C390(void) {
    void **factory;

    if (D_0016F6B0 == NULL) {
        factory = func_01EF3654(4);
        *factory = D_00171138;
        D_0016F6B0 = factory;
    }
    return D_0016F6B0;
}
