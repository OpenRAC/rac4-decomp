/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

void **func_01EF3654(s32);
extern void **D_0016E5E4;
extern s32 D_00170AF0[];

/* Returns the single 4-byte factory object with the virtual table D_00170AF0, creating it in
   D_0016E5E4 on first use. */
void **func_01F0379C(void) {
    void **factory;

    if (D_0016E5E4 == NULL) {
        factory = func_01EF3654(4);
        *factory = D_00170AF0;
        D_0016E5E4 = factory;
    }
    return D_0016E5E4;
}
