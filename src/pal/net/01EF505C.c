/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    s32 f0[0x22];
} Type1;

extern Type1 D_0016E550;
/* PAL network flag at 0x21DA34, distinct from the US display state. */
extern s32 D_21DA34__pal;

// Copies the 0x88-byte block to D_0016E550 and raises D_21DA34__pal.
void func_01EF505C__pal(Type1 *src) {
    D_0016E550 = *src;
    D_21DA34__pal = 1;
}
