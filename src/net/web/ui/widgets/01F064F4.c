/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

void **func_01EF3654(s32);
extern void **D_0016E600;
extern s32 D_00170D78[];

/* Returns the single 4-byte factory object with the virtual table D_00170D78, creating it in
   D_0016E600 on first use. */
void **func_01F064F4(void) {
    void **factory;

    if (D_0016E600 == NULL) {
        factory = func_01EF3654(4);
        *factory = D_00170D78;
        D_0016E600 = factory;
    }
    return D_0016E600;
}
