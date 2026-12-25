/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 sha1_padding[];

/* Pads the message, appends the bit count, processes the last block and writes the digest
   big-endian, then clears the buffered count. */
void SHA1_Final(u8 *digest, u8 *ctx) {
    u8 *block;
    u8 *a1;
    u64 word;
    s32 v0;
    s32 word_index;
    s32 a0;

    block = ctx + 0x38;
    a1 = sha1_padding;
    v0 = *(s32 *)(ctx + 0xB8);
    word_index = v0 >> 2;
    a0 = v0 & 3;
    word = ((u64 *)block)[word_index];
    switch (a0) {
    case 0:
        word = (u64)sha1_padding[0] << 24;
        a1 = sha1_padding + 1;
    case 1:
        word |= (u64)*a1 << 16;
        a1 += 1;
    case 2:
        word |= (u64)*a1 << 8;
        a1 += 1;
    case 3:
        word |= *a1;
    }
    ((u64 *)block)[word_index] = word;
    word_index += 1;
    if (*(s32 *)(ctx + 0xB8) >= 0x38) {
        if (word_index < 0x10) {
            do {
                *(u64 *)(block + word_index * 8) = 0;
                word_index += 1;
            } while (word_index < 0x10);
        }
        (*(void (**)(u8 *, u8 *, s32))(ctx + 0xBC))(ctx, block, 0x40);
        word_index = 0;
    }
    if (word_index < 0xE) {
        do {
            *(u64 *)(block + word_index * 8) = 0;
            word_index += 1;
        } while (word_index < 0xE);
    }
    *(u64 *)(block + 0x70) = *(u64 *)(ctx + 0x30);
    *(u64 *)(block + 0x78) = *(u64 *)(ctx + 0x28);
    (*(void (**)(u8 *, u8 *, s32))(ctx + 0xBC))(ctx, block, 0x40);

    word = *(u64 *)(ctx + 0x0);
    a1 = digest;
    *a1 = (u8)((word >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(word & 0xFF);
    a1 += 1;
    word = *(u64 *)(ctx + 0x8);
    *a1 = (u8)((word >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(word & 0xFF);
    a1 += 1;
    word = *(u64 *)(ctx + 0x10);
    *a1 = (u8)((word >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(word & 0xFF);
    a1 += 1;
    word = *(u64 *)(ctx + 0x18);
    *a1 = (u8)((word >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(word & 0xFF);
    a1 += 1;
    word = *(u64 *)(ctx + 0x20);
    *a1 = (u8)((word >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((word >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(word & 0xFF);
    *(s32 *)(ctx + 0xB8) = 0;
}
