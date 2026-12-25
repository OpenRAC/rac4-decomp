/* cflags: -fno-gcse */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct VObj VObj;
typedef struct VTable {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*x44)(VObj *);
    u8 pad48[0x8C - 0x48];
    s32 (*x8C)(VObj *);
    s32 (*x90)(VObj *);
    s32 (*x94)(VObj *);
    u8 pad98[0xA4 - 0x98];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
    u8 padAC[0xC0 - 0xAC];
    s32 (*xC0)(VObj *);
    u8 padC4[0xD4 - 0xC4];
    void (*xD4)(VObj *, s32);
    s32 (*xD8)(VObj *);
    s32 (*xDC)(VObj *);
} VTable;

struct VObj {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x58 - 8];
    VTable *vt;
};

typedef struct Self {
    u8 pad0[0xB0];
    VObj *w[(0x230 - 0xB0) / 4];
    s32 x230;
    u8 pad234[0x240 - 0x234];
    s32 x240;
    u8 pad244[0x2A0 - 0x244];
    u8 x2A0[0x14];
    u8 x2B4[4];
    u8 x2B8;
} Self;

typedef struct Ctx {
    u8 pad0[0x118];
    s32 x118;
} Ctx;

#define W(off) (self->w[((off) - 0xB0) / 4])
#define CALL(off, f) (W(off)->vt->f(W(off)))

extern s32 mp_menu_manager;
extern u8 D_00171E75[];

extern s32 func_L00_006A1230(s32, f32, f32);
extern s32 func_L00_0071F3B8(Self *, s32);
extern void func_L00_0071F8B0(Self *, u32);
extern void func_L00_007697C0(s32);
extern s32 func_L00_007694B8(s32);
extern void func_L00_00769968(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 *func_L00_00769E58(s32);
extern void func_L00_0071DC60(s32, s32 *, s32);
extern void func_L00_0071DCD8(s32, void *, s32);
extern void func_L00_00749018(Self *);
extern void func_L00_00749578(Self *);
extern void func_L00_007487C0(Self *);
extern void mp_game_options_apply(Self *);

s32 func_L00_00747DD0(Self *self, s32 arg1)
{
    s32 result = 0;
    Ctx *g = (Ctx *)mp_menu_manager;
    s32 a, b, c, t;
    s32 i, k, m;
    f32 sc;
    VObj *w;
    s32 d;

    a = CALL(0x130, x90);
    b = CALL(0x130, x8C);
    c = CALL(0x130, x94);
    t = self->x240;
    func_L00_00769968(a, b, c, t | 0x18, t | 0x19, t | 0x17, t | 0x16, t | 0x14);

    if (D_00171E75[0] == 5) {
        sc = 1.0f;
        for (i = 0; i < 10; i++) {
            func_L00_006A1230(self->x240 | (0x48 - i), sc, sc);
            func_L00_006A1230(self->x240 | (0x3E - i), sc, sc);
        }
        k = CALL(0x130, x90);
        if (k < 5) {
            sc = 0.9f;
            func_L00_006A1230(self->x240 | (k + 0x44), sc, sc);
            func_L00_006A1230(self->x240 | (k + 0x3A), sc, sc);
        }
        if (k < 7) {
            sc = 0.8f;
            func_L00_006A1230(self->x240 | (k + 0x42), sc, sc);
            func_L00_006A1230(self->x240 | (k + 0x38), sc, sc);
        }
    } else if (D_00171E75[0] == 3) {
        sc = 1.0f;
        for (i = 0; i < 10; i++) {
            func_L00_006A1230(self->x240 | (0x48 - i), sc, sc);
            func_L00_006A1230(self->x240 | (0x3E - i), sc, sc);
        }
        if (CALL(0xB8, xA8) == 0) {
            k = CALL(0x130, x90);
            m = k + CALL(0x130, x8C) - 1;
            if (k < 0xD && m >= 0xC) {
                sc = 0.9f;
                func_L00_006A1230(self->x240 | (k + 0x3C), sc, sc);
                func_L00_006A1230(self->x240 | (k + 0x32), sc, sc);
            }
            if (k < 0xE && m >= 0xD) {
                sc = 0.9f;
                func_L00_006A1230(self->x240 | (k + 0x3B), sc, sc);
                func_L00_006A1230(self->x240 | (k + 0x31), sc, sc);
            }
        }
    }

    if (CALL(0xC8, xA8) == 0) {
        W(0x138)->vt->x20(W(0x138), 3, 0);
    } else {
        W(0x138)->vt->x20(W(0x138), 4, 0);
    }
    if (W(0xC8)->x4 != 3) {
        self->x2B8 = CALL(0xC8, xA8) != 0;
    }
    if (CALL(0xBC, xA8) == func_L00_007694B8(0x29) || CALL(0xBC, xA8) == func_L00_007694B8(0x30)) {
        if (self->x230 == 6) {
            if (arg1 == 7 || arg1 == 3 || arg1 == 4) {
                result = 1;
            }
        }
    }

    if (CALL(0xB8, xA8) == 0) {
        if (CALL(0xF0, xA8) == 1) {
            W(0xE0)->vt->x24(W(0xE0), 3, 0);
            W(0xDC)->vt->x24(W(0xDC), 0, 0);
            W(0xE4)->vt->x24(W(0xE4), 0, 0);
        } else if (CALL(0xF0, xA8) == 2) {
            W(0xE0)->vt->x24(W(0xE0), 3, 0);
            W(0xDC)->vt->x24(W(0xDC), 3, 0);
            W(0xE4)->vt->x24(W(0xE4), 3, 0);
        } else {
            W(0xE0)->vt->x24(W(0xE0), 0, 0);
            W(0xDC)->vt->x24(W(0xDC), 0, 0);
            W(0xE4)->vt->x24(W(0xE4), 0, 0);
        }
    }

    if (result == 0) {
        result = func_L00_0071F3B8(self, arg1);
    }

    w = NULL;
    d = 0;
    if (CALL(0xB8, xA8) == 0) {
        w = W(0xE0);
        d = 0x46;
    } else if (CALL(0xB8, xA8) == 1) {
        w = W(0x110);
        d = 0x3C;
    } else if (CALL(0xB8, xA8) == 2) {
        w = W(0x124);
        d = 0xA;
    } else if (CALL(0xB8, xA8) == 3) {
        w = W(0x100);
        d = 3;
    } else if (CALL(0xB8, xA8) == 4) {
        w = W(0xF4);
        d = 0xA;
    }

    if (w != NULL) {
        if (CALL(0xC0, xDC) != 0) {
            if (CALL(0xC0, xD8) == 0 && w->vt->xD8(w) == 0) {
                w->vt->xD4(w, d);
            }
        } else if (w->vt->xDC(w) != 0) {
            if (w->vt->xD8(w) == 0 && CALL(0xC0, xD8) == 0) {
                W(0xC0)->vt->xD4(W(0xC0), 0x14);
            }
        } else if (CALL(0xC0, xD8) == 0 && w->vt->xD8(w) == 0) {
            W(0xC0)->vt->xD4(W(0xC0), 0x14);
        }
    }

    if (CALL(0xB8, xA8) == 4) {
        if (CALL(0xF8, xC0) != 0) {
            if (CALL(0xF8, xA8) == 1) {
                W(0xF4)->vt->xD4(W(0xF4), 0);
            }
        } else if (CALL(0xF4, xD8) != 0) {
            W(0xF8)->vt->xA4(W(0xF8), 0);
        }
    }

    if (CALL(0xB8, xC0) != 0) {
        func_L00_00749018(self);
    }
    if (CALL(0xBC, xC0) != 0) {
        func_L00_00749578(self);
    }
    func_L00_007487C0(self);

    if (arg1 == 5) {
        func_L00_007697C0(0x10);
        result = 1;
        g->x118 = 0x1A;
    } else if (arg1 == 7 && self->x230 == 0x21) {
        func_L00_007697C0(0x53);
        func_L00_0071DCD8(mp_menu_manager, self->x2A0, 0);
    } else if (arg1 == 7 && self->x230 == 0x22) {
        s32 buf[4];
        s32 *p = func_L00_00769E58(CALL(0xBC, xA8));
        s32 j, j2;

        for (j = 0; j < 4; j++) {
            if (p[j] == 0) {
                buf[j] = -1;
            } else {
                buf[j] = self->x2B4[j] == 1;
            }
        }
        func_L00_007697C0(0x54);
        func_L00_0071DC60(mp_menu_manager, buf, 0);
        for (j2 = 0; j2 < 4; j2++) {
            if (buf[j2] != -1) {
                self->x2B4[j2] = buf[j2] == 1;
            }
        }
    } else if (arg1 == 6 || (arg1 == 7 && self->x230 == 0x23)) {
        func_L00_007697C0(0x11);
        result = 1;
        mp_game_options_apply(self);
        g->x118 = 0x19;
    }

    if (self->x230 != -1) {
        func_L00_0071F8B0(self, self->w[self->x230]->vt->x44(self->w[self->x230]));
    } else {
        func_L00_0071F8B0(self, 0xFFFFFFFF);
    }
    return result;
}
