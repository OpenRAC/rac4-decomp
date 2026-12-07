/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct {
    s32 f0[0x22];
} Type1;

extern Type1 D_0016E550;
extern s32 D_0021DA34;

// Copies the 0x88-byte block to D_0016E550 and raises D_0021DA34.
void func_01EF505C(Type1 *src) {
    D_0016E550 = *src;
    D_0021DA34 = 1;
}
