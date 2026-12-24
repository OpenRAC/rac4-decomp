#include "common.h"

typedef struct Item Item;
typedef struct VTable {
    u8 _p0[0x88];
    void (*set)(Item *, s32);
    s32 (*count)(Item *);
    s32 (*get)(Item *);
    s32 (*mode)(Item *);
    u8 _p98[0x124 - 0x98];
    s32 (*atMin)(Item *);
    s32 (*atMax)(Item *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB8];
    Item *xB8;
    u8 _pBC[0x240 - 0xBC];
    s32 x240;
} Self;

typedef struct Ctx {
    u8 _p0[0x118];
    s32 x118;
} Ctx;

typedef struct Net {
    u8 _p0[0x28];
    u8 x28;
} Net;

typedef struct Glob {
    u8 _p0[0x34];
    Net *x34;
} Glob;

extern Ctx *D_00220D14;
extern Glob *D_002233A4;
extern u8 D_00172280[];

extern void func_L00_007647B0(s32 id);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles a button message on the option-picking menu screen and refreshes its prompt icons. */
s32 func_L00_00748B78(Self *self, s32 msg)
{
    s32 one = 1;
    s32 done = 0;

    if (func_L00_0071B550(self, msg) != 0) {
        done = one;
    }
    if (!done) {
        if (msg == 8) {
            func_L00_007647B0(0x20);
            D_002233A4->x34->x28 = one;
            D_00172280[0] = one;
            done = 1;
            D_00220D14->x118 = 2;
        } else if (msg == 6) {
            func_L00_007647B0(0x1F);
            done = 1;
            D_00220D14->x118 = 0x1F;
        } else if (msg == 1 || msg == 0xE) {
            if (self->xB8->vt->atMin(self->xB8) != 0) {
                func_L00_007647B0(4);
            } else {
                func_L00_007647B0(0x73);
            }
            done = 1;
            self->xB8->vt->set(self->xB8, self->xB8->vt->get(self->xB8) - 1);
        } else if (msg == 2 || msg == 0xF) {
            if (self->xB8->vt->atMax(self->xB8) != 0) {
                func_L00_007647B0(4);
            } else {
                func_L00_007647B0(0x73);
            }
            done = 1;
            self->xB8->vt->set(self->xB8, self->xB8->vt->get(self->xB8) + 1);
        } else {
            if (msg == 5) done = one;
        }
    }
    {
        s32 a = self->xB8->vt->get(self->xB8);
        s32 b = self->xB8->vt->count(self->xB8);
        s32 c = self->xB8->vt->mode(self->xB8);
        func_L00_00764958(a, b, c, self->x240 | 0x10, self->x240 | 0x11, self->x240 | 0xF,
                          self->x240 | 0xE, self->x240 | 0xC);
    }
    return done;
}
