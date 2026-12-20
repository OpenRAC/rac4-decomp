/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

struct D171D38 {
    u8 unk0[0x18];
    s32 unk18[1][4];
    u8 unk28[0x20];
    s32 unk48[1][4];
};

extern s32 D_001711D0[];
extern s32 D_00171E78[][10];
extern struct D171D38 D_00171D38;
extern s32 D_00171E00[][10];

extern void func_00522868(void *, s32);
extern void func_L01_00456190(void);

void func_L01_00454EE0(u8 *arg0) {
    u8 *s0 = *(u8 **)(arg0 + 0xAC);

    D_00171E78[D_001711D0[*(s32 *)(*(u8 **)(s0 + 0x48) + 0x2F10)]][*(u8 *)(s0 + 0x3C)] = 0;
    D_00171D38.unk48[D_001711D0[*(s32 *)(*(u8 **)(s0 + 0x48) + 0x2F10)]][*(u8 *)(s0 + 0x3C)] = 0;
    D_00171E00[D_001711D0[*(s32 *)(*(u8 **)(s0 + 0x48) + 0x2F10)]][*(u8 *)(s0 + 0x3C)] = 0;
    D_00171D38.unk18[D_001711D0[*(s32 *)(*(u8 **)(s0 + 0x48) + 0x2F10)]][*(u8 *)(s0 + 0x3C)] = 0;

    if (*(s32 *)s0 == 0) {
        func_00522868(*(void **)(s0 + 0x48), 2);
    } else {
        func_00522868(*(void **)(s0 + 0x48), 3);
    }
    *(s16 *)(s0 + 0x40) = 0;
    *(s32 *)(s0 + 0x44) = 0;
    *(s32 *)(s0 + 0x68) = 0;
    *(s32 *)(s0 + 0x6C) = 0;
    func_L01_00456190();
}
