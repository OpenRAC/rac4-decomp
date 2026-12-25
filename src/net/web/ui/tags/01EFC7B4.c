/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void libc_memset(void *, s32, s32);
extern void libc_memcpy(void *, void *, s32);
/* Copies a range of the text into a local buffer and does nothing with it; probably a debug
   print that was compiled out. */
void func_01EFC7B4(s32 message, s32 start, s32 end, u8 *text) {
    u8 buf[0x80];
    u32 n = end - start;
    if (n < 0x80) {
        libc_memset(buf, 0, 0x80);
        libc_memcpy(buf, text + start, n);
    }
}
