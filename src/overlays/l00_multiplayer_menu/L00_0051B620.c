#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern s32 D_0049FFA8[];
typedef struct { s32 v[16]; } Blk64;

// Mixes the 16-word block at arg0+0x14 with D_0049FFA8 over 18 rounds, copies it to arg0+0x54 and clears the scratch buffer.
void func_L00_0051B620(void *arg0, u8 *arg1) {
    s32 sp[48];
    u32 *p = (u32 *)((u8 *)arg0 + 0x14);
    u32 *w = (u32 *)((u8 *)arg0 + 0x54);
    u32 t;
    s32 i;
    s32 j;

    j = p[15];
    for (i = 0; i < 16; i++) {
        t = arg1[i];
        sp[i] = w[i];
        sp[i + 16] = t;
        sp[i + 32] = t ^ w[i];
        p[i] ^= D_0049FFA8[t ^ j];
        j = p[i];
    }
    t = 0;
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 48; j += 8) {
            sp[j] ^= D_0049FFA8[t];
            sp[j + 1] ^= D_0049FFA8[sp[j]];
            sp[j + 2] ^= D_0049FFA8[sp[j + 1]];
            sp[j + 3] ^= D_0049FFA8[sp[j + 2]];
            sp[j + 4] ^= D_0049FFA8[sp[j + 3]];
            sp[j + 5] ^= D_0049FFA8[sp[j + 4]];
            sp[j + 6] ^= D_0049FFA8[sp[j + 5]];
            sp[j + 7] ^= D_0049FFA8[sp[j + 6]];
            t = sp[j + 7];
        }
        t = (t + i) & 0xFF;
    }
    *(Blk64 *)w = *(Blk64 *)sp;
    func_0011A518(sp, 0, 0xC0);
}
