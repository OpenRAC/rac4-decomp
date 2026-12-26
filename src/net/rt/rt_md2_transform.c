/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern u8 rt_md2_sbox[];

typedef struct Md2Block {
    u8 b[16];
} Md2Block;
typedef struct Md2State {
    Md2Block digest;
    Md2Block checksum;
} Md2State;

/* MD2 block transform: 18 rounds over a 48-byte work buffer using the substitution table, then
   updates the checksum. */
void rt_md2_transform(Md2State *context, Md2Block *block) {
    u8 x[0x30];
    u32 i;
    u32 j;
    u32 t;
    u32 v;
    u8 *p;

    *(Md2Block *)x = context->digest;
    *(Md2Block *)(x + 0x10) = *block;
    for (i = 0; i < 0x10; i++) {
        x[0x20 + i] = context->digest.b[i] ^ block->b[i];
    }
    t = 0;
    for (i = 0; i < 0x12; i++) {
        for (j = 0; j < 0x30; j++) {
            t = x[j] ^= rt_md2_sbox[t];
        }
        t = (t + i) & 0xFF;
    }
    context->digest = *(Md2Block *)x;
    t = context->checksum.b[15];
    for (i = 0; i < 0x10; i++) {
        t = context->checksum.b[i] ^= rt_md2_sbox[block->b[i] ^ t];
    }
    libc_memset(x, 0, 0x30);
}
