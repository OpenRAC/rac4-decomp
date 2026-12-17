#include "common.h"

extern u8 D_004C0440[];

extern void func_L00_0071AEF0(void *);
extern void func_L00_0071ADF0(void *, u32, s32, const char *);
extern void func_L00_0071AE38(void *, u32, s32, const char *, s32, const char *);
extern s32 func_L00_00764D70(s32);
extern const char *func_0045E038(s32);
extern void func_L00_0071AFE8(void *, void *);

typedef struct {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    s32 f48;
    f32 f4C;
    s32 f50;
    f32 f54;
    s32 f58;
    u8 pad5C[4];
} Widget60;

typedef struct {
    s32 f0;
    u8 pad4[0x10C];
} Widget110;

typedef struct {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    void *f48[96];
} Desc762A48;

typedef struct {
    u8 pad0[0x58];
    void *f58;
    u8 pad5C[0x1E0];
    s32 f23C;
    s32 f240;
    u8 pad244[8];
    void *f24C;
    u8 pad250[0x2C];
    u8 f27C;
} Menu762A48;

static __inline__ void init_w60(Widget60 *w, u32 id, s32 f40, s32 f44) {
    w->f0 = -1;
    func_L00_0071ADF0(w, id, 0, NULL);
    w->f0 = 3;
    w->f40 = f40;
    w->f44 = f44;
    w->f48 = 0;
    w->f50 = 0;
    w->f4C = 1.0f;
    w->f54 = 1.0f;
    w->f58 = 0x70B6AB9E;
}

static __inline__ void init_w110(Widget110 *w, u32 id, s32 msg1, const char *str1, s32 msg2, const char *str2) {
    w->f0 = -1;
    func_L00_0071ADF0(w, 0xFFFFFFFFU, 0, NULL);
    func_L00_0071AE38(w, id, msg1, str1, msg2, str2);
}

static __inline__ void init_desc(Desc762A48 *d) {
    d->f0 = -1;
    func_L00_0071ADF0(d, 0xFFFFFFFFU, 0, NULL);
    d->f40 = -1;
}

Menu762A48 *func_L00_00762A48(Menu762A48 *arg0) {
    Widget110 sp0;
    Widget60 sp110;
    Widget60 sp170;
    Widget60 sp1D0;
    Widget60 sp230;
    Widget60 sp290;
    Widget60 sp2F0;
    Widget60 sp350;
    Widget60 sp3B0;
    Widget110 sp410;
    Widget110 sp520;
    Widget110 sp630;
    Desc762A48 sp740;

    func_L00_0071AEF0(arg0);
    arg0->f23C = 0xC;
    arg0->f58 = D_004C0440;
    arg0->f240 = 0x55000000;
    arg0->f24C = &arg0->f27C;

    init_w110(&sp0, 0xFFFFFFFFU, 0, NULL, 0x55000020, NULL);

    init_w60(&sp110, 0x14, arg0->f240 | 0x1F, func_L00_00764D70(0));
    init_w60(&sp170, 0x13, arg0->f240 | 0x1E, func_L00_00764D70(1));
    init_w60(&sp1D0, 0x12, arg0->f240 | 0x1D, func_L00_00764D70(2));
    init_w60(&sp230, 0x11, arg0->f240 | 0x1C, func_L00_00764D70(3));
    init_w60(&sp290, 0x10, arg0->f240 | 0x1B, func_L00_00764D70(4));
    init_w60(&sp2F0, 0xF, arg0->f240 | 0x1A, func_L00_00764D70(5));
    init_w60(&sp350, 0xE, arg0->f240 | 0x19, func_L00_00764D70(6));
    init_w60(&sp3B0, 0xD, arg0->f240 | 0x18, func_L00_00764D70(7));

    init_w110(&sp410, 0xFFFFFFFFU, 0, NULL, 0, func_0045E038(0x32CA));
    init_w110(&sp520, 0xFFFFFFFFU, 0, NULL, arg0->f240 | 0x17, func_0045E038(0x32CC));
    init_w110(&sp630, 0xFFFFFFFFU, 0, NULL, arg0->f240 | 0x16, func_0045E038(0x177));

    init_desc(&sp740);
    sp740.f44 = 0xC;
    sp740.f48[0] = &sp0;
    sp740.f48[1] = &sp110;
    sp740.f48[2] = &sp170;
    sp740.f48[3] = &sp1D0;
    sp740.f48[4] = &sp230;
    sp740.f48[5] = &sp290;
    sp740.f48[6] = &sp2F0;
    sp740.f48[7] = &sp350;
    sp740.f48[8] = &sp3B0;
    sp740.f48[9] = &sp410;
    sp740.f48[10] = &sp520;
    sp740.f48[11] = &sp630;

    func_L00_0071AFE8(arg0, &sp740);
    return arg0;
}
