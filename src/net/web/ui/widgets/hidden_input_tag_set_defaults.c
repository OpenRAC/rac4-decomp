/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HiddenInputTag HiddenInputTag;
struct HiddenInputTag {
    char _p0[0x1B8];
    s32 submit_as_encrypted;
};

s32 libc_memset(s32, s32, s32);
s32 web_copy_string(s32, void *, s32);
extern s32 str_hidden_input_tag[];

/* Clears the word at +0x1B8. */
void hidden_input_tag_set_defaults(HiddenInputTag *self) {
    web_copy_string((void *)((u8 *)self + 0x38), str_hidden_input_tag, 0x40);
    libc_memset((void *)((u8 *)self + 0xB4), 0, 0x100);
    self->submit_as_encrypted = 0;
}
