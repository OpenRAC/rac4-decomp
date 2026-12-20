/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

struct D3AAED8 {
    s32 unk0[5];
    s32 unk14;
};

struct D24AD20 {
    u8 pad0[0xC];
    s32 unkC;
};

extern struct D3AAED8 D_003AAED8[];
extern struct D24AD20 D_0024AD20;
extern s32 func_L01_004BDA50(u8 *);
extern s32 func_0045E360(s32);

s32 func_L01_004BDAE8(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);
    s32 s0;

    if (func_L01_004BDA50(arg0) == 0) {
        return 0;
    }
    for (s0 = 0; s0 < 3; s0++) {
        s32 a0 = D_003AAED8[*(s32 *)(s1 + 0x380)].unk0[s0];

        if (a0 != -1 && D_0024AD20.unkC == func_0045E360(a0) &&
            ((D_003AAED8[*(s32 *)(s1 + 0x380)].unk14 >> s0) & 1) != 0) {
            return 1;
        }
    }
    return 0;
}
