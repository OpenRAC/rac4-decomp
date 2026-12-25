/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 assert_fail(void *, s32);
extern s32 D_0019C2D8_[];
#define D_0019C2D8 (D_0019C2D8_[0])

/* Raises an assertion. */
void func_01EED4B4(void) {
    assert_fail(&D_0019C2D8, 0xE0);
}
