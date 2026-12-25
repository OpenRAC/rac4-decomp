/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

s32 web_copy_string(s32, s32, s32);
s32 assert_fail(void *, s32);
extern s32 D_0019C400[];

/* Copies a name of up to 16 bytes into the manager at 0x311C, asserting that it is not null. */
void func_01EEED4C(s32 manager, s32 name) {
    if (name == 0) {
        assert_fail(D_0019C400, 0x250);
    }
    web_copy_string(manager + 0x311C, name, 0x10);
}
