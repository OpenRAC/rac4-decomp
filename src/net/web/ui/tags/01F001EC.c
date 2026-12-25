/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

void **func_01EF3654(s32);
extern void **D_0016E5D0;
extern s32 D_00170940[];

/* Returns the single 4-byte factory object with the virtual table D_00170940, creating it in
   D_0016E5D0 on first use. */
void **func_01F001EC(void) {
    void **factory;

    if (D_0016E5D0 == NULL) {
        factory = func_01EF3654(4);
        *factory = D_00170940;
        D_0016E5D0 = factory;
    }
    return D_0016E5D0;
}
