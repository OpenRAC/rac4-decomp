/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_memset(s32, s32, s32);

/* Zeroes the text and its 200-byte second buffer at +0x3D4. */
void mp_text_field_clear(s32 field) {
    libc_memset(field + 0x60, 0, 0xC8);
    libc_memset(field + 0x3D4, 0, 0xC8);
}
