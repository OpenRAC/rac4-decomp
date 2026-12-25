/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_memset(s32, s32, s32);

/* Zeroes the 200-byte value text. */
void mp_text_row_clear_value(s32 row) {
    libc_memset(row + 0x60, 0, 0xC8);
}
