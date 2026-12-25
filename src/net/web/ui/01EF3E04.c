/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 libc_strlen(s32);
s32 assert_fail(void *, s32);
extern s32 D_0019C7B8[];

/* Returns the widget's name string at offset 0x38, asserting that it is not empty. */
s32 func_01EF3E04(s32 widget) {
    s32 name;

    name = widget + 0x38;
    if (libc_strlen(name) == 0) {
        assert_fail(D_0019C7B8, 0x12E);
    }
    return name;
}
