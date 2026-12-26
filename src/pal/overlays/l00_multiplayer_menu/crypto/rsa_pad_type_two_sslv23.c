/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 rsa_pad_type_two(void *, u8 *, s32, u8 *, s32, u32);
extern s32 crypto_random_bytes(void *, s32, s32);
extern void *libc_memset(void *, s32, u32);

/* Pads a message for RSA with block type 2 and random nonzero bytes. With flag 0x800 it ends the
   random bytes with eight 0x03 bytes; without it, it uses the plain type 2 padding. Returns 0, 1
   if the message is too long or 2 without a random source. */
s32 rsa_pad_type_two_sslv23(void *stream, u8 *output, s32 capacity, u8 *input, s32 length, u32 flags)
{
    s32 i;
    u8 *padding;
    s32 count;
    s32 overhead;

    if (!(flags & 0x800)) {
        return rsa_pad_type_two(stream, output, capacity, input, length, (s32)flags & ~0x800);
    }
    if (stream == NULL) {
        return 2;
    }
    if (capacity < length + 11) {
        return 1;
    }
    padding = output + capacity - length;
    for (i = length - 1; i >= 0; i--) {
        padding[i] = input[i];
    }
    overhead = length + 3;
    padding = output;
    *padding++ = 0;
    count = capacity - overhead - 8;
    *padding++ = 2;
    crypto_random_bytes(stream, (s32)padding, count);
    for (i = 0; i < count; i++) {
        if (padding[i] == 0) {
            crypto_random_bytes(stream, (s32)(padding + i), 1);
            i--;
        }
    }
    padding += count;
    libc_memset(padding, 3, 8);
    padding[8] = 0;
    return 0;
}
