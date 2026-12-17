/* cflags: -ffast-math */
#include "common.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    u8 pad0[6];
    u8 x6;
    u8 x7;
    u8 pad8[0x50 - 8];
    f32 x50;
} Vars;

typedef struct {
    u8 pad0[0x67];
    u8 x67;
} Info;

typedef struct {
    u8 pad0[0xAC];
    Vars *xAC;
    u8 padB0[0x2B0 - 0xB0];
    Info *x2B0;
    u8 pad2B4[0x330 - 0x2B4];
    s32 x330;
} Moby;

extern s32 D_0021DDB8;
extern s32 D_00222A9C;

extern s32 func_L01_004DBBC0(Moby *);
extern s32 func_L01_004DBC38(Moby *, Info *);
extern Moby *func_0053CC58(s32);
extern s32 func_L01_006ACB58(void);
extern void func_004493E8(s32 *a, void (*b)(void *), void *c);
extern void func_L01_004DBF40(void *);

void func_L01_004DBD38(Moby *m) {
    Vars *v = m->xAC;
    Moby *o;
    Info *a;
    s32 i;
    s32 t;
    f32 lim;
    f32 cur;

    if (func_L01_004DBBC0(m) == 0) {
        v->x7 = 0;
        v->x50 = MAX(v->x50 - 0.05f, 0.0f);
        goto done;
    }
    if (0) {
    brk:
        v->x7 = 2;
        goto after;
    }
    if (D_0021DDB8 % 6 == 0) {
        v->x7 = 0;
        i = 0;
        o = func_0053CC58(0);
        while (i < func_L01_006ACB58()) {
            if (o != 0) {
                a = o->x2B0;
                if (a != 0 && (o->x330 != 0 || ((u32)(a->x67 - 7) >= 2 && a->x67 != 10))) {
                    if (func_L01_004DBC38(m, a) != 0) {
                        if (o->x330 != 0) {
                            goto brk;
                        }
                        v->x7 = 1;
                    }
                }
            }
            i++;
            o = func_0053CC58(i);
        }
    }
after:
    t = v->x7;
    if (t == 0) {
        lim = 1.0f;
        cur = v->x50;
    } else if (v->x6 != 0) {
        lim = 0.5f;
        cur = v->x50;
    } else {
        lim = 0.1f;
        cur = v->x50;
        if (t == 2) {
            lim = 0.0f;
        }
    }
    if (lim < cur) {
        v->x50 = MAX(lim, cur - 0.05f);
    } else if (cur < lim) {
        v->x50 = MIN(lim, cur + 0.05f);
    }
done:
    if (v->x50 > 0.0f) {
        func_004493E8(&D_00222A9C, func_L01_004DBF40, m);
    }
}
