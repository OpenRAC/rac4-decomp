/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_strlen(s32);
s32 text_input_tag_set_text(s32, s32, s32);
s32 assert_fail(void *, s32);
extern s32 str_text_input_tag_cpp[];

/* Sets the text input's value, asserting that it is shorter than 512 bytes. */
void text_input_tag_set_value(s32 tag, s32 value) {
    if (libc_strlen(value) >= 0x200) {
        assert_fail(str_text_input_tag_cpp, 0x240);
    }
    text_input_tag_set_text(tag, value, libc_strlen(value));
}
