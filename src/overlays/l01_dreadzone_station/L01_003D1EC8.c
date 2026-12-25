#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Slot {
    u8 pad0[0x3C];
    u8 *x3C;
} Slot;

extern Slot D_002423C0[];
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 D_0021EBD8;
extern s32 D_00222B20[2];
extern s32 D_00222B50[2];
extern void func_0046BDD0(void *);
extern void func_00473A88(u8 *, s32, s32);
extern u8 *func_00474DD0(u8 *, s32, s32);
extern void func_0046C1D8(u8 *, s32 *, s32 *);
extern f32 func_004725D8(f32, f32);
extern u128 func_L01_0059EF68(u8 *, u128, f32, f32, f32);
extern void func_L01_00552758(void *, u128, u128, f32, s32, s32, s32, s32);
extern void func_0047B320(u8 *, s32, u128, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L00_005F08A0(u8 *);
extern void *func_L01_005A0A30(void *, s32, s32);
extern s32 func_004E1F90(s32, s32, u8 *);

/* Runs a light fixture: waits to be lit, then bursts with a flash and a sound and removes itself; pos is read before it is set, as on the disc. */
void func_L01_003D1EC8(u8 *moby) {
    u128 pos[1];
    /* FAKEMATCH: the 0 is never read. A first use in front of the switch makes cse keep at as a copy of its own beside pos[0]. */
    u128 at = 0;
    u8 *r;
    s32 a;
    s32 b;
    f32 size;

    if (D_0021E824 == 0 && D_0021E828 == 1 && D_0021EBD8 < 8) {
        func_0046BDD0(moby);
        return;
    }
    switch (moby[0x20]) {
    case 0:
        moby[0x2C] = 0xFF;
        func_00473A88(moby, 1, -1);
        break;
    case 1:
        if (moby[0x2C] == 0xFF || (&D_002423C0[0] + moby[0x2C])->x3C != moby) {
            r = 0;
        } else {
            r = func_00474DD0(moby, 0x0FFFFFFF, 0);
        }
        if (r != 0) {
            func_00473A88(moby, 2, -1);
        }
        break;
    case 2:
        size = 1.0f;
        func_0046C1D8(moby, &a, &b);
        pos[0] = func_L01_0059EF68(moby, pos[0], *(f32 *)(moby + 0x70) * 0.0f, *(f32 *)(moby + 0x70) * -5.5f, *(f32 *)(moby + 0x70) * 6.75f);
        at = pos[0];
        func_L01_00552758(D_00222B20, at, *(u128 *)(moby + 0xE0), func_004725D8(size, 4.0f), 0x7F808080, 0x808080, 1, 1);
        func_0047B320(moby, a, *(u128 *)D_00222B50, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, size, size, 0x23, 0, 3, 0, 0);
        func_L00_005F08A0(moby);
        func_L01_005A0A30(moby, 0x2464, 0);
        func_004E1F90(0, 0, moby);
        func_0046BDD0(moby);
        break;
    }
}
