#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 D_0021DE40;
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern s32 D_00223AD0;
extern u128 func_004FF8C0(void *, f32, f32, f32);
extern u128 func_L01_004ED018(void *);
extern s32 func_L01_004EE230(void *, void *, void *, void *, void *, s32);
extern s32 func_L01_004ED9A0(void *, void *, void *, s32);
extern void func_L01_004EDC50(void *, void *, s32);
extern void func_L01_004EDD38(void *, void *, void *, u128, void *, s32);
extern s32 func_L01_004EC4A8(void *, void *, void *);
extern s32 func_L01_006BA920(void *, s32, u8, s32, s32, s32);

void func_L01_004EE648(u8 *arg0) {
    s32 buf[4];
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    u8 *a = *(u8 **)(vars + 0x2E0);
    u8 *b = *(u8 **)(a + 0x2B8);
    u128 m;
    s32 r;
    s32 due;
    u8 k;

    if (b == 0) {
        return;
    }
    if (b[0x266D] == 0) {
        return;
    }
    if (*(f32 *)(a + 0x2E8) <= 0.0f) {
        return;
    }
    k = arg0[0x67];
    if (k == 10) {
        return;
    }
    if (k == 11) {
        return;
    }
    if (k == 7) {
        return;
    }
    if (k == 8) {
        return;
    }
    due = 0;
    if (0.0f < *(f32 *)(vars + 0x308)) {
        s32 t = (s32)((1.0f - *(f32 *)(vars + 0x308) / 0.26179942f) * 14.0f) + 3;
        due = D_0021DE40 >= *(s32 *)(vars + 0x30C) + t;
    }
    m = func_004FF8C0(&D_00223AD0, 1.0f, *(f32 *)(vars + 0x2F8), -*(f32 *)(vars + 0x2FC));
    func_L01_004ED018(arg0);
    r = func_L01_004EE230(arg0, vars, b, buf, vars + 0x2EC, 1);
    if (D_0021E8A4 == 0 && D_0021E8A8 == 0) {
        func_L01_004EDC50(arg0, vars, func_L01_004ED9A0(arg0, vars, b, 0));
        func_L01_004EDD38(arg0, vars, b, m, vars + 0x338, 1);
    }
    if (due) {
        func_L01_006BA920(b, 0xF, a[0x2DE], r, (s32)buf, 0);
        a[0x2DE] = (a[0x2DE] + 1) % 6;
        *(s32 *)(vars + 0x30C) = D_0021DE40;
    }
    if (D_0021E8A4 != 0 || D_0021E8A8 != 0) {
        return;
    }
    if (vars[0x33D] != 0) {
        r = func_L01_004EC4A8(arg0, vars, buf);
        func_L01_006BA920(b, 0x10, vars[0x33D], r, (s32)buf, 0);
        vars[0x33D] = 0;
    }
}
