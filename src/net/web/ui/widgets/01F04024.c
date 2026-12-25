/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

void **func_01EF3654(s32);
extern void **D_0016E5EC;
extern s32 D_00170C10[];

/* Returns the single 4-byte factory object with the virtual table D_00170C10, creating it in
   D_0016E5EC on first use. */
void **func_01F04024(void) {
    void **factory;

    if (D_0016E5EC == NULL) {
        factory = func_01EF3654(4);
        *factory = D_00170C10;
        D_0016E5EC = factory;
    }
    return D_0016E5EC;
}
