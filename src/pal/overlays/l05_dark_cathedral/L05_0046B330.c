/* PAL counterpart of func_L05_0046A0A0. */
#include "common.h"

typedef struct Type1 Type1;

typedef struct Vt {
    u8 pad0[0x4C];
    s32 (*f4C)(void *);
} Vt;

typedef struct Actor {
    u8 pad0[0x14];
    Vt *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
} Actor;

typedef struct Ride {
    u8 pad0[0x278];
    f32 f278;
    u8 pad27C[0x2B8 - 0x27C];
    Actor *f2B8;
    Actor *f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    u32 f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 f2E8;
    u8 pad2EC[0x308 - 0x2EC];
    s32 f308;
} Ride;

typedef struct Vars {
    u8 pad0[0x50];
    f32 f50;
    s32 f54;
    u8 pad58[0x8B - 0x58];
    u8 f8B;
    u8 pad8C[0x170 - 0x8C];
    Ride *f170;
    u8 pad174[0x1D5 - 0x174];
    u8 f1D5;
    u8 pad1D6[0x1DC - 0x1D6];
    u8 f1DC;
    u8 pad1DD;
    u8 f1DE;
    u8 f1DF;
    u8 pad1E0[0x1F0 - 0x1E0];
    u8 f1F0[2];
    u8 f1F2;
    u8 pad1F3[0x22C - 0x1F3];
    f32 f22C;
    u8 pad230[0x264 - 0x230];
    u8 f264;
} Vars;

typedef struct Obj {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x34 - 0x21];
    u8 f34;
    u8 pad35[0xAC - 0x35];
    Vars *fAC;
} Obj;

typedef struct Found {
    u8 pad0[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x25D4 - 0x2F4];
    s32 f25D4;
    u8 pad25D8[0x2EF4 - 0x25D8];
    void *f2EF4;
} Found;

typedef struct Stat {
    u16 count;
    u16 pad2;
    u32 time;
    u32 mask;
} Stat;

extern s32 func_L01_006B8CC0(Type1 *arg0, s32 arg1, s32 arg2);
extern void func_00474368(u8 *object, s32 new_state, s32 param);
extern void func_0046C6B0(void *);
extern void func_L05_004699A8(void *);
extern void func_00420B10(s32, s32);
extern void func_00449A28(void *, void *, s32);
extern void func_L05_0046B318(void);
extern void func_L05_0046AE20(void *);
extern void func_00453D80(u8*);
extern s32 func_L00_005A1078(void);
extern void func_0045CD90(s32, s32, void *);
extern void func_L02_004C3F68(void);
extern void func_L05_00469428(void *);
extern void *func_00511CC0(s32);
extern void func_0045E2D8(s32, s32, s32, s32);
extern s32 func_L04_00524D88(s16 a0, s16 a1, s32 a2);
extern void func_0045E168();
extern s32 func_L00_00621950(s32);
extern s32 func_0045E850(s32 arg0);
extern void func_L00_00621708(s32, s32, s32);
extern s32 D_L05_00222ABC;
extern s32 D_L05_00222AC4;
extern s32 D_L05_00222AC8;
extern s32 D_00221878;
s32 D_0022187C = 1;
extern s32 D_L05_0022299C;
extern u8 D_00172430[];
extern u8 D_00171DBD[];
extern s32 D_0021DE3C;
extern s32 D_0021DE98;
extern s32 D_0021EAD8;
extern s32 D_0021EFC0;
extern s32 D_L05_0021E714, D_L05_0021E718;
extern u32 D_0021DAF0;
extern u8 *D_L05_00363038[];
extern Stat D_001F1480[];

static inline void stat_add(s32 id) {
    Stat *s = &D_001F1480[id];

    if (s->count < 0xFFFF) {
        s->count++;
    }
    if (D_0021DAF0 > s->time) {
        s->time = D_0021DAF0;
    }
    s->mask = s->mask | (1 << ((D_0021DE98 - 1) % 20)) | 0x80000000;
}

/* Per-frame update of the object: state dispatch, stat tracking and feedback. */
void func_L05_0046B330(Obj *obj) {
    Vars *v = obj->fAC;
    Ride *p;
    s32 x;
    Found *q;
    Actor *a;
    s32 i;
    u8 *m;

    if (obj->f20 == 2) {
        x = 0;
        if (v->f1DC == 0xFF || v->f1D5 == 0xFF) {
            x = 1;
        }
        if (func_L01_006B8CC0((Type1 *)obj, x, 0) == 0) {
            return;
        }
        func_00474368((u8 *)obj, 1, -1);
    }
    if (v->f8B != 0) {
        func_0046C6B0(obj);
        return;
    }
    p = v->f170;
    if (p != 0) {
        v->f50 = p->f2E8;
    }
    switch (obj->f20) {
    case 0:
        func_L05_004699A8(obj);
        break;
    case 1:
        if (p->f2BC == 0) {
            if (v->f264 != 0x40) {
                if (v->f264 != 0x7F) {
                    if (D_L05_00222ABC != 0) {
                        D_L05_00222AC8 = 2;
                    }
                    D_L05_00222AC4 = 0;
                    func_00420B10(v->f264, 0);
                }
                v->f264 = 0x40;
                if (p->f2B8 == 0) {
                    p->f2D8 &= 0xFFFFFFF7;
                    if (D_00172430[0] != 0) {
                        p->f2D8 |= 6;
                    } else {
                        p->f2D8 |= 0x20;
                    }
                }
            }
        }
        if ((obj->f34 ^ 1) & 1) {
            func_00449A28(&D_L05_0022299C, func_L05_0046B318, (s32)obj);
            if (v->f22C == -1.0f) {
                f32 d;
                /* do-while(0), twice: gives the constant a register of its own, as retail has it. */
                do {
                    do {
                        d = 2.5f;
                    } while (0);
                } while (0);
                v->f22C = p->f278 - d;
            }
            if (v->f22C > 0.0f) {
                func_L05_0046AE20(obj);
            }
        }
        func_00453D80(v->f1F0);
        break;
    }
    if (func_L00_005A1078() == 0 && D_0021DE3C != 2 && D_L05_0021E714 != 1 && p != 0 && p->f2B8 != 0) {
        if (D_001F1480[1776].count == 0) {
            if (D_001F1480[1776].time == 0) {
                if (D_001F1480[1776].time < D_0021DAF0) {
                    D_001F1480[1776].time = D_0021DAF0;
                }
            } else if (D_0021DAF0 - D_001F1480[1776].time >= 0x1A) {
                if (D_001F1480[1776].time < D_0021DAF0) {
                    D_001F1480[1776].time = D_0021DAF0;
                }
                D_0021EFC0 = 1;
                if (D_L05_0021E714 == 0 && D_L05_0021E718 == 1) {
                    func_0045CD90(0x3272, 2, func_L02_004C3F68);
                } else {
                    func_0045CD90(0x3271, 2, func_L02_004C3F68);
                }
                stat_add(1776);
                m = D_L05_00363038[0];
                for (i = 0; i < 10;) {
                    if (m != 0) {
                        *(s16 *)(m + 0x3BA) = 0x19;
                    }
                    i++;
                    m = D_L05_00363038[i];
                }
            }
        }
    }
    func_L05_00469428(obj);
    if (p != 0) {
        if (p->f308 != 0) {
            v->f1F2 = p->f308;
            p->f308 = 0;
        }
        if (p->f2B8 != 0 && p->f2B8->f266D != 0) {
            if (D_L05_00222ABC != 0) {
                if (D_00221878 != 0) {
                    D_L05_00222AC8 = 2;
                } else if (D_0022187C != 0) {
                    D_L05_00222AC8 = 2;
                    D_L05_00222AC4 = 2;
                } else {
                    D_L05_00222AC8 = 0;
                }
            }
        }
        if (p->f2BC != 0 && p->f2BC->f266D != 0) {
            if (D_L05_00222ABC != 0) {
                if (D_00221878 != 0) {
                    D_L05_00222AC8 = 2;
                } else if (D_0022187C != 0) {
                    D_L05_00222AC8 = 2;
                    D_L05_00222AC4 = 2;
                } else {
                    D_L05_00222AC8 = 0;
                }
            }
        }
    }
    if (v->f1F2 != 0) {
        q = func_00511CC0(v->f1F2 - 1);
        if (q != 0 && q->f25D4 != 0x14 && (q->f2F0 != 0 || (q->f2EF4 != 0 && q->f2EF4 != v->f170))) {
            v->f1F2 = 0;
            if (D_L05_00222ABC != 0) {
                D_L05_00222AC8 = 2;
            }
            D_L05_00222AC4 = 0;
        } else {
            if (D_L05_00222ABC != 0) {
                if (D_00221878 != 0) {
                    D_L05_00222AC8 = 2;
                } else if (D_0022187C != 0) {
                    D_L05_00222AC8 = 2;
                    D_L05_00222AC4 = 2;
                } else {
                    D_L05_00222AC8 = 0;
                }
            }
        }
    }
    if (D_L05_0021E714 == 0 && D_L05_0021E718 == 0) {
        if (p == 0) {
            return;
        }
        if (D_0021DE98 == 0xB && D_0021EAD8 == 2) {
            if (p->f2B8 != 0) {
                v->f1DE = 0;
            } else if (v->f1DE != 0) {
                func_0045E2D8(0x2828, 0x1A8, 0x5DC, 2);
            }
            if (p->f2B8 != 0) {
                if (v->f1DF < 0x32) {
                    v->f1DF++;
                    if (v->f1DF == 0x32) {
                        func_L04_00524D88(0x2829, 0x1A9, 2);
                    }
                }
            }
        }
    }
    if (p != 0 && (a = p->f2B8) != 0 && v->f50 < (f32)(v->f54 / 2)) {
        if (D_L05_0021E714 != 1) {
            func_0045E168(0x2FA0, 0x675, 2);
        } else if (D_00171DBD[0] != 0 && v->f50 > 0.0f && a->f266D != 0) {
            if (func_L00_00621950(a->f14->f4C(a)) & 0x20) {
                if (D_001F1480[2015].count == 0) {
                    func_L00_00621708(a->f14->f4C(a), func_0045E850(0x339B), 0x96);
                    if (D_001F1480[2015].count < 0xFFFF) {
                        D_001F1480[2015].count++;
                    }
                }
            }
        }
    }
}
