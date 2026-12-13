#include "common.h"

typedef struct Type2 {
    u8 pad0[0x2B8];
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x28];
    f32 f2E8;
    u8 pad2EC[0x44];
    s32 f330;
} Type2;

typedef struct Type1 {
    u8 pad0[0x170];
    Type2 *f170;
} Type1;

typedef struct Type0 {
    u8 pad0[0x10];
    f32 f10[4];
    u8 pad20[0x12];
    s16 f32;
    u8 pad34[0x33];
    u8 f67;
    u8 pad68[0x44];
    Type1 *fAC;
} Type0;

extern s32 D_00222928;
extern s32 D_0021E694;
extern s32 D_0021E698;
extern s32 func_00452D98(void *context, const f32 *position, f32 radius, f32 value);
extern void func_L05_0046A7B0(Type0 *arg0);
extern void func_L05_0046AAD0(Type0 *arg0);
extern void func_L05_0046AF68(Type0 *arg0);

/* Returns unless f170->f2E8 > 0, f170->f330 is zero, f67 is not 7, 8, 10 or 11 and func_00452D98 does not return -1; then calls 0046BA40 if f2B8 is set, 0046BD60 if f2BC is set or both D_0021E694/58 are zero with f2B8 set, and always 0046C1F8. */
void func_L05_0046B318(Type0 *arg0) {
    Type1 *s = arg0->fAC;
    Type2 *p;

    if (s->f170->f2E8 <= 0.0f) {
        return;
    }
    if (s->f170->f330 != 0) {
        return;
    }
    if (arg0->f67 == 7 || arg0->f67 == 8 || arg0->f67 == 10 || arg0->f67 == 11) {
        return;
    }
    if (func_00452D98(&D_00222928, arg0->f10, (f32)arg0->f32, 3.5f) == -1) {
        return;
    }
    if (s->f170->f2B8 != 0) {
        func_L05_0046A7B0(arg0);
    }
    p = s->f170;
    if (p->f2BC != 0 || (D_0021E694 == 0 && D_0021E698 == 0 && p->f2B8 != 0)) {
        func_L05_0046AAD0(arg0);
    }
    func_L05_0046AF68(arg0);
}
