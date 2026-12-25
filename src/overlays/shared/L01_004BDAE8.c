/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/game.h"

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
extern s32 message_index_find(s32);

/* Returns 1 when one of the three entries of the pvar's D_003AAED8 row has its mask bit set and
   its message index equals the word at D_0024AD20+0xC, else 0. */
s32 func_L01_004BDAE8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 i;

    if (func_L01_004BDA50(moby) == 0) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        s32 entry = D_003AAED8[*(s32 *)(pvars + 0x380)].unk0[i];

        if (entry != -1 && D_0024AD20.unkC == message_index_find(entry) &&
            ((D_003AAED8[*(s32 *)(pvars + 0x380)].unk14 >> i) & 1) != 0) {
            return 1;
        }
    }
    return 0;
}
