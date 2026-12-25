/* cflags: @divpad -mvu0-use-vf0-vf8 */
/* PAL near miss. BYTES 85/5060 (44 words differ).
 * Check: python3 tools/check_func.py --version pal func_00434418 nonmatching/pal/game/func_00434418.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x10];
    s32 x10;
} MobyClass;

typedef struct {
    vu0_q x0;
    u8 pad10[0x14 - 0x10];
    s16 x14;
    u8 x16;
    u8 x17;
    f32 x18;
    f32 x1C;
    s16 x20;
    u8 x22;
    s8 x23;
    s32 x24;
    s32 x28;
    s16 x2C;
    u8 pad2E[2];
    s16 x30;
    u8 x32;
    u8 x33;
    f32 x34;
    f32 x38;
    f32 x3C;
    Moby *x40;
    u8 pad44[0x4C - 0x44];
    s32 x4C;
    u8 pad50[0x60 - 0x50];
    vu0_q x60;
    f32 x70;
    f32 x74;
    f32 x78;
    f32 x7C;
} Pvar;

struct Moby {
    u8 pad0[0x10];
    vu0_q x10;
    u8 x20;
    u8 pad21[0x23 - 0x21];
    u8 x23;
    MobyClass *x24;
    u8 pad28[0x2C - 0x28];
    u8 x2C;
    u8 pad2D[0x34 - 0x2D];
    u16 x34;
    u8 pad36[0x70 - 0x36];
    f32 x70;
    u8 pad74[0x98 - 0x74];
    s32 x98;
    u8 pad9C[0xAC - 0x9C];
    Pvar *xAC;
    u8 padB0[0xB8 - 0xB0];
    Moby *xB8;
    s16 xBC;
    u8 xBE;
    u8 padBF;
    vu0_q xC0[3];
};

typedef struct {
    s32 pad0;
    s32 x4;
} HeroSub;

struct Hero {
    u8 pad0[0x40];
    vu0_q x40;
    u8 pad50[0xA0 - 0x50];
    vu0_q xA0;
    u8 padB0[0x25CC - 0xB0];
    s32 x25CC;
    u8 pad25D0[0x26E4 - 0x25D0];
    s32 x26E4;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *x2EF0;
    u8 pad2EF4[0x2F14 - 0x2EF4];
    s32 x2F14;
    u8 pad2F18[0x2F28 - 0x2F18];
    HeroSub *x2F28;
};

typedef struct {
    u8 pad0[0xA0];
    vu0_q xA0;
    u8 padB0[0x2F14 - 0xB0];
    s32 x2F14;
    u8 pad2F18[0x31F0 - 0x2F18];
} Player;

typedef struct {
    u8 pad0[0x10];
    u8 x10;
    u8 pad11[0x1C - 0x11];
    Moby *x1C;
} Snd;

typedef struct {
    void (*x0)(s32);
    u8 pad4[0x24 - 4];
    void (*x24)(void);
} Hook;

typedef struct {
    f32 x0;
    u8 pad4[0x14 - 4];
    f32 x14;
} Target;

typedef struct {
    u8 pad0[0x46];
    u8 x46;
} TargetClass;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[3];
    TargetClass *x24;
    u8 pad28[0x34 - 0x28];
    u16 x34;
} ListMoby;

extern s32 D_0021EE54;
extern Hero *D_0021EE38;
extern s32 *D_0021DE2C;
extern Player D_00339500[];
extern Moby *D_L01_00247900[];
extern Moby *D_00239858[];
extern vu0_q D_00239860;
extern s32 D_0022121C[1];

extern Hero *func_00511CF0(s32);
extern void func_00433B10(f32 *, f32);
extern f32 func_00454328(f32, f32);
extern void func_004342A8(Moby *);
extern s32 func_004EB2A0(vu0_q *, vu0_q *, Pvar *, s32, f32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void func_00433898(Moby *);
extern s32 func_004337F0(Pvar *);
extern void func_00433A08(Moby *);
extern s32 func_00453D20(s16 *);
extern void func_00474368(Moby *, s32, s32);
extern void func_00433B68(Moby *);
extern Hook *func_0046DD08(s32, s32, s32);
extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern s32 func_00449A28(void *, void (*)(void), Moby *);
extern void func_004368B8(void);
extern void func_00435DD0(void);
extern void func_00436298(void);
extern void func_00436A78(Moby *, vu0_q, vu0_q);
extern s32 func_00433C40(Moby *);
extern void func_00461A80(s32);
extern Snd *func_004546C8(s16);
extern void func_004E2A48(s16);
extern s32 func_00436ED8(Moby *, s32);
extern void func_004EB6C0(Moby *);
extern void func_0046C6B0(Moby *);
extern s32 func_00436E98(s32);
extern void func_00436E58(Moby *, s32);
extern s16 func_004E2EF0(s32, s32, Moby *);
extern void func_00433688(Moby *, s32);
extern s32 func_00444060(vu0_q *, s32, Moby *, s32, f32);
extern Target *func_00476F70(Moby *);
extern s32 func_004EB588(Moby *, Moby *);
extern void func_00433C88(Moby *, f32);
extern void func_004EB520(Moby *, Moby *, s32);
extern f32 func_005499E0(s32, s32, s32, s32);
extern s16 func_0054BD48(s32, s32);
extern s32 func_0054BCF0(s32, s32, s32);
extern void func_00436FC0(Moby *, vu0_q, vu0_q, f32, s32, s32);
extern void func_00433E98(Moby *);
extern s32 func_00433788(u8);
extern void func_004EB098(vu0_q *, vu0_q *, f32);
extern void func_00470990(Moby *, s32, s32, s32);
extern s32 func_004E28D8(Moby *, s16);
extern void func_004EB600(Moby *);
extern s8 func_00475F88(s32, s32, f32);
extern void func_00470FD0(Moby *);

static __inline__ s32 entered(Moby *m) {
    if ((m->xBE ^ 1) & 1) {
        m->xBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ s32 out_of_bounds(vu0_q p) {
    s32 r = 0;
    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f
        || vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
        r = 1;
    }
    return (u8)r;
}

typedef struct {
    u8 f;
} Flag;

static __inline__ s32 active(HeroSub *p) {
    return p->x4 != 0;
}

static __inline__ u8 has_vehicle(Hero *p) {
    Flag r;

    r.f = 0;
    if (p != 0 && p->x25CC != 0x9B) {
        if (p->x2F28 != 0) {
            r.f = active(p->x2F28);
        }
    }
    return r.f;
}

static __inline__ Moby *vehicle(Hero *p) {
    if (has_vehicle(p)) {
        return p->x2EF0;
    }
    return 0;
}

/* Squared distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q product = vu0_square(vu0_sub_xyz(a, b));
    vu0_q sum = vu0_sum_slot_xyz(product, vu0_ones(), &saved[1]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* vu0_resize_own with the squared length worked out by the caller. */
static __inline__ vu0_q resize(vu0_q v, f32 length, vu0_q sum) {
    vu0_q out, r, scale;
    vu0_q saved[2];
    s32 bits, word, q;

    word = vu0_word(length);
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : :);
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

static __inline__ s32 within(vu0_q a, vu0_q b, f32 limit) {
    s32 r = 1;
    if (!(distance2(a, b) < limit)) {
        r = 0;
    }
    return (u8)r;
}

/* Frees the moby's sound handle and slot when it is destroyed. */
static __inline__ void release(Moby *moby, Pvar *q) {
    Snd *snd;
    if (q->x24 != -1) {
        func_00461A80(q->x24);
    }
    q->x24 = -1;
    snd = func_004546C8(q->x20);
    if (snd != 0 && moby == snd->x1C && snd->x10 != 0) {
        func_004E2A48(q->x20);
        q->x20 = -1;
    }
    func_00436ED8(moby, q->x16);
}

static __inline__ void destroy(Moby *moby, Pvar *q) {
    release(moby, q);
    if (q->x17 >= 9) {
        func_004EB6C0(moby);
    }
    func_0046C6B0(moby);
}

/* Updates a deployed homing device: flies it, idles it, arms it and fires at a target, then removes it. */
void func_00434418(Moby *moby) {
    Pvar *q = moby->xAC;
    Hero *hero = func_00511CF0(q->x16);
    vu0_q start = moby->x10;
    f32 spd_y;
    f32 spd_x;
    f32 scale;
    vu0_q *mtx;
    vu0_q *m;
    f32 size;

    if (q->x17 >= 0x62) {
        q->x2C = 1;
    }
    func_00433B10(&q->x70, 0.01f);
    func_00433B10(&q->x7C, 0.006f);
    func_00433B10(&q->x78, 0.005f);
    func_00433B10(&q->x74, 0.015f);
    q->x34 = func_00454328(q->x34, 0.0f);
    q->x38 = func_00454328(q->x38, q->x3C);
    if (q->x17 >= 9 && moby->x20 != 0) {
        func_004342A8(moby);
    }
    spd_y = 1.6f;
    if (D_0021EE54 == 1) {
        spd_y = 1.2f;
    }
    spd_x = 3.5f;
    if (D_0021EE54 == 1) {
        spd_x = 2.2f;
    }
    switch (moby->x20) {
    case 0: {
        vu0_q aim;
        vu0_q p0, p1, p2, p3, p4, p5;
        s32 hit;

        if (entered(moby)) {
            q->x14 = 0x11;
        }
        aim = vu0_resize_copy(q->x60, 0.2f);
        aim = vu0_add_xyz(aim, moby->x10);
        q->x22 = func_004EB2A0(&q->x60, &aim, q, q->x22 != 0, 0.0048f);
        moby->x10 = vu0_add_xyz(moby->x10, q->x0);
        if (out_of_bounds(moby->x10)) {
            destroy(moby, q);
            return;
        }
        mtx = moby->xC0;
        {
            vu0_q pos = moby->x10;
            vu0_q half = vu0_const_x(0x3F000000);
            vu0_q step;

            p0 = vu0_sub_xyz(pos, vu0_scale_xyz(mtx[2], half));
            step = vu0_scale_xyz(q->x0, vu0_const_x(0x40400000));
            p1 = vu0_sub_xyz(vu0_add_xyz(pos, step), vu0_scale_xyz(mtx[2], half));
            p2 = vu0_sub_xyz(vu0_add_xyz(pos, mtx[1]), vu0_scale_xyz(mtx[2], half));
            p3 = vu0_sub_xyz(vu0_add_xyz(vu0_add_xyz(pos, mtx[1]), step), vu0_scale_xyz(mtx[2], half));
            p4 = vu0_sub_xyz(vu0_sub_xyz(pos, mtx[1]), vu0_scale_xyz(mtx[2], half));
            p5 = vu0_sub_xyz(vu0_add_xyz(vu0_sub_xyz(pos, mtx[1]), step), vu0_scale_xyz(mtx[2], half));
        }
        m = mtx;
        hit = 0;
        if (func_004416B0(&p0, &p1, 0x82, 0, 0) != 0
            || func_004416B0(&p2, &p3, 0x82, 0, 0) != 0
            || func_004416B0(&p4, &p5, 0x82, 0, 0) != 0) {
            hit = 2;
        }
        func_00433898(moby);
        if (func_004337F0(q) == 0) {
            func_00433A08(moby);
        }
        if (hit == 0) {
            Moby *ride = vehicle(hero);
            s32 restore = 0;
            Hook *hook;

            if (ride != 0 && ride->x98 != 0) {
                ride->x98 = 0;
                restore = 1;
            }
            hook = func_0046DD08(0x260A, 0, 4);
            if (hook != 0) {
                hook->x0(0);
            }
            if (func_004416B0(&start, &moby->x10, 0x1000, moby->xB8, 0) != 0) {
                Moby *h = D_00239858[0];
                if (h != 0 && h->x20 != 0xFE && h->x20 != 0xFD) {
                    if (h->xBC != 0x253A && h->xBC != 0x2554 && h->xBC != 0x2555 && h->xBC != 0x2556) {
                        if (h->xBC != 0x2557) {
                            hit = 1;
                        }
                    }
                } else {
                    hit = 2;
                }
            }
            if (hook != 0) {
                hook->x0(1);
            }
            if (restore) {
                ride->x98 = ride->x24->x10;
            }
        }
        if (func_00453D20(&q->x14) != 0 || hit != 0) {
            vu0_q n;
            vu0_q dir;
            vu0_q side, way;
            vu0_q top;
            vu0_q move;
            vu0_q up;

            move = vu0_resize_copy(q->x60, 0.1f);
            moby->x10 = vu0_add_xyz(moby->x10, move);
            func_00474368(moby, 1, -1);
            mtx = &n;
            *mtx = q->x60;
            vu0_normalize(mtx);
            dir = n;
            {
                s32 acc;
                vu0_q row;

                row = moby->xC0[0];
                up = dir;
                side = vu0_cross_acc(row, up, row, acc);
                top = vu0_cross_acc(up, side, up, acc);
                up = resize(side, q->x18, vu0_sum_acc(vu0_mul(side, side), vu0_ones(), acc));
            }
            way = dir;
            dir = up;
            up = vu0_resize_copy(way, q->x1C);
            moby->xC0[0] = top;
            m[1] = dir;
            m[2] = up;
        }
        func_00433B68(moby);
        if (func_0047C6F8(vu0_set_w(moby->x10, vu0_w_const(0x40C0)), 96.0f, 0) >= 0) {
            func_00449A28(D_0022121C, func_004368B8, moby);
            func_00436A78(moby, moby->x10, start);
        }
        break;
    }
    case 1:
        if (entered(moby)) {
            q->x14 = 0;
        }
        if (func_00436E98(q->x16) == 0) {
            func_00436E58(moby, q->x16);
        }
        q->x4C = 0;
        q->x34 = 0.0f;
        q->x38 = 0.0f;
        q->x40 = 0;
        q->x23 = 0x11;
        func_004E2EF0(1, 0, moby);
        func_00474368(moby, 2, -1);
        break;
    case 2: {
        vu0_q move;

        if (out_of_bounds(moby->x10)) {
            release(moby, q);
            func_0046C6B0(moby);
            return;
        }
        func_00433B68(moby);
        func_00433898(moby);
        if (spd_x <= q->x18 && spd_y <= q->x1C) {
            func_00474368(moby, 7, -1);
        }
        move = vu0_resize_copy(q->x60, 0.01f);
        moby->x10 = vu0_add_xyz(moby->x10, move);
        if (func_00433C40(moby) != 0) {
            func_00449A28(D_0022121C, func_00435DD0, moby);
            func_00436A78(moby, moby->x10, start);
        }
        break;
    }
    case 4: {
        f32 t;
        s32 first = entered(moby);

        if (first) {
            q->x28++;
            q->x30 = 0x21;
            func_004E2EF0(2, 0, moby);
            func_00433688(moby, 1);
            if (q->x17 >= 9) {
                s32 i;
                s32 count = func_00444060(&moby->x10, 1, D_0021EE38->x2EF0, 0, 16.0f);
                for (i = 0; i < count; i++) {
                    Moby *m = D_L01_00247900[i];
                    Target *tg = func_00476F70(m);

                    if (m != vehicle(hero) && m != 0 && m->x20 != 0xFE && m->x20 != 0xFD && m->x24 != 0
                        && ((TargetClass *)m->x24)->x46 == 5 && (m->x34 & 0x1000)
                        && func_004EB588(moby, m) != 0 && tg != 0 && tg->x0 > 0.0f && !(m->x34 & 2)) {
                        q->x40 = m;
                    }
                }
            }
            if (D_0021EE54 == 0) {
                Hook *hook = func_0046DD08(0x2682, 0, 0x28);
                if (hook != 0 && hook->x24 != 0) {
                    hook->x24();
                }
            }
        }
        t = (f32)q->x30 / 33.0f;
        if (func_00453D20(&q->x30) != 0) {
            moby->x20 = 3;
            q->x30 = 0x21;
            if (q->x17 >= 9 && q->x40 != 0 && q->x40->x20 != 0xFE && q->x40->x20 != 0xFD) {
                Target *tg = func_00476F70(q->x40);
                if (tg != 0 && tg->x0 > 0.0f && !(q->x40->x34 & 2)) {
                    vu0_q dir;
                    vu0_q way;
                    f32 range;

                    dir = q->x40->x10;
                    dir = vu0_add_xyz(dir, vu0_scale_xyz(hero->x40, vu0_load_x(tg->x14)));
                    func_004E2EF0(5, 0, moby);
                    way = vu0_sub_xyz(dir, moby->x10);
                    dir = way;
                    dir = vu0_resize_copy(dir, 1.25f);
                    func_004EB520(moby, q->x40, 0x23);
                    range = func_005499E0(hero->x26E4, 8, 0, 1);
                    func_00436FC0(moby, moby->x10, dir, range, func_0054BD48(hero->x26E4, 8),
                                  func_0054BCF0(hero->x26E4, 8, 4));
                    break;
                }
            }
            q->x40 = 0;
        } else if (q->x17 >= 9) {
            if (q->x40 != 0 && q->x40->x20 != 0xFE && q->x40->x20 != 0xFD && func_00433C40(moby) != 0) {
                func_00449A28(D_0022121C, func_00436298, moby);
                func_00433C88(moby, t * 0.4f);
            }
        }
    }
    case 3:
    case 7: {
        Hero *r = func_00511CF0(q->x16);
        s32 team;
        s32 i;
        s32 found;
        Player *player;
        vu0_q *pos;
        Hook *hook;
        vu0_q from;
        vu0_q to;

        if (r != 0) {
            team = r->x2F14;
        } else {
            team = q->x33;
        }
        found = 0;
        for (i = 0, player = &D_00339500[0]; i < *D_0021DE2C; i++, player = &D_00339500[i]) {
            if (player->x2F14 != team && distance2(player->xA0, moby->x10) < 25.0f) {
                found = 1;
                break;
            }
        }
        if (D_0021EE54 != 1 || found != 0) {
            func_00433E98(moby);
        }
        if (moby->x20 == 7) {
            func_00474368(moby, 3, -1);
            if (D_0021EE54 == 1) {
                if (q->x17 != 0) {
                    q->x14 = 0x4E2;
                } else {
                    q->x14 = 0x2EE;
                }
            } else {
                q->x14 = (s32)((f32)func_00433788(q->x17) * 50.0f);
            }
        }
        m = moby->xC0;
        pos = &moby->x10;
        from = *pos;
        to = vu0_sub_xyz(from, vu0_scale_xyz(m[2], vu0_float_x(spd_y)));
        hook = func_0046DD08(0x260A, 0, 4);
        if (hook != 0) {
            hook->x0(0);
        }
        if (func_004416B0(&from, &to, 0, 0, 0) == 0) {
            func_004EB098(pos, &q->x0, 0.008f);
            q->x0 = vu0_resize_copy(q->x0, 0.14000002f);
            moby->x10 = vu0_add_xyz(moby->x10, q->x0);
        } else if ((D_0021EE54 != 1 || func_004416B0(&from, &to, 0x2002, 0, 0) != 0) && q->x32 == 0
                   && within(D_00239860, moby->x10, spd_y * spd_y * 0.85f)) {
            moby->x10 = vu0_add_xyz(moby->x10, vu0_scale_xyz(m[2], vu0_const_x(0x3CA3D70B)));
        } else {
            q->x32 = 1;
        }
        if (hook != 0) {
            hook->x0(1);
        }
        if (q->x14 < 0x96) {
            if (q->x23 > 0) {
                func_00470990(moby, 0xFF, 0, 0);
            } else {
                func_00470990(moby, 0, 0, 0);
            }
            if (q->x23 == 0x11) {
                func_004E2EF0(3, 0, moby);
            }
            if (--q->x23 < -0x10) {
                q->x23 = 0x11;
            }
        }
        if (func_00453D20(&q->x14) != 0) {
            func_00474368(moby, 5, -1);
        }
        func_00433898(moby);
        if (func_004E28D8(moby, q->x20) == 0) {
            q->x20 = func_004E2EF0(0, 4, moby);
        }
        if (func_00433C40(moby) != 0) {
            func_00449A28(D_0022121C, func_00435DD0, moby);
        }
        if (q->x17 >= 9) {
            func_004EB600(moby);
        }
        break;
    }
    case 5: {
        f32 t;

        if (entered(moby)) {
            q->x14 = 0x11;
        }
        t = (f32)q->x14 / 17.0f;
        if (func_00453D20(&q->x14) != 0) {
            destroy(moby, q);
            return;
        }
        if (func_00433C40(moby) != 0) {
            moby->x23 = func_00475F88(0, 0x32, t);
            func_00449A28(D_0022121C, func_00435DD0, moby);
        }
        break;
    }
    }
    size = q->x18;
    scale = moby->x70;
    moby->x2C = 0xFF;
    moby->x70 = size * scale;
    moby->x98 = moby->x24->x10;
    func_00470FD0(moby);
    moby->x70 = scale;
    moby->x98 = 0;
}
