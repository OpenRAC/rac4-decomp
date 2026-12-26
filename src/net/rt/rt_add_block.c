/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
extern void *libc_memcpy(void *, void *, s32);
extern void rt_integer_add(u8 *, u8 *);
/* Adds the 64-byte number src to the 64-byte number a as integers and keeps the low 64 bytes in a. */
void rt_add_block(u8 *dst, u8 *src) {
    u8 dst_number[512];
    u8 src_number[512];
    libc_memset(dst_number, 0, sizeof(dst_number));
    libc_memset(src_number, 0, sizeof(src_number));
    libc_memcpy(dst_number, dst, 0x40);
    libc_memcpy(src_number, src, 0x40);
    rt_integer_add(dst_number, src_number);
    libc_memcpy(dst, dst_number, 0x40);
}
