#include "common.h"

typedef struct Widget40 {
    s32 f0;
    u8 pad4[0x3C];
} Widget40;

typedef struct Widget50 {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    const char **f48;
    s32 f4C;
} Widget50;

typedef struct Widget60 {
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

typedef struct Widget70 {
    s32 f0;
    u8 pad4[0x3C];
    s32 *f40;
    s32 *f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    const char *f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[8];
} Widget70;

typedef struct Slider70 {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    u8 f60;
    u8 pad61[0xF];
} Slider70;

typedef struct Widget110 {
    s32 f0;
    u8 pad4[0x10C];
} Widget110;

typedef struct Desc {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40;
    s32 f44;
    void *f48[98];
} Desc;

typedef struct Menu {
    u8 pad0[0x58];
    void *f58;
    u8 pad5C[0x1DC];
    u32 f238;
    s32 f23C;
    s32 f240;
    u8 pad244[8];
    void *f24C;
    u8 pad250[0x10];
    s32 f260[0x119];
    u8 f6C4;
    u8 pad6C5[0x129B];
    u8 f1960;
} Menu;

extern void func_L00_0071AEF0(Menu *);
extern s32 func_L00_0070C368(void *);
extern s32 func_L00_00764E60(void);
extern void func_L00_0071ADF0(void *, u32, s32, const char *);
extern void func_L00_0071AE38(void *, u32, s32, const char *, s32, const char *);
extern const char *func_0045E038(s32);
extern s32 *func_L00_007642F8(void);
extern s32 func_L00_00764248(void);
extern void func_L00_0071AFE8(Menu *, Desc *);

extern u32 D_L00_004BC898[];
extern char D_00221088[];

static __inline__ void init_w40(Widget40 *w, u32 id, s32 msg, const char *str) {
    w->f0 = -1;
    func_L00_0071ADF0(w, id, msg, str);
    w->f0 = 0;
}

static __inline__ void init_w50(Widget50 *w, u32 id, s32 msg, const char *str, s32 f40, s32 n, const char **names, s32 f4C) {
    w->f0 = -1;
    func_L00_0071ADF0(w, id, msg, str);
    w->f0 = 2;
    w->f40 = f40;
    w->f44 = n;
    w->f48 = names;
    w->f4C = f4C;
}

static __inline__ void init_w60(Widget60 *w, u32 id, s32 f40, s32 f44, s32 f48, f32 f4C, s32 f50, f32 f54, s32 f58) {
    w->f0 = -1;
    func_L00_0071ADF0(w, id, 0, NULL);
    w->f0 = 3;
    w->f40 = f40;
    w->f44 = f44;
    w->f48 = f48;
    w->f50 = f50;
    w->f4C = f4C;
    w->f54 = f54;
    w->f58 = f58;
}

static __inline__ void init_w70(Widget70 *w, const char *title, s32 *a, s32 *b, s32 n, const char *str) {
    w->f0 = -1;
    func_L00_0071ADF0(w, 0xFFFFFFFFU, 0, title);
    w->f0 = 7;
    w->f40 = a;
    w->f44 = b;
    w->f48 = n;
    w->f4C = 0;
    w->f50 = 0;
    w->f54 = str;
    w->f58 = 0;
    w->f5C = 0;
    w->f60 = -1;
    w->f64 = 0;
}

static __inline__ void init_slider(Slider70 *w, u32 id, s32 msg, const char *str, s32 f40, s32 f4C, s32 f50, s32 f44, s32 f48, s32 f54) {
    w->f0 = -1;
    func_L00_0071ADF0(w, id, msg, str);
    w->f40 = f40;
    w->f0 = 8;
    w->f44 = f44;
    w->f48 = f48;
    w->f4C = f4C;
    w->f50 = f50;
    w->f54 = f54;
    w->f5C = -1;
    w->f58 = -1;
    w->f60 = 0;
}

static __inline__ void init_w110(Widget110 *w, u32 id, s32 msg1, const char *str1, s32 msg2, const char *str2) {
    w->f0 = -1;
    func_L00_0071ADF0(w, 0xFFFFFFFFU, 0, NULL);
    func_L00_0071AE38(w, id, msg1, str1, msg2, str2);
}

static __inline__ void init_desc(Desc *d) {
    d->f0 = -1;
    func_L00_0071ADF0(d, 0xFFFFFFFFU, 0, NULL);
    d->f40 = -1;
    d->f44 = 0;
}

/* Builds the game set-up menu: its lists, sliders and buttons, and the table that hands them to the menu. */
Menu *func_L00_00733D08(Menu *self) {
    Widget60 w0;
    Widget110 w1;
    Widget110 w2;
    Widget110 w3;

    func_L00_0071AEF0(self);
    self->f58 = D_L00_004BC898;
    func_L00_0070C368(self->f260);
    self->f238 = 0xFFFFFFFF;
    self->f23C = 0x12;
    self->f240 = 0x41000000;
    self->f24C = &self->f1960;

    init_w60(&w0, 0x36, 0x41000035, func_L00_00764E60(), 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
    init_w110(&w1, 0xFFFFFFFFU, 0, NULL, self->f240 | 0x60, D_00221088);
    init_w110(&w2, 0xFFFFFFFFU, 0, NULL, self->f240 | 0x5F, func_0045E038(0x23FC));
    init_w110(&w3, 0xFFFFFFFFU, 0, NULL, self->f240 | 0x5E, func_0045E038(0x23FD));

    {
        const char *names4[6] = {
            func_0045E038(0xFBF),
            func_0045E038(0x2EA1),
            func_0045E038(0x2EC7),
            func_0045E038(0x2EC8),
            func_0045E038(0x10E2),
            func_0045E038(0x2EA2),
        };
        Widget50 w4;
        s32 *list;
        s32 n;
        s32 i;

        init_w50(&w4, 0x30, self->f240 | 0x5D, func_0045E038(0xFEA), self->f240 | 0x58, 6, names4, 0);

        list = func_L00_007642F8();
        n = func_L00_00764248();
        {
            const char *names5[n + 1];
            Widget50 w5;

            names5[0] = func_0045E038(0xFBF);
            for (i = 0; i < n; i++) {
                names5[i + 1] = (const char *)list[i];
            }
            init_w50(&w5, 0x2F, self->f240 | 0x5C, func_0045E038(0xFBA), self->f240 | 0x57,
                     sizeof(names5) / sizeof(names5[0]), names5, 0);
            {
                const char *names6[3] = { func_0045E038(0xFBF), func_0045E038(0xF3F), func_0045E038(0xF3E) };
                Widget50 w6;
                Slider70 w7;

                init_w50(&w6, 0x2E, self->f240 | 0x5B, func_0045E038(0xF41), self->f240 | 0x56, 3, names6, 0);
                init_slider(&w7, 0x2D, self->f240 | 0x5A, func_0045E038(0x160B), self->f240 | 0x55, 10, 1, 0, 0, 0xFBF);
                {
                    const char *names8[2] = { func_0045E038(0x102C), func_0045E038(0x102B) };
                    Widget50 w8;
                    Widget40 w9;

                    init_w50(&w8, 0x2C, self->f240 | 0x59, func_0045E038(0x3528), self->f240 | 0x54, 2, names8, 1);
                    init_w40(&w9, 0x26, self->f240 | 0x53, func_0045E038(0x10E9));
                    {
                        s32 ids10[6] = {
                            self->f240 | 0x51, self->f240 | 0x50, self->f240 | 0x4F,
                            self->f240 | 0x4E, self->f240 | 0x4C, self->f240 | 0x4D,
                        };
                        s32 pos10[6] = { 33, 32, 31, 30, 29, 28 };
                        Widget70 w10;

                        init_w70(&w10, func_0045E038(0x10EA), ids10, pos10, 6, func_0045E038(0x1016));
                        {
                            s32 ids11[6] = {
                                self->f240 | 0x4B, self->f240 | 0x4A, self->f240 | 0x49,
                                self->f240 | 0x48, self->f240 | 0x47, self->f240 | 0x46,
                            };
                            Widget70 w11;
                            Widget110 w12;
                            Widget110 w13;
                            Widget110 w14;
                            Widget60 w15;
                            Widget40 w16;
                            Widget40 w17;
                            Widget110 w18;
                            Widget110 w19;
                            Widget110 w20;
                            Widget110 w21;
                            Widget110 w22;
                            Desc desc;

                            init_w70(&w11, func_0045E038(0x10EA), ids11, NULL, 6, NULL);
                            init_w110(&w12, 0xFFFFFFFFU, self->f240 | 0x44, func_0045E038(0x23EA), self->f240 | 0x41, NULL);
                            init_w110(&w13, 0xFFFFFFFFU, self->f240 | 0x43, func_0045E038(0x23EB), self->f240 | 0x40, NULL);
                            init_w110(&w14, 0xFFFFFFFFU, self->f240 | 0x42, func_0045E038(0x23CE), self->f240 | 0x3F, NULL);
                            init_w60(&w15, 0x45, self->f240 | 0x45, 0x7571, 0, 1.0f, 0, 1.0f, 0x70B6AB9E);
                            init_w40(&w16, 9, self->f240 | 0x3E, func_0045E038(0xFF0));
                            init_w40(&w17, 4, self->f240 | 0x3D, func_0045E038(0x2403));
                            init_w110(&w18, 0xFFFFFFFFU, 0, NULL, self->f240 | 0x3C, func_0045E038(0x2400));
                            init_w110(&w19, 0xFFFFFFFFU, 0, NULL, self->f240 | 0x3B, func_0045E038(0x23C5));
                            init_w110(&w20, 0xFFFFFFFFU, 0, NULL, self->f240 | 0x3A, func_0045E038(0x23BF));
                            init_w110(&w21, 0xFFFFFFFFU, 0, NULL, self->f240 | 0x39, func_0045E038(0x23C6));
                            init_w110(&w22, 0xFFFFFFFFU, 0, NULL, self->f240 | 0x38, func_0045E038(0x23C1));

                            init_desc(&desc);
                            desc.f44 = 0x17;
                            desc.f48[0] = &w0;
                            desc.f48[1] = &w1;
                            desc.f48[2] = &w2;
                            desc.f48[3] = &w3;
                            desc.f48[4] = &w4;
                            desc.f48[5] = &w5;
                            desc.f48[6] = &w6;
                            desc.f48[7] = &w7;
                            desc.f48[8] = &w8;
                            desc.f48[9] = &w9;
                            desc.f48[10] = &w10;
                            desc.f48[11] = &w11;
                            desc.f48[12] = &w12;
                            desc.f48[13] = &w13;
                            desc.f48[14] = &w14;
                            desc.f48[15] = &w15;
                            desc.f48[16] = &w16;
                            desc.f48[17] = &w17;
                            desc.f48[18] = &w18;
                            desc.f48[19] = &w19;
                            desc.f48[20] = &w20;
                            desc.f48[21] = &w21;
                            desc.f48[22] = &w22;

                            func_L00_0071AFE8(self, &desc);
                        }
                    }
                }
            }
        }
    }
    self->f6C4 = 0;
    return self;
}
