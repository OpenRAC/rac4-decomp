/* C adapted from OpenRAC/rac3-decomp func_L39_006B6158. */
#include "common.h"

typedef struct E {
    u8 pad0[0x1C];
    s32 f1C;
} E;

typedef struct I {
    s32 f0;
    s32 count;
    E **arr;
} I;

typedef struct M {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    u8 f8;
    u8 pad9[7];
    s32 f10;
    u8 pad14[4];
    I items[1];
} M;

typedef struct L {
    s32 f0;
    u8 pad4[0x3D0 - 4];
    M a;
    u8 pad3F4[0x440 - 0x3F4];
    M b;
} L;

typedef struct G {
    u8 pad0[0x3C];
    L *f3C;
} G;

typedef struct B {
    u8 v;
} B;

typedef struct T {
    u8 pad0[0x260];
    s32 f260;
    u8 pad264[0x27E - 0x264];
    u8 f27E;
    u8 pad27F[0x28C - 0x27F];
    u8 f28C;
    u8 pad28D;
    u8 f28E;
    u8 f28F;
    s32 f290;
    s32 f294;
} T;

extern G *D_002234A4;
extern void func_L00_0076A658(L *);
extern void func_L00_007698F0(L *);

void func_L00_00756330(T *this) {
    L *l = D_002234A4->f3C;
    I *p;
    I *p2;
    B b;
    u8 found;
    u8 found2;
    s32 i;
    s32 id;

    if (this->f28C != 0) {
        if (l->f0 >= 0 && l->b.f8 == 0 && l->a.f8 == 0) {
            func_L00_0076A658(l);
            func_L00_007698F0(l);
            this->f28C = 0;
        }
    }
    if (l->b.f10 != this->f290 || l->a.f10 != this->f294) {
        b.v = 0;
        p = 0;
        if (l->a.f0 != 0 && l->a.f4 >= 0) {
            p = &l->a.items[l->a.f4];
        }
        if (p != 0) {
            if (l->a.f8 == 0) {
                b.v = 1;
            }
        }
        if (!b.v) {
            return;
        }
        b.v = 0;
        p = 0;
        if (l->b.f0 != 0 && l->b.f4 >= 0) {
            p = &l->b.items[l->b.f4];
        }
        if (p != 0) {
            if (l->b.f8 == 0) {
                b.v = 1;
            }
        }
        if (b.v) {
            found = 0;
            this->f290 = l->b.f10;
            id = this->f260;
            this->f294 = l->a.f10;
            p = 0;
            if (l->b.f0 != 0 && l->b.f4 >= 0) {
                p = &l->b.items[l->b.f4];
            }
            if (p != 0) {
                for (i = 0; i < p->count; i++) {
                    if (p->arr[i]->f1C == id) {
                        found = 1;
                        break;
                    }
                }
            }
            this->f28F = found;
            found2 = 0;
            id = this->f260;
            p2 = 0;
            if (l->a.f0 != 0 && l->a.f4 >= 0) {
                p2 = &l->a.items[l->a.f4];
            }
            if (p2 != 0) {
                for (i = 0; i < p2->count; i++) {
                    if (p2->arr[i]->f1C == id) {
                        found2 = 1;
                        break;
                    }
                }
            }
            this->f28E = found2;
            this->f27E = 0;
        }
    }
}
