/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern u8 D_00196820[];

typedef struct B16 {
    u8 b[16];
} B16;
typedef struct Ctx {
    B16 f0;
    B16 f10;
} Ctx;

/* Processes one 16-byte block: 18 rounds over a 48-byte buffer, then updates the check bytes and clears the buffer. */
void func_01EB0EE8(Ctx *arg0, B16 *arg1) {
    u8 x[0x30];
    u32 i;
    u32 j;
    u32 t;
    u32 v;
    u8 *p;

    *(B16 *)x = arg0->f0;
    *(B16 *)(x + 0x10) = *arg1;
    for (i = 0; i < 0x10; i++) {
        x[0x20 + i] = arg0->f0.b[i] ^ arg1->b[i];
    }
    t = 0;
    for (i = 0; i < 0x12; i++) {
        for (j = 0; j < 0x30; j++) {
            t = x[j] ^= D_00196820[t];
        }
        t = (t + i) & 0xFF;
    }
    arg0->f0 = *(B16 *)x;
    t = arg0->f10.b[15];
    for (i = 0; i < 0x10; i++) {
        t = arg0->f10.b[i] ^= D_00196820[arg1->b[i] ^ t];
    }
    func_0011A518(x, 0, 0x30);
}
