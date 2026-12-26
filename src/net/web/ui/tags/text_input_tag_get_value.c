/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_strlen(s32);
s32 assert_fail(void *, s32);
extern s32 str_text_input_tag_cpp[];

/* Returns the text input's value buffer, asserting that the string is shorter than 512 bytes. */
s32 text_input_tag_get_value(s32 tag) {
    s32 value;

    value = tag + 0xB8;
    if (libc_strlen(value) >= 0x200) {
        assert_fail(str_text_input_tag_cpp, 0x247);
    }
    return value;
}
