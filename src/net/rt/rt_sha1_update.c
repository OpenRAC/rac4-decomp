/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u8 b[0x40];
} Sha1Block;

extern void libc_memcpy(u8 *, u8 *, s32);
extern void rt_sha1_transform(u8 *);
extern void rt_sha1_swap_block(u8 *, s32, s32);

/* Adds len bytes to the hash state: bit count at 0x58/0x5C, 64-byte blocks run through the transform. */
void rt_sha1_update(u8 *ctx, u8 *data, u32 len) {
    u32 old;
    u32 n;

    old = *(u32 *)(ctx + 0x58);
    *(u32 *)(ctx + 0x58) = old + (len << 3);
    if (*(u32 *)(ctx + 0x58) < old) {
        *(u32 *)(ctx + 0x5C) += 1;
    }
    *(u32 *)(ctx + 0x5C) += len >> 29;
    n = (old >> 3) & 0x3F;
    if (n != 0) {
        u8 *p = ctx + n;
        n = 0x40 - n;
        if (len < n) {
            libc_memcpy(p, data, len);
            return;
        }
        libc_memcpy(p, data, n);
        data += n;
        len -= n;
        rt_sha1_swap_block(ctx, 0x40, *(s32 *)(ctx + 0x54));
        rt_sha1_transform(ctx);
    }
    while (len >= 0x40) {
        *(Sha1Block *)ctx = *(Sha1Block *)data;
        data += 0x40;
        len -= 0x40;
        rt_sha1_swap_block(ctx, 0x40, *(s32 *)(ctx + 0x54));
        rt_sha1_transform(ctx);
    }
    libc_memcpy(ctx, data, len);
}
