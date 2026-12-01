#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Type1 {
    u8 pad0[0xA8];
    u8 fA8[0x10];
} Type1;
extern Type1 D_00171DB8;
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern u128 func_L01_004ED018(void *);
extern void func_L01_004E9948(void *, s32);
extern void func_L00_005C33C0(void *, void *, u128 *, void *, u128 *, s32, s32, f32);
extern u8 *func_L01_004EAD78(void *, u8 *, u8 *, void *, void *, void *, void *, s32);

s32 func_L01_004EB098(void *arg0, u8 *arg1) {
    u8 *p = *(u8 **)(arg1 + 0x2E0);
    u8 *a = *(u8 **)(p + 0x2B8);
    u8 *b = *(u8 **)(p + 0x2BC);
    s32 flags = 0;
    u8 *r;

    if (a != 0 && *(s16 *)(a + 0x3BA) == 0) {
        u8 *c = *(u8 **)(a + 0x2F00);
        u128 m = func_L01_004ED018(arg0);
        u8 k = D_00171DB8.fA8[*(s32 *)(a + 0x2F10)];

        if (k == 0) {
            *(u16 *)(arg1 + 0x260) |= 8;
        } else {
            *(u16 *)(arg1 + 0x260) &= ~8;
        }
        func_L01_004E9948(arg0, 0);
        func_L00_005C33C0(arg1 + 0x180, c, &m, *(u8 **)(arg1 + 0x2E0) + 0x250, &m, k, 0, 1.0f);
        func_L01_004E9948(arg0, 1);
        *(f32 *)(arg1 + 0x2FC) = *(f32 *)(arg1 + 0x1E0);
        *(f32 *)(arg1 + 0x2F8) = *(f32 *)(arg1 + 0x1C0);
        flags = *(s32 *)(c + 0x1A0) & 0x228;
        if (D_0021E8A4 == 0 && D_0021E8A8 == 0) {
            *(f32 *)(arg1 + 0x324) = *(f32 *)(arg1 + 0x2F8);
            *(f32 *)(arg1 + 0x328) = *(f32 *)(arg1 + 0x2FC);
            *(f32 *)(arg1 + 0x32C) = *(f32 *)(arg1 + 0x300);
            *(f32 *)(arg1 + 0x330) = *(f32 *)(arg1 + 0x304);
            flags |= *(s32 *)(c + 0x1A0) & 0x84;
        } else if (b == 0) {
            *(f32 *)(arg1 + 0x324) = *(f32 *)(arg1 + 0x2F8);
            *(f32 *)(arg1 + 0x32C) = *(f32 *)(arg1 + 0x300);
            *(f32 *)(arg1 + 0x328) = 0.0f;
            *(f32 *)(arg1 + 0x330) = 0.0f;
        }
    }
    if (b != 0) {
        r = func_L01_004EAD78(arg0, arg1, b, arg1 + 0x324, arg1 + 0x32C, arg1 + 0x328, arg1 + 0x330, 0);
        if (*(s16 *)(b + 0x3BA) != 0) {
            return flags;
        }
        if (*(s32 *)(r + 0x1A0) & 0x28) {
            flags |= 0x84;
        }
    }
    return flags;
}
