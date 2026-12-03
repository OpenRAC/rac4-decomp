#include "common.h"

typedef void Type1;

extern void func_0011A518(void *, s32, s32);
void func_005D39D8(void *, s32 *);
void func_005D3AA0(void *, s32 *);
void func_L00_005AD338(void);
extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_L00_005BCBF0(void *, void *, s32);
extern s32 func_L00_005CFD88(s32 arg0, s32 arg1, s32 arg2);
void func_L00_005D2398(void);
void func_L00_005D2498(void *);
extern void func_L00_005D2828(s32 *arg0, s32 *arg1);
void func_L00_005D28F8(void *, s32 *);
void func_L00_005D2A10(void *, s32 *);
void func_L00_005D2B18(void *, void *, s32 *);
void func_L00_005D2BE8(void *, s32 *, s32);
void func_L00_005D2F20(s32 *);
void func_L00_005D3068(void *, void *, s32 *);
void func_L00_005D3140(void *, void *, s32 *);
extern void func_L00_005D3228(s32 *base, s32 arg1, s32 *position, Type1 *start, Type1 *end);
extern void func_L00_005D3318(s32 *arg0, u8 *arg1, s32 *arg2);
extern void func_L00_005D3380(s32 *arg0, u8 *arg1);
void func_L00_005D33D8(void *, s32 *, s32 *);
extern void func_L00_005D3540(s32 *p, s32 arg1, s32 *position);
void func_L00_005D3618(void *, s32 *);
void func_L00_005D36E0(void *, s32 *);
void func_L00_005D3830(void *, s32 *);
void func_L00_005D3910(void *, s32 *);
void func_L00_005D3B70(void *, s32 *);
void func_L00_005D3BD8(s32 *);
void func_L00_005D3C40(void *, s32 *);
extern u8 D_0023FF00[];
extern s32 D_00269DA0[];
extern u8 D_004C8F48[];
extern s32 D_0021EA80;
extern u8 D_00171DF5[];
s32 D_0021E948 = 0;
s32 D_0021E94C = 0;
s32 D_0021E950 = 0;
extern s32 D_0021E96C;
extern s32 D_0021E970;

// Builds the per-frame tables: runs the link pass over the object's sub-blocks and fills D_0023FF00 and D_004C8F48.
s32 func_L00_005D41D8(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x80];
    s32 sp80;
    s32 sp84;
    s32 *p80;
    u8 *g1;
    u8 *g2;
    u8 *g3;
    u8 *s0;
    u8 *s4;
    u8 *s1;
    s32 var_a1;
    s32 *var_a2;
    s32 t;
    s32 r;
    s32 v;

    s1 = (u8 *)arg0;
    sp80 = arg2;
    s4 = s1 + *(s32 *)(s1 + 0x40);
    sp84 = 0;
    s0 = s1 + *(s32 *)(s1 + 0x44);
    func_L00_005D2398();
    if (*(s32 *)s1 != 0) {
        func_L00_005D2498(s1 + *(s32 *)s1);
    }
    g1 = D_0023FF00;
    *(s32 *)(g1 + 0x80) = sp80;
    p80 = &sp80;
    if (*(s32 *)(s1 + 0xC) != 0) {
        func_L00_005D2828((s32 *)(s1 + *(s32 *)(s1 + (D_00171DF5[0] << 2) + 0xC)), p80);
    }
    if (*(s32 *)(s1 + 0x4) != 0) {
        func_L00_005D28F8(s1 + *(s32 *)(s1 + 0x4), p80);
    }
    if (*(s32 *)(s1 + 0x8) != 0) {
        func_L00_005D2A10(s1 + *(s32 *)(s1 + 0x8), p80);
    }
    *(s32 *)(g1 + 0x8C) = sp80;
    if (*(s32 *)(s1 + 0x30) != 0) {
        func_0011A518(sp, 0, 0x80);
        func_L00_005D2B18(s1 + *(s32 *)(s1 + 0x30), sp, p80);
        *(s32 *)(g1 + 0x8C) = sp80;
        func_L00_005D2BE8(s1 + *(s32 *)(s1 + 0x30), &sp84, 0);
        func_L00_005D2F20(p80);
    }
    if (*(s32 *)(s1 + 0x40) != 0 && *(s32 *)(s1 + 0x44) != 0) {
        func_L00_005D3068(s4, s0, p80);
        func_L00_005D3140(s4, s0, p80);
        *(s32 *)(g1 + 0x94) = sp80;
        func_L00_005D3228((s32 *)s4, (s32)s0, p80, 0, 0);
        t = sp80 - *(s32 *)(g1 + 0x94);
        *(s32 *)(g1 + 0x98) = sp80;
        D_0021E970 = t;
        sp80 = func_L00_005CFD88(t, 1, sp80);
    }
    if (*(s32 *)(s1 + 0x3C) != 0) {
        func_L00_005D3318((s32 *)(s1 + *(s32 *)(s1 + 0x3C)), s4, &sp84);
    }
    if (*(s32 *)(s1 + 0x48) != 0) {
        func_L00_005D3380((s32 *)(s1 + *(s32 *)(s1 + 0x48)), s4);
    }
    g2 = D_0023FF00;
    *(s32 *)(g2 + 0x60) = sp80;
    sp80 = func_L00_005CFD88(D_0021E948, 0x10, sp80);
    *(s32 *)(g2 + 0x74) = sp80;
    sp80 = func_L00_005CFD88(D_0021E94C, 0x10, sp80);
    *(s32 *)(g2 + 0x78) = sp80;
    sp80 = func_L00_005CFD88(D_0021E950, 0x10, sp80);
    func_L00_005BCAE0(D_004C8F48, 0, 0x110);
    if (*(s32 *)(s1 + 0x34) != 0) {
        func_L00_005D33D8(s1 + *(s32 *)(s1 + 0x34), p80, &sp84);
    }
    var_a2 = D_00269DA0;
    var_a1 = 0;
    do {
        if (*var_a2 != 0) {
            D_004C8F48[var_a1] = 1;
        }
        var_a1 += 1;
        var_a2 += 1;
    } while (var_a1 < 0x110);
    if (*(s32 *)(s1 + 0x38) != 0) {
        func_L00_005D3540((s32 *)(s1 + *(s32 *)(s1 + 0x38)), (s32)s4, p80);
    }
    g3 = D_0023FF00;
    *(s32 *)(g3 + 0x9C) = sp80;
    if (*(s32 *)(s1 + 0x5C) != 0) {
        func_L00_005D3618(s1 + *(s32 *)(s1 + 0x5C), p80);
    }
    if (*(s32 *)(s1 + 0x60) != 0) {
        func_L00_005D36E0(s1 + *(s32 *)(s1 + 0x60), p80);
    }
    if (*(s32 *)(s1 + 0x58) != 0) {
        func_L00_005D3830(s1 + *(s32 *)(s1 + 0x58), p80);
    }
    if (*(s32 *)(s1 + 0x4C) != 0) {
        func_L00_005D3910(s1 + *(s32 *)(s1 + 0x4C), p80);
    }
    if (*(s32 *)(s1 + 0x50) != 0) {
        func_005D39D8(s1 + *(s32 *)(s1 + 0x50), p80);
    }
    if (*(s32 *)(s1 + 0x54) != 0) {
        func_005D3AA0(s1 + *(s32 *)(s1 + 0x54), p80);
    }
    if (*(s32 *)(s1 + 0x6C) != 0) {
        func_L00_005D3B70(s1 + *(s32 *)(s1 + 0x6C), p80);
    }
    func_L00_005D3BD8(p80);
    v = *(s32 *)(s1 + 0x74);
    if ((s1 + (v << 7)) != NULL) {
        func_L00_005D3C40(s1 + v, p80);
    }
    func_L00_005AD338();
    func_L00_005BCBF0((void *)*(s32 *)(g3 + 0x90), (void *)D_0021EA80, D_0021E96C);
    func_L00_005BCBF0((void *)*(s32 *)(g3 + 0x98), (void *)*(s32 *)(g3 + 0x94), D_0021E970);
    return sp80;
}
