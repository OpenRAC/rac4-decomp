#include "common.h"

#include "vu0.h"
extern s32 func_L00_005BC980(void *);
extern f32 func_L00_005BCEC8(f32, f32);
extern s32 func_L00_005E6058(void *, s32, s32);
extern s32 func_L00_005E60D0(s32, s32);
extern void func_L00_005E75B0(void *, s32, s32, f32);
extern void func_L00_005EA368(void *, f32, void *, f32, f32, f32, s32);
extern int func_L01_004BC7A0(void *);
extern s32 func_L01_004BC818(u8 *);
extern s32 func_L01_004BCB28(u8 *);
extern void func_L01_004BCB78(u8 *);
extern s32 func_L01_0056DB18(s32);
extern void func_L01_00591BD8(u8 *, s32, s32);
extern s32 D_0021E824, D_0021E828, D_171C14[];
s32 D_0021DDB4 = 0;
extern u8 *D_222D14, *D_3660F8[];
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18; f32 f1C; u8 pad[16]; vu0_q f30; } Type1;

static __inline__ f32 func_004BC1B8_angle(Type1 *p, u8 *a0) {
    vu0_q v = p->f30;
    vu0_q w = *(vu0_q *)(a0 + 0x10);
    return func_L00_005BCEC8(vec_x(v) - vec_x(w), vec_y(v) - vec_y(w));
}

static __inline__ int claim(u8 *p, int m) {
    if (!(*p & m)) { *p |= m; return 1; }
    return 0;
}

static __inline__ int claim1(u8 *p) {
    if ((*p ^ 1) & 1) { *p |= 1; return 1; }
    return 0;
}

/* Update visibility, timers, targeting and the corresponding object entry. */
void func_L01_004BC1B8(u8 *a0) {
    Type1 *p = *(Type1 **)(a0 + 0xAC);
    u8 *q;
    s32 state, i;
    if (func_L01_004BC7A0(a0)) return;
    if (D_0021E824 == 0 && D_0021E828 == 0 && !(D_171C14[0] & 0x10000000)) {
        a0[0x31] = 0;
        *(u16 *)(a0 + 0x34) |= 1;
        return;
    }
    if (D_0021DDB4 == 2) {
        a0[0x31] = 0;
        *(u16 *)(a0 + 0x34) |= 1;
        *(u16 *)(D_222D14 + p->f8 * 256 + 0x34) |= 1;
        D_222D14[p->f8 * 256 + 0x31] = 0;
    } else {
        a0[0x31] = 1;
        *(u16 *)(a0 + 0x34) &= ~1;
        *(u16 *)(D_222D14 + p->f8 * 256 + 0x34) &= ~1;
        D_222D14[p->f8 * 256 + 0x31] = 1;
    }
    switch (a0[0x69]) {
    case 0:
        if (claim(a0 + 0xBE, 2)) {
            p->f18 = (s32)(60.0f * (f32)func_L00_005E60D0(7, 9));
            func_L01_004BCB78(a0);
        }
        if (func_L00_005BC980(&p->f18)) {
            p->f18 = (s32)(60.0f * (f32)func_L00_005E60D0(7, 9));
            func_L01_004BCB78(a0);
        }
        if (func_L01_0056DB18(p->f0))
            func_L01_00591BD8(a0, 1, 1);
        break;
    case 1:
        if (claim(a0 + 0xBE, 2)) {
            p->f18 = (s32)(60.0f * (f32)func_L00_005E60D0(7, 9));
            func_L01_004BCB78(a0);
            p->f14 = (s32)(60.0f * (f32)func_L00_005E60D0(20, 40));
        }
        state = a0[0x20];
        if (state == 1) {
            if (func_L00_005BC980(&p->f18)) {
                p->f18 = (s32)(60.0f * (f32)func_L00_005E60D0(7, 9));
                func_L01_004BCB78(a0);
            }
            if (a0[0x20] == state && func_L00_005BC980(&p->f14) && func_004BC1B8_angle(p, a0) < 3.0f) {
                p->f14 = (s32)(60.0f * (f32)func_L00_005E60D0(20, 40));
                if (func_L01_004BC818(a0)) func_L01_00591BD8(a0, 2, -1);
            }
        }
        if (!func_L01_0056DB18(p->f4)) func_L01_00591BD8(a0, 1, 0);
        break;
    }
    switch (a0[0x20]) {
    case 1:
        if (claim1(a0 + 0xBE)) {
            p->f10 = (s32)(60.0f * (f32)func_L00_005E60D0(3, 6));
            func_L00_005E75B0(a0, 0, 10, 0.0f);
        }
        if (func_L00_005BC980(&p->f10)) {
            p->f10 = (s32)(60.0f * (f32)func_L00_005E60D0(3, 6));
            func_L00_005E75B0(a0, func_L00_005E60D0(0, 2), 10, 0.0f);
        }
        break;
    case 2:
        if (claim1(a0 + 0xBE)) {
            func_L00_005E75B0(a0, 3, 10, 0.0f);
        }
        for (i = 0, q = D_3660F8[0]; i < 10; q = D_3660F8[++i]) {
            if (q && func_L00_005E6058(q + 0xA0, p->f4, 0)) {
                p->f30 = *(vu0_q *)(q + 0xA0);
                break;
            }
        }
        if (!func_L01_004BCB28(a0)) func_L01_00591BD8(a0, 1, 1);
        break;
    }
    func_L00_005EA368(a0 + 0xF8, func_004BC1B8_angle(p, a0), &p->f1C, 0.0034906587f, 0.0034906587f, 0.15707964f, 0);
    *(vu0_q *)(D_222D14 + p->f8 * 256 + 0xF0) = *(vu0_q *)(a0 + 0xF0);
}
