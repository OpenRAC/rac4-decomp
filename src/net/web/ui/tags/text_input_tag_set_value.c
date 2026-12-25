/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

s32 libc_strlen(s32);
s32 func_01EFC598(s32, s32, s32);
s32 assert_fail(void *, s32);
extern s32 D_0019D4A0[];

/* Sets the text input's value, asserting that it is shorter than 512 bytes. */
void text_input_tag_set_value(s32 tag, s32 value) {
    if (libc_strlen(value) >= 0x200) {
        assert_fail(D_0019D4A0, 0x240);
    }
    func_01EFC598(tag, value, libc_strlen(value));
}
