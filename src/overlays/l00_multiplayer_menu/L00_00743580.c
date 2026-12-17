/* cflags: -fno-gcse */
#include "common.h"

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

extern s32 D_00220D14;

extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071BA48(Self *, u32);
extern void func_L00_007647B0(s32);
extern s32 func_L00_007644A8(s32);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 *func_L00_00764E48(s32);
extern void func_L00_00719DF8(s32, s32 *, s32);
extern void func_L00_00719E70(s32, void *, s32);
extern void func_L00_00744530(Self *);
extern void func_L00_00744A90(Self *);
extern void func_L00_00743D00(Self *);
extern void func_L00_00743DA0(Self *);

s32 func_L00_00743580(Self *self, s32 arg1)
{
    s32 result = 0;
    Ctx *g = (Ctx *)D_00220D14;
    s32 a, b, c, t;
    VObj *w;
    s32 d;

    a = self->w[(0x130 - 0xB0) / 4]->vt->x90(self->w[(0x130 - 0xB0) / 4]);
    b = self->w[(0x130 - 0xB0) / 4]->vt->x8C(self->w[(0x130 - 0xB0) / 4]);
    c = self->w[(0x130 - 0xB0) / 4]->vt->x94(self->w[(0x130 - 0xB0) / 4]);
    t = self->x240;
    func_L00_00764958(a, b, c, t | 0x18, t | 0x19, t | 0x17, t | 0x16, t | 0x14);

    if (self->w[(0xC8 - 0xB0) / 4]->vt->xA8(self->w[(0xC8 - 0xB0) / 4]) == 0) {
        self->w[(0x138 - 0xB0) / 4]->vt->x20(self->w[(0x138 - 0xB0) / 4], 3, 0);
    } else {
        self->w[(0x138 - 0xB0) / 4]->vt->x20(self->w[(0x138 - 0xB0) / 4], 4, 0);
    }
    if (self->w[(0xC8 - 0xB0) / 4]->x4 != 3) {
        self->x2B8 = self->w[(0xC8 - 0xB0) / 4]->vt->xA8(self->w[(0xC8 - 0xB0) / 4]) != 0;
    }
    if (self->w[(0xBC - 0xB0) / 4]->vt->xA8(self->w[(0xBC - 0xB0) / 4]) == func_L00_007644A8(0x29) ||
        self->w[(0xBC - 0xB0) / 4]->vt->xA8(self->w[(0xBC - 0xB0) / 4]) == func_L00_007644A8(0x30)) {
        if (self->x230 == 6) {
            if (arg1 == 7 || arg1 == 3 || arg1 == 4) {
                result = 1;
            }
        }
    }

    if (self->w[(0xB8 - 0xB0) / 4]->vt->xA8(self->w[(0xB8 - 0xB0) / 4]) == 0) {
        if (self->w[(0xF0 - 0xB0) / 4]->vt->xA8(self->w[(0xF0 - 0xB0) / 4]) == 1) {
            self->w[(0xE0 - 0xB0) / 4]->vt->x24(self->w[(0xE0 - 0xB0) / 4], 3, 0);
            self->w[(0xDC - 0xB0) / 4]->vt->x24(self->w[(0xDC - 0xB0) / 4], 0, 0);
            self->w[(0xE4 - 0xB0) / 4]->vt->x24(self->w[(0xE4 - 0xB0) / 4], 0, 0);
        } else if (self->w[(0xF0 - 0xB0) / 4]->vt->xA8(self->w[(0xF0 - 0xB0) / 4]) == 2) {
            self->w[(0xE0 - 0xB0) / 4]->vt->x24(self->w[(0xE0 - 0xB0) / 4], 3, 0);
            self->w[(0xDC - 0xB0) / 4]->vt->x24(self->w[(0xDC - 0xB0) / 4], 3, 0);
            self->w[(0xE4 - 0xB0) / 4]->vt->x24(self->w[(0xE4 - 0xB0) / 4], 3, 0);
        } else {
            self->w[(0xE0 - 0xB0) / 4]->vt->x24(self->w[(0xE0 - 0xB0) / 4], 0, 0);
            self->w[(0xDC - 0xB0) / 4]->vt->x24(self->w[(0xDC - 0xB0) / 4], 0, 0);
            self->w[(0xE4 - 0xB0) / 4]->vt->x24(self->w[(0xE4 - 0xB0) / 4], 0, 0);
        }
    }

    if (result == 0) {
        result = func_L00_0071B550(self, arg1);
    }

    w = NULL;
    d = 0;
    if (self->w[(0xB8 - 0xB0) / 4]->vt->xA8(self->w[(0xB8 - 0xB0) / 4]) == 0) {
        w = self->w[(0xE0 - 0xB0) / 4];
        d = 0x46;
    } else if (self->w[(0xB8 - 0xB0) / 4]->vt->xA8(self->w[(0xB8 - 0xB0) / 4]) == 1) {
        w = self->w[(0x110 - 0xB0) / 4];
        d = 0x3C;
    } else if (self->w[(0xB8 - 0xB0) / 4]->vt->xA8(self->w[(0xB8 - 0xB0) / 4]) == 2) {
        w = self->w[(0x124 - 0xB0) / 4];
        d = 0xA;
    } else if (self->w[(0xB8 - 0xB0) / 4]->vt->xA8(self->w[(0xB8 - 0xB0) / 4]) == 3) {
        w = self->w[(0x100 - 0xB0) / 4];
        d = 3;
    } else if (self->w[(0xB8 - 0xB0) / 4]->vt->xA8(self->w[(0xB8 - 0xB0) / 4]) == 4) {
        w = self->w[(0xF4 - 0xB0) / 4];
        d = 0xA;
    }

    if (w != NULL) {
        if (self->w[(0xC0 - 0xB0) / 4]->vt->xDC(self->w[(0xC0 - 0xB0) / 4]) != 0) {
            if (self->w[(0xC0 - 0xB0) / 4]->vt->xD8(self->w[(0xC0 - 0xB0) / 4]) == 0 && w->vt->xD8(w) == 0) {
                w->vt->xD4(w, d);
            }
        } else if (w->vt->xDC(w) != 0) {
            if (w->vt->xD8(w) == 0 && self->w[(0xC0 - 0xB0) / 4]->vt->xD8(self->w[(0xC0 - 0xB0) / 4]) == 0) {
                self->w[(0xC0 - 0xB0) / 4]->vt->xD4(self->w[(0xC0 - 0xB0) / 4], 0x14);
            }
        } else if (self->w[(0xC0 - 0xB0) / 4]->vt->xD8(self->w[(0xC0 - 0xB0) / 4]) == 0 && w->vt->xD8(w) == 0) {
            self->w[(0xC0 - 0xB0) / 4]->vt->xD4(self->w[(0xC0 - 0xB0) / 4], 0x14);
        }
    }

    if (self->w[(0xB8 - 0xB0) / 4]->vt->xA8(self->w[(0xB8 - 0xB0) / 4]) == 4) {
        if (self->w[(0xF8 - 0xB0) / 4]->vt->xC0(self->w[(0xF8 - 0xB0) / 4]) != 0) {
            if (self->w[(0xF8 - 0xB0) / 4]->vt->xA8(self->w[(0xF8 - 0xB0) / 4]) == 1) {
                self->w[(0xF4 - 0xB0) / 4]->vt->xD4(self->w[(0xF4 - 0xB0) / 4], 0);
            }
        } else if (self->w[(0xF4 - 0xB0) / 4]->vt->xD8(self->w[(0xF4 - 0xB0) / 4]) != 0) {
            self->w[(0xF8 - 0xB0) / 4]->vt->xA4(self->w[(0xF8 - 0xB0) / 4], 0);
        }
    }

    if (self->w[(0xB8 - 0xB0) / 4]->vt->xC0(self->w[(0xB8 - 0xB0) / 4]) != 0) {
        func_L00_00744530(self);
    }
    if (self->w[(0xBC - 0xB0) / 4]->vt->xC0(self->w[(0xBC - 0xB0) / 4]) != 0) {
        func_L00_00744A90(self);
    }
    func_L00_00743D00(self);

    if (arg1 == 5) {
        func_L00_007647B0(0x10);
        result = 1;
        g->x118 = 0x1A;
    } else if (arg1 == 7 && self->x230 == 0x21) {
        func_L00_007647B0(0x53);
        func_L00_00719E70(D_00220D14, self->x2A0, 0);
    } else if (arg1 == 7 && self->x230 == 0x22) {
        s32 buf[4];
        s32 *p = func_L00_00764E48(self->w[(0xBC - 0xB0) / 4]->vt->xA8(self->w[(0xBC - 0xB0) / 4]));
        s32 j, j2;

        for (j = 0; j < 4; j++) {
            if (p[j] == 0) {
                buf[j] = -1;
            } else {
                buf[j] = self->x2B4[j] == 1;
            }
        }
        func_L00_007647B0(0x54);
        func_L00_00719DF8(D_00220D14, buf, 0);
        for (j2 = 0; j2 < 4; j2++) {
            if (buf[j2] != -1) {
                self->x2B4[j2] = buf[j2] == 1;
            }
        }
    } else if (arg1 == 6 || (arg1 == 7 && self->x230 == 0x23)) {
        func_L00_007647B0(0x11);
        result = 1;
        func_L00_00743DA0(self);
        g->x118 = 0x19;
    }

    if (self->x230 != -1) {
        func_L00_0071BA48(self, self->w[self->x230]->vt->x44(self->w[self->x230]));
    } else {
        func_L00_0071BA48(self, 0xFFFFFFFF);
    }
    return result;
}
