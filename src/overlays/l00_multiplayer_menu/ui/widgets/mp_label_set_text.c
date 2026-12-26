/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_memset(s32, s32, s32);
s32 libc_strlen(s32);
s32 libc_strncpy(s32, s32, s32);

/* Replaces the label's text with up to 0x34 characters of the string; does nothing for a null
   string. */
void mp_label_set_text(s32 label, s32 text) {
    s32 temp_s0;
    s32 temp_v0;

    if (text != 0) {
        temp_s0 = label + 0x18;
        libc_memset(temp_s0, 0, 0x34);
        temp_v0 = libc_strlen(text);
        libc_strncpy(temp_s0, text, (temp_v0 < 0x35) ? temp_v0 : 0x34);
    }
}
