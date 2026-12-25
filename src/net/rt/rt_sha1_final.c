/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern void func_01EAED20(u8 *);
extern void func_01EB0C70(u8 *, s32, s32);
extern void func_01EB0CA0(u8 *, u8 *, u32);

/* Finishes a SHA-1 style hash: pads the block, appends the bit count, runs the last transform
   and writes len bytes of digest to out (at most 20, the rest zero). */
void rt_sha1_final(u8 *context, u8 *out, u32 len) {
    s32 pad_len;
    u8 *p;

    pad_len = *(s32 *)(context + 0x58);
    pad_len = (pad_len >> 3) & 0x3F;
    p = context + pad_len;
    pad_len = 0x3F - pad_len;
    *p++ = 0x80;
    if (pad_len < 8) {
        libc_memset(p, 0, pad_len);
        func_01EB0C70(context, 0x40, *(s32 *)(context + 0x54));
        func_01EAED20(context);
        libc_memset(context, 0, 0x38);
    } else {
        libc_memset(p, 0, pad_len - 8);
    }
    *(s32 *)(context + 0x38) = *(s32 *)(context + 0x5C);
    *(s32 *)(context + 0x3C) = *(s32 *)(context + 0x58);
    func_01EB0C70(context, 0x38, *(s32 *)(context + 0x54));
    func_01EAED20(context);
    if (len > 0x14) {
        libc_memset(out + 0x14, 0, len - 0x14);
        len = 0x14;
    }
    func_01EB0CA0(out, context + 0x40, len);
    *(s32 *)context = 0;
}
