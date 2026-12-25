/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_strlen(void *);
extern void text_input_tag_measure_string_range(u8 *, u8 *, s32, s32);
/* Measures a range of a password input as drawn, with asterisks in place of its value. */
void password_input_tag_measure_range(u8 *tag, s32 start, s32 end) {
    u8 mask[0x200];
    libc_memset(mask, 0, 0x200);
    libc_memset(mask, 0x2A, libc_strlen(tag + 0xB8));
    text_input_tag_measure_string_range(tag, mask, start, end);
}
