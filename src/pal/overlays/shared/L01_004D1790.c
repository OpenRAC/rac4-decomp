#include "common.h"

typedef struct Class {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Class;

typedef struct Moby {
    u8 pad00[0x24];
    Class *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0x30];
    s32 f98;
    u8 pad9C[0x10];
    void *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[0x42];
} Moby;

typedef struct Handler {
    u8 pad00[4];
    void (*f4)(Moby *);
    void (*f8)(Moby *);
} Handler;

typedef struct Side {
    f32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10];
    f32 f1C;
} Side;

typedef struct Lamp {
    u8 pad00[0xC];
    f32 fC;
} Lamp;

typedef struct Vars {
    f32 f0;
    u8 pad04[8];
    Moby *fC;
    u8 pad10[0x10];
    Moby *f20;
    u8 pad24[0x294];
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x10];
    s32 f2D0;
    s32 f2D4;
    u8 pad2D8[0xC];
    u8 f2E4;
    u8 pad2E5[2];
    u8 f2E7;
    u8 pad2E8[0x10];
    s32 f2F8;
} Vars;

typedef struct Opts {
    u8 pad00[0xD];
    s8 f0D;
    u8 pad0E[0x12];
    u8 f20;
} Opts;

typedef struct Tbl {
    u8 pad00[0x594];
    u8 a594[0x14];
    u8 a5A8[0x14];
} Tbl;

extern Opts *D_0021E078;
extern Moby *D_00222E14;
extern Tbl D_0038EAC0;

extern void func_L01_004D1268(Moby *, s32);
extern void *func_0046D428(s32 object_class, s32 selector, s32 unused);
extern void *func_L01_006AE9E8(int a);

static inline void reset_flags(Moby *m) {
    m->f34 &= 0xFFBE;
    m->f34 |= m->f24->f44 & 0x1000;
    m->f98 = m->f24->f10;
}

void func_L01_004D1790(Moby *moby) {
    Vars *vars = moby->fAC;
    Moby *m;
    Handler *h;
    Handler *hook;
    Side *side;
    Lamp *lamp;
    Vars *other;
    Moby *door;
    s32 idx;
    s32 i;

    if (vars->f2E7 == 0) {
        func_L01_004D1268(moby, 0);
        if (D_0021E078->f0D != 0) {
            for (i = 0; i < 2; i++) {
                idx = i == 0 ? vars->f2B8 : vars->f2F8;
                if (idx != -1) {
                    m = D_00222E14 + idx;
                    if (m != NULL) {
                        hook = func_0046D428(m->fBC, 7, 0xC);
                        if (hook != NULL) {
                            hook->f8(m);
                        }
                        reset_flags(m);
                    }
                }
            }
        }
        return;
    }
    vars->f0 = vars->f2E4 == 0 ? -1.0f : 1.0f;
    func_L01_004D1268(moby, 0);
    if (vars->fC != NULL && (side = vars->fC->fAC) != NULL) {
        side->f0 = vars->f0;
        side->f1C = vars->f0;
        side->f4 = side->f8 = vars->f2E4;
    }
    if (vars->f20 != NULL && (lamp = vars->f20->fAC) != NULL) {
        lamp->fC = 1.0f;
    }
    if (D_0021E078->f20 == 0) {
        if (vars->f2D4 != -1) {
            Moby *p = D_00222E14 + vars->f2D4;

            reset_flags(p);
        }
    }
    if (vars->f2D0 != -1) {
        Moby *p = D_00222E14 + vars->f2D0;

        reset_flags(p);
    }
    if (vars->f2BC != -1) {
        door = D_00222E14 + vars->f2BC;
        if (door->f67 == 8) {
            door->f67 = 7;
            other = func_L01_006AE9E8((int)door);
            if (other != NULL) {
                other->f2D0 = 1;
            }
        }
    }
    if (D_0021E078->f0D != 0) {
        for (i = 0; i < 2; i++) {
            idx = i == 0 ? vars->f2B8 : vars->f2F8;
            if (idx != -1) {
                m = D_00222E14 + idx;
                if (m != NULL) {
                    h = func_0046D428(m->fBC, 7, 0xC);
                    if (h != NULL && vars->f2E4 != 10) {
                        h->f4(m);
                    }
                    reset_flags(m);
                }
            }
        }
    }
    if (vars->f2E4 != 10) {
        D_0038EAC0.a594[vars->f2E4] = 1;
        D_0038EAC0.a5A8[vars->f2E4] = 1;
    }
}
