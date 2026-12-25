/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004E2A98. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 bn_num_bits(void *);
extern void libc_memset(void *, s32, s32);
extern s32 func_L00_005386D0(void *, u8 *);

typedef struct S {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    u8 p[0x28];
    u8 pub[0x14];
} S;

typedef struct C {
    u8 pad0[8];
    S *dh;
} C;

/* Command 8 of the DH method: writes the public value to buf, zero-padded to the prime's size,
   and stores the length; with a null buf only the length is reported. Returns 0, 2 for a wrong
   command or 3 if there is no public value. */
s32 dh_method_export_public(C *ctx, s32 command, u8 *buf, s32 *out_len) {
    S *dh;
    s32 len;
    s32 pad;
    s32 size;

    if (command != 8) {
        return 2;
    }
    dh = ctx->dh;
    if (!(dh->flags & 2)) {
        return 3;
    }
    size = (bn_num_bits(dh->p) + 7) / 8;
    len = (bn_num_bits(dh->pub) + 7) / 8;
    pad = size - len;
    if (buf != 0) {
        if (pad != 0) {
            libc_memset(buf, 0, pad);
        }
        *out_len = func_L00_005386D0(dh->pub, buf + pad) + pad;
    } else {
        *out_len = len + pad;
    }
    return 0;
}
