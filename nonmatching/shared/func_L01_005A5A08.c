/* Not matching yet: SIZE ours 4488 / disc 4484 (tools/try_func.py func_L01_005A5A08 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -ffast-math -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;          /* 0x10 */
    u8 state;           /* 0x20 */
    u8 pad21[0x0B];
    u8 pad2C[0x69 - 0x2C];
    u8 f69;             /* 0x69 */
    u8 pad6A[0xAC - 0x6A];
    u8 *vars;           /* 0xAC */
    u8 f_B0;            /* 0xB0 */
    u8 padB1[0x0B];
    s16 cls;            /* 0xBC */
    u8 padBE[2];
    vu0_q fC0;          /* 0xC0 */
    vu0_q fD0;          /* 0xD0 */
} Obj;

typedef struct {
    s32 f0;
    Obj *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type1;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
    s32 fC;
    u8 pad10[16];
} Type2;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2;
    u8 f3;
    s32 f4;
    s32 f8;
    u8 padC[8];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[4];
    u8 f28[0x38];
    vu0_q f60;
    vu0_q f70;
    vu0_q f80;
    vu0_q f90;
    vu0_q fA0;
    vu0_q fB0;
    vu0_q fC0;
    u8 padD0[0x30];
    u8 f100[0xC0];
    Type1 *f1C0[4];
    Obj *f1D0[4];
    s32 f1E0[4];
    s32 f1F0;
} Net;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;          /* 0xA0 */
    u8 padB0[0xA0];
    vu0_q vel;          /* 0x150 */
    u8 pad160[0x50];
    f32 f1B0;
    u8 pad1B4[4];
    f32 f1B8;
    u8 pad1BC[0x130];
    Obj *ground;        /* 0x2EC */
    u8 pad2F0[0x25CC - 0x2F0];
    s32 state;          /* 0x25CC */
    s32 step;           /* 0x25D0 */
    s32 type;           /* 0x25D4 */
    u8 pad25D8[0x2EF0 - 0x25D8];
    Obj *obj;           /* 0x2EF0 */
} Hero;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[8];
    struct Moby *next;  /* 0x28 */
    u8 pad2C[0xB0 - 0x2C];
    u8 fB0;
    u8 padB1[0x0B];
    s16 cls;
} Moby;

typedef struct { u8 pad0[8]; s16 f8; u8 fA; } Info;

typedef struct {
    u8 pad0[0x30];
    vu0_q pos;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} PosObj;

extern Net *func_0047D4E8(void);
extern u8 *func_00476690(Obj *);
extern u8 *func_0047BBD8(Obj *);
typedef struct { u8 pad0[4]; s32 f4; } Path;
extern Path *func_004765F0(Obj *);
extern void func_L00_006295A0(s32, s32, s32);
extern void func_0048EC70(u8 *, u8 *, s32, s32, vu0_q *, s32, s32, f32);
extern s32 func_0047D2A8(s32);
extern void func_L01_005A4770(s32, const u8 *, s32);
extern void func_L01_005A5538(s32, vu0_q, s32, s32);
extern Info *func_L00_005F1AE8(Moby *);
extern void func_0047D038(u8 *, s32);

typedef struct { s32 v; } Clock;
extern Clock D_0021DDB8;
extern s32 D_0021E900;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 D_0021DE10;
extern s32 D_0021EBD8;
typedef struct { Hero *p; } HeroRef;
extern HeroRef D_0021E808;
extern s32 D_00222B50;
extern Moby *D_00222D34;
extern Cuboid *D_00222DA0;
extern Type1 D_003B7D50[];
extern Type2 D_003B7BB0[];

static __inline__ vu0_q scale2(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vmulx.xyz %0, %0, %1x" : "=j"(r) : "j"(b), "0"(a));
    return r;
}

static __inline__ vu0_q add2(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vadd.xyz %0, %0, %1" : "=j"(r) : "j"(b), "0"(a));
    return r;
}

static __inline__ f32 flat_length_sq(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 flat_distance_sq(vu0_q a, vu0_q b) {
    return flat_length_sq(vu0_sub_xyz(a, b));
}

static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_x(&saved[0], vu0_reduce_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()));

    saved[1] = root;
    return vu0_read_x(root);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q product = vu0_mul(a, b);
    vu0_q sum = vu0_sum_slot_xyz(product, vu0_ones(), &saved[1]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ vu0_q resize_x(vu0_q v, f32 length) {
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=m"(saved[1]) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = vu0_copy(v); __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

#define resize_start(v, length, weight, r, sum, state)                    \
    {                                                                         \
        vu0_q product, scale;                                                 \
        s32 word;                                                             \
        __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));                    \
        __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));                 \
        r = v;                                                                \
        product = vu0_mul(r, r);                                              \
        sum = vu0_sum_lo_xyz(product, weight);                                \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));   \
    }

static __inline__ vu0_q resize_copy(vu0_q v, f32 length) {
    vu0_q weight = vu0_ones();
    vu0_q r, sum;
    vu0_q saved[2];
    s32 bits, state;

    resize_start(v, length, weight, r, sum, state);
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(state));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}


static __inline__ vu0_q toward(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

static __inline__ void follow_c0(Net *net) {
    net->f1F0++;
    func_L01_005A5538(0, add2(D_0021E808.p->ground->pos,
        scale2(D_0021E808.p->ground->fC0, vu0_const_x(0x40400000))), 1, 0);
    func_L01_005A5538(1, add2(D_0021E808.p->ground->pos,
        scale2(D_0021E808.p->ground->fC0, vu0_const_x(0xC0400000))), 1, 0);
}

static __inline__ vu0_q aim_base(Net *net, vu0_q own) {
    if (net->f1 != 0) return net->f70;
    return own;
}

static __inline__ vu0_q aim_dir(Net *net, vu0_q own) {
    if (net->f1 != 0) return net->f80;
    return own;
}

static __inline__ s32 is_nearer(vu0_q p, Net *net) {
    s32 r;
    f32 d0 = flat_distance_sq(p, net->f1D0[0]->pos);
    f32 d1 = flat_distance_sq(p, net->f1D0[1]->pos);

    r = d1 < d0;
    return (u8)r;
}

typedef struct { u8 f; } Flag;

static __inline__ s32 is_moving(Hero *h) {
    Flag r;

    r.f = 0;
    if (h->type == 9 || 0.0002777778f < flat_length_sq(h->vel)) {
        if (D_0021E808.p->state != 0x37) r.f = 1;
    }
    return r.f;
}

































































































































































// Updates the networked player state: slot tracking, team centre and camera targets.
void func_L01_005A5A08(void) {
    Net *net = func_0047D4E8();

    if (net != 0 && D_0021DDB8.v != net->f4) {
        vu0_q sum;
        s32 i;
        s32 count;
        f32 maxd;
        s32 mask;

        if (D_0021DDB8.v < net->f14) net->f14 = -1000;
        if (net->f18 > D_0021DDB8.v) net->f18 = D_0021DDB8.v;

        if ((D_0021DDB8.v & 0xF) == (((s32)net >> 8) & 0xF)) {
            net->f60 = 0;
            net->f1C = 0;
            net->f20 = 0;
            {
                Obj *o = net->f1D0[0];
                if (o != 0 && o->state != 0xFE && o->state != 0xFD && !(net->f1E0[0] & 1)) {
                    u8 *a = func_00476690(o);
                    u8 *b = func_0047BBD8(net->f1D0[0]);
                    s32 j;
                    for (j = 0; j < 8; j++) {
                        u8 *item = *(u8 **)(a + 0x50 + j * 4);
                        if (item != 0) {
                            net->f60 = add2(net->f60, *(vu0_q *)(item + 0x10));
                            net->f1C++;
                        }
                        if (*(s32 *)(b + 0x50 + j * 4) != 0) net->f20++;
                    }
                }
            }
            {
                Obj *o = net->f1D0[1];
                if (o != 0 && o->state != 0xFE && o->state != 0xFD && !(net->f1E0[1] & 1)) {
                    u8 *a = func_00476690(o);
                    u8 *b = func_0047BBD8(net->f1D0[1]);
                    s32 j;
                    for (j = 0; j < 8; j++) {
                        u8 *item = *(u8 **)(a + 0x50 + j * 4);
                        if (item != 0) {
                            net->f60 = add2(net->f60, *(vu0_q *)(item + 0x10));
                            net->f1C++;
                        }
                        if (*(s32 *)(b + 0x50 + j * 4) != 0) net->f20++;
                    }
                }
            }
            if (net->f1C > 0) {
                f32 inv = 1.0f / (f32)net->f1C;
                net->f60 = scale2(net->f60, vu0_float_x(inv));
            }
        }

        { s32 j; for (j = 3; j >= 0; j--) net->f1C0[j] = 0; }
        net->f3 = 0;
        {
            s32 missing = 0;
            for (i = 0; i < 4; i++) {
                if (net->f1D0[i] != 0) {
                    if (!(net->f1E0[i] & 1) || func_004765F0(net->f1D0[i]) == 0 ||
                        (func_004765F0(net->f1D0[i])->f4 & 0x100)) {
                        missing = 1;
                    }
                    if (!(net->f1E0[i] & 1)) net->f3 = 1;
                }
            }
            if (D_0021E824 == 0 && D_0021E828 == 0) {
                if (missing && D_0021E900 == 0) {
                    func_L00_006295A0(0, 8, 1);
                } else {
                    func_L00_006295A0(0, 8, 0);
                }
            }
        }

        maxd = 0.0f;
        mask = 0;
        count = 0;
        sum = *(vu0_q *)&D_00222B50;
        for (i = 0; i < 4; i++) {
            Obj *o = func_0047D4E8()->f1D0[i];
            if (o != 0 && o->state != 0xFE && o->state != 0xFD && func_004765F0(o) != 0 &&
                !(func_004765F0(o)->f4 & 0x100)) {
                sum = add2(sum, o->pos);
                count++;
            }
        }
        sum = scale2(sum, vu0_float_x(1.0f / (f32)count));
        for (i = 0; i < 4; i++) {
            Obj *o = func_0047D4E8()->f1D0[i];
            if (o != 0 && o->state != 0xFE && o->state != 0xFD && func_004765F0(o) != 0 &&
                !(func_004765F0(o)->f4 & 0x100)) {
                f32 dist = distance(o->pos, sum);
                if (maxd < dist) maxd = dist;
                mask |= *(s32 *)(*(u8 **)(o->vars + 0x1C) + 8);
            }
        }
        func_0048EC70(net->f28, net->f100, 0x30, mask & 0xFFFF, &sum, 0, 0, maxd + 8.0f);

        if (D_0021E808.p->state == 0x37 && net->f3 != 0) {
            if (func_0047D2A8(0xB) != 0) {
                func_L01_005A4770(0xB, (const u8 *)D_0021E808.p->obj, 0);
            }
        }

        if (D_0021DE10 == 0xB && D_0021EBD8 == 2 && D_0021E808.p->state == 0x31 &&
            net->f1D0[0]->f69 != 6 && net->f1D0[1]->f69 != 6) {
            Moby *m;
            Moby *best = 0;
            f32 bestd = 0.0f;

            for (m = D_00222D34; m != 0; m = m->next) {
                if (m->fB0 == 3 && m->cls == 0x2077) {
                    Info *info = func_L00_005F1AE8(m);
                    if (info != 0 && info->f8 == 5 && info->fA != 0) {
                        f32 d = flat_distance_sq(D_0021E808.p->pos, m->pos);
                        if (best == 0 || d < bestd) {
                            bestd = d;
                            best = m;
                        }
                    }
                }
            }
            if (best != 0) func_0047D038((u8 *)best, 0);
        }

        { s32 seen6 = 0; s32 i; for (i = 0; i < 8; i++) {
            s32 duration = D_003B7BB0[D_003B7D50[i].f0].fC;

            if ((D_003B7D50[i].f10 == 0 && duration > 0 && D_0021DDB8.v - D_003B7D50[i].fC >= duration) ||
                D_0021DDB8.v < D_003B7D50[i].fC) {
                D_003B7D50[i].f4 = 0;
                D_003B7D50[i].f0 = 0;
                D_003B7D50[i].f8 = -1;
                D_003B7D50[i].f10 = 0;
                D_003B7D50[i].fC = 0;
                continue;
            }
            if (D_003B7D50[i].f0 == 6) {
                if (seen6) continue;
                seen6 = 1;
            }
            if (D_003B7D50[i].f0 != 0 && D_003B7D50[i].f10 == 0) {
                if (D_003B7D50[i].f0 == 1) {
                    s32 k;
                    for (k = 3; k >= 0; k--) net->f1C0[k] = &D_003B7D50[i];
                    break;
                } else {
                    f32 bests = 0.0f;
                    s32 besti = -1;
                    s32 k;

                    for (k = 0; k < 4; k++) {
                        Obj *o = net->f1D0[k];
                        vu0_q at;
                        f32 d;
                        f32 score;

                        if (o == 0 || o->state == 0xFE || o->state == 0xFD) continue;
                        if (func_004765F0(o) == 0 || (func_004765F0(net->f1D0[k])->f4 & 0x100)) {
                            if (D_003B7D50[i].f0 != 9) continue;
                        score = 100.0f;
                        } else {
                            if (net->f1E0[k] & 1) continue;
                            if (D_003B7D50[i].f0 == 9 || D_003B7D50[i].f4 == net->f1D0[k] || net->f1C0[k] != 0 ||
                                net->f1D0[k]->f69 >= 6) continue;
                        score = 100.0f;
                        }
                        if (D_003B7D50[i].f4 != 0) {
                            at = D_003B7D50[i].f4->pos;
                        } else if (D_003B7D50[i].f14 >= 0) {
                            at = D_00222DA0[D_003B7D50[i].f14].pos;
                        } else {
                            at = vu0_zero();
                        }
                        d = flat_distance(net->f1D0[k]->pos, at);
                        score /= d < 100.0f ? d : 100.0f;
                        if (bests < score) {
                            bests = score;
                            besti = k;
                        }
                    }
                    if (besti >= 0) net->f1C0[besti] = &D_003B7D50[i];
                }
            }
        } }

        {
            vu0_q vel;
            vu0_q dir;
            vu0_q base;
            Hero *h;
            
            vu0_q old;

            vel = scale2(D_0021E808.p->vel, vu0_const_x(0x3D4CCCCD));
            old = scale2(net->f90, vu0_const_x(0x41980000));
            old = scale2(old, vu0_const_x(0x3D4CCCCD));
            vel = add2(vel, old);
            net->f90 = vel;
            net->fA0 = add2(D_0021E808.p->pos, scale2(vel, vu0_const_x(0x42700000)));
            dir = vel;
            base = D_0021E808.p->pos;
            if (net->f1 != 0) {
                base = aim_base(net, base);
                dir = aim_dir(net, dir);
            }
            
            if (D_0021E808.p->ground != 0 && D_0021E808.p->ground->cls == 0x2607) {
                follow_c0(net);
            } else if (D_0021E808.p->ground != 0 && D_0021E808.p->ground->cls == 0x1671) {
                net->f1F0++;
                func_L01_005A5538(0, add2(D_0021E808.p->ground->pos,
                    scale2(D_0021E808.p->ground->fD0, vu0_const_x(0x40400000))), 1, 0);
                func_L01_005A5538(1, add2(D_0021E808.p->ground->pos,
                    scale2(D_0021E808.p->ground->fD0, vu0_const_x(0xC0400000))), 1, 0);
            } else if (D_0021E808.p->ground != 0 && D_0021E808.p->ground->cls == 0x2450) {
                follow_c0(net);
            } else if (D_0021DE10 == 0xB && D_0021EBD8 == 2 && D_0021E808.p->state == 0x31) {
                net->f1F0 = 0;
                if (net->f1D0[0]->f69 == 6) {
                    vu0_q away;
                    func_L01_005A5538(0, net->f1D0[0]->pos, 1, 1);
                    away = resize_copy(toward(net->f1D0[0]->pos, net->f1D0[1]->pos), 4.0f);
                    func_L01_005A5538(1, add2(net->f1D0[0]->pos, away), 1, 1);
                } else if (net->f1D0[1]->f69 == 6) {
                    vu0_q away;
                    func_L01_005A5538(1, net->f1D0[1]->pos, 1, 1);
                    away = resize_copy(toward(net->f1D0[1]->pos, net->f1D0[0]->pos), 4.0f);
                    func_L01_005A5538(0, add2(net->f1D0[1]->pos, away), 1, 1);
                } else {
                    func_L01_005A5538(0, net->f1D0[0]->pos, 1, 1);
                    func_L01_005A5538(1, net->f1D0[1]->pos, 1, 1);
                }
            } else if (D_0021E808.p->state == 0x98) {
                vu0_q t;
                vu0_q hi;
                vu0_q lo;

                net->f1F0 = 0;
                t = scale2(D_0021E808.p->obj->fD0, vu0_const_x(0x40C00000));
                hi = add2(base, t);
                lo = vu0_sub_xyz(base, t);
                if (net->f1D0[0] != 0 && net->f1D0[1] != 0 && is_nearer(hi, net)) {
                    func_L01_005A5538(1, hi, 1, 1);
                    func_L01_005A5538(0, lo, 1, 1);
                } else {
                    func_L01_005A5538(0, hi, 1, 1);
                    func_L01_005A5538(1, lo, 1, 1);
                }
            } else if (is_moving(D_0021E808.p)) {
                vu0_q side;
                vu0_q tmp;
                vu0_q hi;
                vu0_q lo;
                f32 len;

                net->f1F0 = 0;
                tmp = resize_x(dir, dot(dir, D_0021E808.p->obj->fC0));
                dir = tmp;
                if (D_0021E808.p->type == 0xF || D_0021E808.p->type == 9) len = 8.0f;
                else len = 4.0f;
                
                if (fabs_asm(D_0021E808.p->f1B8 * 2.0f) < fabs_asm(D_0021E808.p->f1B0)) len *= 2.0f;
                side = vu0_resize_copy(D_0021E808.p->obj->fD0, len);
                
                if (D_0021E808.p->type == 9) {
                    hi = add2(base, side);
                    lo = vu0_sub_xyz(base, side);
                    tmp = scale2(D_0021E808.p->obj->fC0, vu0_const_x(0x40400000));
                    hi = add2(hi, tmp);
                    lo = add2(lo, tmp);
                } else {
                    tmp = vu0_const_x(0x42340000);
                    dir = scale2(dir, tmp);
                    tmp = add2(base, dir);
                    hi = add2(tmp, side);
                    lo = vu0_sub_xyz(tmp, side);
                }
                if (D_0021E808.p->type == 0xF ||
                    (net->f1D0[0] != 0 && net->f1D0[1] != 0 && is_nearer(hi, net))) {
                    func_L01_005A5538(1, hi, 0, 1);
                    func_L01_005A5538(0, lo, 0, 1);
                } else {
                    func_L01_005A5538(0, hi, 0, 1);
                    func_L01_005A5538(1, lo, 0, 1);
                }
            } else {
                func_L01_005A5538(0, net->fB0, 0, 1);
                func_L01_005A5538(1, net->fC0, 0, 1);
            }
        }
        net->f4 = D_0021DDB8.v;
    }
    D_0021E900 = D_0021E900 - 1 > -1 ? D_0021E900 - 1 : 0;
}
