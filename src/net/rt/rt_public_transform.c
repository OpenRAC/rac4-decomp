/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

void rt_public_transform_block(s32, s32, s32, s32);

/* Applies the exponent-17 transform with modulus mod to each whole 64-byte block from src to
   dst within size bytes. Returns the bytes processed. */
s32 rt_public_transform(s32 mod, s32 src, s32 dst, s32 size) {
    s32 done = 0;

    while (size >= 0x40) {
        rt_public_transform_block(mod, 0x11, src, dst);
        src += 0x40;
        dst += 0x40;
        size -= 0x40;
        done += 0x40;
    }
    return done;
}
