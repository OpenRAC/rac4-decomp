#include "common.h"
#include "pal/profile_001721E0.h"
extern Type4 D_00172160;

typedef struct Ctx {
    u8 pad0[0x10];
    s32 x10;
    s32 x14;
    u8 pad18[0x20];
    void *x38;
    void *x3C;
    void *x40;
    void *x44;
    s32 x48;
    void *x4C;
    void *x50;
    void *x54;
    void *x58;
    u8 pad5C[4];
    void *x60;
    u8 *x64;
    void *x68;
    u8 pad6C[0x1C];
    s32 x88;
    s32 x8C;
} Ctx;

s32 func_0015B558(void);
s32 func_00161340(void);
s32 func_00161128(void);
s32 func_L00_0077C720(void *);
s32 func_L00_00766520(void *);
s32 func_L00_00769628(void *);
s32 func_L00_0076CC40(void *);
s32 func_L00_0076FD68(s32);
s32 func_L00_00770B08(void *);
s32 func_L00_00770FA0(void *);
s32 func_L00_00771BD8(void *);
s32 func_L00_007730B0(void *);
s32 func_L00_007758B8(void *);
s32 func_L00_00777A90(void *);

static inline u8 *profile(void) {
    return (u8 *)&D_00172160;
}

// Add PAL C for func_L00_00774710
s32 func_L00_00774710(Ctx *c) {
    s32 ok;
    s32 busy;
    u8 *p;

    ok = 1;
    if (profile()[0x2D4] == 0) {
        return 0;
    }
    if (func_0015B558() != 0) {
        c->x10 = 8;
        if (c->x14 == 0) {
            c->x14 = 8;
        }
        ok = 0;
    }
    if (*(s32 *)(profile() + 0x2C4) != 0) {
        c->x88++;
    } else {
        c->x88 = 0;
    }
    if (c->x88 >= 0x3D) {
        c->x10 = 8;
        if (c->x14 == 0) {
            c->x14 = 8;
        }
        ok = 0;
    }
    if (func_00161340() != 0) {
        if (*(s32 *)(profile() + 0x2C0) != 0) {
            c->x8C++;
        } else {
            c->x8C = 0;
        }
        if (c->x8C >= 0x3D) {
            c->x10 = 8;
            if (c->x14 == 0) {
                c->x14 = 8;
            }
            ok = 0;
        }
    }
    busy = 0;
    if (ok != 0) {
        p = c->x64;
        if (p != 0) {
            u8 r = 0;
            if (p[0x11E] == 0 || p[0x175] != 0) {
                r = 1;
            }
            busy = r;
        }
    }
    if (busy == 0) {
        if (ok != 0 && c->x68 != 0) {
            ok = func_L00_0077C720(c->x68);
        }
        if (ok != 0 && c->x38 != 0) {
            ok = func_L00_00766520(c->x38);
        }
        if (ok != 0 && c->x3C != 0) {
            ok = func_L00_00769628(c->x3C);
        }
        if (ok != 0 && c->x40 != 0) {
            ok = func_L00_0076CC40(c->x40);
        }
        if (ok != 0 && c->x48 != 0 && ~func_00161128() != 0) {
            ok = func_L00_0076FD68(c->x48);
        }
        if (ok != 0 && c->x44 != 0) {
            ok = func_L00_00770B08(c->x44);
        }
        if (ok != 0 && c->x4C != 0) {
            ok = func_L00_00770FA0(c->x4C);
        }
        if (ok != 0 && c->x50 != 0) {
            ok = func_L00_00771BD8(c->x50);
        }
        if (ok != 0 && c->x54 != 0) {
            ok = func_L00_007730B0(c->x54);
        }
        if (ok != 0 && c->x58 != 0) {
            ok = func_L00_007758B8(c->x58);
        }
        if (ok != 0 && c->x60 != 0) {
            ok = func_L00_00777A90(c->x60);
        }
    }
    return ok;
}
