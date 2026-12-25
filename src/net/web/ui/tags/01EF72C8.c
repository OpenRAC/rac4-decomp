/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"

void **func_01EF3654(s32);
extern void **D_0016E57C;
extern s32 D_00170320[];

/* Returns this widget type's factory object, allocating it on first use. */
void **func_01EF72C8(void) {
    void **temp_v0;

    if (D_0016E57C == NULL) {
        temp_v0 = func_01EF3654(4);
        *temp_v0 = D_00170320;
        D_0016E57C = temp_v0;
    }
    return D_0016E57C;
}
