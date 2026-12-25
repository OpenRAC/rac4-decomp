#include "common.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Moby Moby;

typedef struct Ent {
    s32 x0;
    Moby *x4;
} Ent;

typedef struct Vars {
    u8 _p0[0x670];
    u8 x670;
    u8 _p671;
    u8 x672;
    u8 x673;
    u8 _p674[0x6A4 - 0x674];
    s16 x6A4;
    s16 x6A6;
    u8 _p6A8[0x6B8 - 0x6A8];
    s32 x6B8;
    Ent *x6BC;
} Vars;

struct Moby {
    u8 _p0[0x10];
    u128 x10;
    u8 x20;
    u8 _p21[0x67 - 0x21];
    u8 x67;
    u8 _p68;
    u8 x69;
    u16 x6A;
    u8 _p6C[0xAC - 0x6C];
    Vars *xAC;
    u8 _pB0[0xBC - 0xB0];
    s16 xBC;
};

typedef struct Hook {
    u8 _p0[0xC];
    void (*xC)(Moby *, Moby *);
} Hook;

typedef struct Game {
    u8 _p0[0x2FB8];
    u8 x2FB8;
} Game;

typedef struct Info {
    s32 x0;
    s32 x4;
    u8 _p8[0x18];
} Info;

extern Game *D_L01_0021E888;
extern Moby *D_00247900[];
extern Info D_003B7D90[];

extern Ent *func_L01_005A9868(s32);
extern Ent *func_L01_005A9068(Moby *, Ent *);
extern void func_L01_005A9078(Moby *, Ent *, s32);
extern void func_L01_005A90A8(Moby *, Ent *);
extern void func_L01_004A9D60(Moby *, s32);
extern void func_00474368(void *, s32, s32);
extern Hook *func_0046DD08(s32, s32, s32);
extern s32 coll_test_sphere(u128 *, s32, Moby *, u128 *, f32);
extern s32 func_0045DFC8(s16, s16, s16, void *, f32, f32, f32, f32);

void func_L01_004A6770(Moby *o)
{
    Vars *v = o->xAC;
    Ent *e;
    Ent *n;
    s32 i;
    s32 cnt;

    if (v->x670 != 0 && o->x20 != 0x13) return;
    e = func_L01_005A9868(v->x672);
    if (e == NULL) return;
    if (o->x69 == 7) {
        if (e->x0 != 9) return;
        if (o->x6A < 3) return;
        v->x6BC = func_L01_005A9068(o, e);
        func_00474368(o, 0x17, 6);
        return;
    }
    if (o->x20 == 0xE) return;
    if (e->x0 == 1) {
        Ent *c = v->x6BC;
        if (c != NULL) {
            if (o->x20 == 0x13) {
                if (o->x67 < 5) o->x67 = 2;
                return;
            }
            if (o->x20 == 0x12 && c->x4 != NULL && c->x0 == 0xA) {
                Hook *h = func_0046DD08(c->x4->xBC, 5, 0x10);
                if (h != NULL) {
                    h->xC(v->x6BC->x4, o);
                }
            }
            func_L01_005A90A8(o, v->x6BC);
            v->x6BC = NULL;
        }
        if (v->x6A6 == 0) {
            func_L01_004A9D60(o, 1);
        }
        v->x6A6 = 500;
        return;
    }
    if (o->x69 == 6) return;
    if (o->x69 == 3) return;
    if (v->x6BC != NULL) {
        func_L01_005A9078(o, v->x6BC, 0);
        v->x6BC = NULL;
    }
    v->x6BC = func_L01_005A9068(o, e);
    if (v->x6BC == NULL) return;
    if (v->x6BC->x0 == 0xA) {
        cnt = coll_test_sphere(&v->x6BC->x4->x10, 1, o, NULL, 2.0f);
        for (i = 0; i < cnt; i++) {
            s16 id = D_00247900[i]->xBC;
            if (id == 0x2722 || id == 0x2054 || id == 0x2064 || id == 0x205E) {
                func_0045DFC8(0x354B, -1, 3, o, 0.0f, 1.0f, 0.0f, 64.0f);
                func_L01_005A90A8(o, v->x6BC);
                v->x6BC = NULL;
                return;
            }
        }
    }
    if (v->x6BC->x0 == 0xC && D_L01_0021E888->x2FB8 == 0) {
        func_L01_005A90A8(o, v->x6BC);
        v->x6BC = NULL;
        return;
    }
    func_L01_004A9D60(o, v->x6BC->x0);
    switch (v->x6BC->x0) {
    case 7:
        func_00474368(o, 8, 6);
        break;
    case 2:
        func_00474368(o, 0xD, 6);
        break;
    case 3:
        func_00474368(o, 0xF, 6);
        break;
    case 4:
        func_00474368(o, 0xC, 6);
        break;
    case 5:
        func_00474368(o, 0x10, 6);
        break;
    case 6:
        func_00474368(o, 0x13, 6);
        break;
    case 8:
        func_00474368(o, 0x11, 6);
        break;
    case 10:
        func_00474368(o, 0x12, 6);
        break;
    case 11:
        func_00474368(o, 0x14, 6);
        break;
    case 12:
        func_00474368(o, 0x15, 6);
        break;
    default:
        func_L01_005A90A8(o, v->x6BC);
        v->x6BC = NULL;
        break;
    }
    n = v->x6BC;
    if (n != NULL) {
        v->x6B8 = D_003B7D90[n->x0].x4;
        v->x673 = *(u8 *)n;
        v->x6A4 = 0;
    }
}
