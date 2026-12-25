/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 web_copy_string(void *, void *, s32);
s32 text_input_tag_set_defaults();
extern s32 D_0019D798_[];
#define D_0019D798 (D_0019D798_[0])

/* Sets a password input's defaults: those of a text input, with its own tag name. */
void password_input_tag_set_defaults(void *tag) {
    text_input_tag_set_defaults();
    web_copy_string(tag + 0x38, &D_0019D798, 0x40);
}
