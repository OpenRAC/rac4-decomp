#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type1;

extern Type1 D_L01_003B1D50;
extern s32 *func_L01_0068EC48(u8 *arg0);
extern s32 func_0054BCF0(const u8 *inventory, s32 slot, s32 kind);
extern s32 func_0047A660(u128, u128, u128 *, s32, s32, s32 *,
                         f32, f32, f32, f32, f32, s32, Type1 *, s32, s32, s32, s32);

/* Copies a 24-byte template, calls func_0047A660 with the owner state and stores the result at vars + 0x44. */
void func_L01_0040B5D0(u8 *moby, u8 *owner, u128 pos) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    Type1 tmpl = D_L01_003B1D50;
    u128 out;
    s32 *slot;
    f32 level;

    slot = func_L01_0068EC48(owner);
    level = func_0054BCF0(*(u8 **)(owner + 0x26E4), 7, 3);
    *(s32 *)(vars + 0x44) = func_0047A660(pos, *(u128 *)(owner + 0x5C0), &out, 0, 0, slot,
                                          (level * 0.01f + 0.125f) * 3.1415927f, 0.7853982f,
                                          level + 14.0f, 0.0f, 0.0f, 0, &tmpl,
                                          1, *(s16 *)(owner + 0x2F8), 0, 0);
}
