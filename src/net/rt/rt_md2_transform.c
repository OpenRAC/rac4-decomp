/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern u8 rt_md2_sbox[];

typedef struct B16 {
    u8 b[16];
} B16;
typedef struct Md2State {
    B16 f0;
    B16 f10;
} Md2State;

/* MD2 block transform: 18 rounds over a 48-byte work buffer using the substitution table, then
   updates the checksum. */
void rt_md2_transform(Md2State *context, B16 *block) {
    u8 x[0x30];
    u32 i;
    u32 j;
    u32 t;
    u32 v;
    u8 *p;

    *(B16 *)x = context->f0;
    *(B16 *)(x + 0x10) = *block;
    for (i = 0; i < 0x10; i++) {
        x[0x20 + i] = context->f0.b[i] ^ block->b[i];
    }
    t = 0;
    for (i = 0; i < 0x12; i++) {
        for (j = 0; j < 0x30; j++) {
            t = x[j] ^= rt_md2_sbox[t];
        }
        t = (t + i) & 0xFF;
    }
    context->f0 = *(B16 *)x;
    t = context->f10.b[15];
    for (i = 0; i < 0x10; i++) {
        t = context->f10.b[i] ^= rt_md2_sbox[block->b[i] ^ t];
    }
    libc_memset(x, 0, 0x30);
}
