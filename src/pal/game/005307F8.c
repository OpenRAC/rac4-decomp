/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct {
    f32 x, y, z;
    u8 pad0C[0x44 - 0xC];
    f32 speed;
    f32 rate;
    u8 pad4C[0xB0 - 0x4C];
} Spring;

typedef struct {
    u8 pad00[0xC0];
    vu0_q rows[4];
} Moby;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0x1C - 0x11];
    Moby *f1C;
} Sound;

typedef struct {
    u8 pad000[0x128];
    f32 f128;
    f32 f12C;
    u8 pad130[0x1A0 - 0x130];
    s32 f1A0;
    s32 f1A4;
    u8 pad1A8[0x1DC - 0x1A8];
    s32 f1DC;
    s64 f1E0;
} Pad;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q fA0;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    u8 padBC[0x130 - 0xBC];
    vu0_q f130;
    u8 pad0140[0x150 - 0x140];
    vu0_q f150;
    u8 pad0160[0x1A0 - 0x160];
    vu0_q f1A0;
    u8 pad01B0[0x370 - 0x1B0];
    s32 f370;
    u8 pad0374[0x64C - 0x374];
    s32 f64C;
    u8 pad0650[0x658 - 0x650];
    f32 f658;
    u8 pad065C[0x930 - 0x65C];
    Spring f930[5];
    u8 pad0CA0[0x1780 - 0xCA0];
    f32 f1780;
    f32 f1784;
    u8 pad1788[0x17A4 - 0x1788];
    f32 f17A4;
    u8 pad17A8[0x1E20 - 0x17A8];
    s32 f1E20;
    f32 f1E24;
    f32 f1E28;
    f32 f1E2C;
    s32 f1E30;
    s32 f1E34;
    s16 f1E38;
    u8 pad1E3A[0x1E40 - 0x1E3A];
    s16 f1E40;
    s16 f1E42;
    u8 pad1E44[0x1E4A - 0x1E44];
    s16 f1E4A;
    s16 f1E4C;
    s16 f1E4E;
    s32 f1E50;
    s32 f1E54;
    u8 pad1E58[0x25C4 - 0x1E58];
    f32 f25C4;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 f25CC;
    s32 f25D0;
    u8 pad25D4[0x25D8 - 0x25D4];
    s32 f25D8;
    u8 pad25DC[0x2D44 - 0x25DC];
    s32 f2D44;
    u8 pad2D48[0x2E08 - 0x2D48];
    f32 f2E08;
    u8 pad2E0C[0x2EF0 - 0x2E0C];
    Moby *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Pad *f2F00;
} Hero;

extern f32 D_0021DE74;
extern f32 D_0021DE7C;
extern f32 D_0021DE80;
extern s32 D_0021DE40;
extern s32 D_L01_002238D0;
extern s32 D_L01_002238D8;
extern s32 D_00222010[2];
extern f32 D_003D4238[];
extern s32 func_00439288(s32, void *);
extern f32 func_00454140(f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454370(f32, f32);
extern s32 func_00453CE8(s32 *);
extern s32 func_00453D20(s16 *);
extern Sound *func_004546C8(s16);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern f32 func_00476678(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void func_004936E0(vu0_q *, vu0_q *, f32, f32, s32);
extern void func_004E2A48(s32);
extern void func_004E9380(s32, s32, s32, f32, f32, f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern f32 func_005147B8(Hero *, f32 *, s32);
extern void func_00515078(Hero *, s32, s32, s32);
extern void func_005153A0(Hero *, s32, s32, s32);
extern void func_0051C2E8(Hero *, s32, f32);
extern void func_0051CCC0(Hero *, s32, f32, f32, f32);
extern void func_0051D040(Hero *, f32, f32);
extern void func_0051D3D8(Hero *, s32);
extern void func_00520ED8(Hero *, s32, Moby *, s32);

static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

static __inline__ void add_to(vu0_q *v, vu0_q delta) {
    *v = vu0_add_xyz(*v, delta);
}

static __inline__ void raise(vu0_q *v, f32 height) {
    *v = vu0_add_z(*v, vu0_float_x(height));
}

static __inline__ f32 clamped(f32 value, f32 low, f32 high) {
    value = smaller(value, high);
    value = larger(value, low);
    return value;
}

/* The dive of the hero: bubbles and sounds, pitch and speed from the stick and the buttons, the wake behind him, and
   the bend of his joints. points[2] and points[3] are never used; the frame has room for them. */
void func_005307F8(Hero *hero) {
    f32 pitch, turn, wanted, share, before, bend, bank;
    Pad *pad;
    vu0_q saved[2];
    vu0_q points[4];
    Vector speed;

    if (hero->f25CC == 0x34) {
        func_00520ED8(hero, 5, hero->f2EF0, 15);
        func_00439288(22, hero->f2F00);
    } else {
        Moby *moby = hero->f2EF0;
        Sound *sound = func_004546C8(hero->f2D44);

        if (sound != 0 && moby == sound->f1C && sound->f10 != 0) {
            func_004E2A48(hero->f2D44);
            hero->f2D44 = -1;
        }
    }
    if (hero->f1E4A != 0) {
        s32 count;

        func_00453D20(&hero->f1E4A);
        count = hero->f1E4A >> 2;
        func_00515078(hero, count > 8 ? 8 : count, 0, 0);
    }
    if (hero->f25CC == 0x32 && hero->f64C == 0 && hero->f658 > 0.0f && hero->f658 < 10.0f) {
        func_00515078(hero, 4, 1, 0);
    }
    if (hero->f25CC == 0x33 && hero->f25D8 == 0x34 && hero->f370 < 12) {
        func_00515078(hero, (17 - hero->f370) / 3 + 1, 1, 0);
    }
    if (hero->f25D0 == 1) {
        if (hero->f370 == 1) {
            func_005153A0(hero, 3, 16, 0);
            if (D_L01_002238D0 != 0) {
                func_004E9380(D_L01_002238D0, D_L01_002238D8, 0, vec_x(hero->fA0), vec_y(hero->fA0), 0.4f, -0.3f);
            }
            hero->f1E4A = 58;
        }
        hero->f1E20++;
        if (hero->f1E20 > 33) {
            hero->f25D0 = 0;
        }
    }
    {
        f32 slow = paced(D_0021DE74, 0.015f, hero->f25C4);
        f32 fast = paced(D_0021DE74, 0.2f, hero->f25C4);
        f32 most;

        pad = hero->f2F00;
        wanted = 0.0f;
        most = paced(D_0021DE7C, 0.6981317f, hero->f25C4);
        most += (paced(D_0021DE7C, 1.2217305f, hero->f25C4) - most) * larger(pad->f12C, pad->f128);
        if (((pad->f1A0 & 0x80) && !(pad->f1A0 & 0x40)) || hero->f25D0 == 1) {
            wanted = pad->f12C * 1.5f;
            wanted = smaller(wanted, 1.0f);
            wanted = larger(wanted, 0.2f);
            if (pad->f1DC != 0x79) {
                f32 period = 17.0f;

                hero->f1E40 = 0;
                hero->f1E42 += hero->f25C4;
                wanted = hero->f1E42 * 0.5f / period + 0.5f;
                wanted = smaller(wanted, 1.0f);
            }
            if (hero->f25D0 == 1) {
                wanted = larger(wanted, 0.35f);
            }
            wanted *= 1.3613569f;
        } else if (pad->f1A0 & 0x40) {
            wanted = pad->f128 * 1.5f;
            wanted = smaller(wanted, 1.0f);
            wanted = larger(wanted, 0.2f);
            if (pad->f1DC != 0x79) {
                f32 period = 17.0f;

                hero->f1E42 = 0;
                hero->f1E40 += hero->f25C4;
                wanted = hero->f1E40 * 0.5f / period + 0.5f;
                wanted = smaller(wanted, 1.0f);
            }
            wanted *= -1.3613569f;
        } else {
            hero->f1E40 = 0;
            hero->f1E42 = 0;
        }
        if (hero->f2F00->f1A0 & 0x40) {
            hero->f1E4E++;
            if (hero->f2F00->f128 > 0.75f) {
                hero->f1E4C++;
            } else {
                hero->f1E4C = 0;
            }
        } else {
            hero->f1E4E = 0;
            hero->f1E4C = 0;
        }
        if (hero->f2F00->f1A4 & 0x40) {
            if (D_0021DE40 - hero->f1E54 < 58) {
                hero->f1E50++;
            }
            hero->f1E54 = D_0021DE40;
        }
        if (hero->f1E4E > 58) {
            hero->f1E50 = 0;
        }
        if (hero->f2F00->f1A0 & 0x80) {
            hero->f1E50 = 0;
        }
        if (hero->f25CC == 0x33) {
            wanted = 0.0f;
        }
        before = hero->fB4;
        func_00476678(&hero->fB4, &hero->f1E28, wanted, slow, fast, most, 0);
    }
    turn = func_00454370(hero->fB4, before);
    func_0051C2E8(hero, 0, 1.0f);
    func_0051CCC0(hero, 0, paced(D_0021DE74, 0.007f, hero->f25C4), paced(D_0021DE74, 0.08f, hero->f25C4),
                  paced(D_0021DE7C, 5.2359877f, hero->f25C4));
    hero->f1E2C = hero->f17A4;
    func_00453CE8(&hero->f1E34);
    if (hero->f25D0 == 1) {
        hero->f1780 = paced(D_0021DE7C, 6.0f, hero->f25C4);
    } else if (hero->f25CC == 0x34) {
        if (hero->f2F00->f1A0 & 0xA) {
            hero->f1780 = paced(D_0021DE7C, 7.0f, hero->f25C4);
        } else {
            hero->f1780 = paced(D_0021DE7C, 7.0f, hero->f25C4) * 0.4f;
        }
    } else {
        hero->f1780 = paced(D_0021DE7C, 3.0f, hero->f25C4);
    }
    share = hero->f2E08;
    if ((hero->f2F00->f1A0 & 0xC0) || hero->f25D0 == 1) {
        share = larger(share, 1.0f);
    }
    if (hero->f2E08 > 0.15f) {
        if (hero->f25CC == 0x34) {
            share = larger(share, 0.4f);
        } else {
            share = larger(share, 0.35f);
        }
    }
    if (hero->f25CC != 0x34 || !(hero->f2F00->f1A0 & 0xA)) {
        hero->f1780 *= share;
    }
    if (func_00453CE8(&hero->f1E30)) {
        vu0_q way, xy, zw;

        func_0046D258(hero->f2EF0, 4, &points[0]);
        xy = vu0_pair_const_q(0x3ECCCCCD, 0);
        zw = vu0_pair_const_q(0, 0);
        way = vu0_join(xy, zw);
        way = vu0_turn_self(way, hero->f2EF0->rows);
        points[0] = vu0_add_xyz(points[0], way);
        points[1] = hero->f150;
        add_to(&points[1], vu0_resize_in(way, paced(D_0021DE7C, 1.5f, hero->f25C4), saved));
        raise(&points[1], paced(D_0021DE7C, 2.0f, hero->f25C4));
        func_004936E0(&points[0], &points[1], 25200.0f, -1.0f, 0x88A0A0A0);
        if ((f32)func_00472E40(100) < 40.0f) {
            hero->f1E30 = func_00472E70(3, 9);
        } else {
            hero->f1E30 = func_00472E70(33, 75);
        }
    }
    if (hero->f25CC == 0x34) {
        func_00453D20(&hero->f1E38);
    }
    if (hero->f25CC == 0x34) {
        func_0051D040(hero, paced(D_0021DE80, 13.0f, hero->f25C4), paced(D_0021DE80, 8.0f, hero->f25C4));
    } else {
        func_0051D040(hero, paced(D_0021DE80, 7.0f, hero->f25C4), paced(D_0021DE80, 4.0f, hero->f25C4));
    }
    pitch = func_00454328(-hero->fB4, 0.0f);
    if (hero->f25CC == 0x34) {
        hero->f130 = func_004FF8C0(D_00222010, hero->f1784, hero->fB8, pitch);
    } else if (hero->f25CC == 0x32) {
        f32 speed = hero->f1784 * func_005147B8(hero, D_003D4238, 30) * 5.0f;

        if (hero->f25D8 == 0x34 && hero->f370 < 12) {
            speed = larger(speed, paced(D_0021DE7C, 4.5f, hero->f25C4));
        }
        hero->f130 = func_004FF8C0(D_00222010, speed, hero->fB8, pitch);
    } else if (hero->f25CC == 0x33) {
        vu0_q squares, sum, root;

        squares = vu0_square(hero->f1A0);
        saved[0] = sum = vu0_sum_xyz(squares, vu0_ones());
        saved[1] = root = vu0_root_into(sum, squares);
        vu0_store_x(&speed.f[0], root);
        if (hero->f25D8 == 0x34) {
            func_00476080(&speed.f[0], 0.0f, paced(D_0021DE80, 8.0f, hero->f25C4));
        } else {
            func_00476080(&speed.f[0], 0.0f, paced(D_0021DE80, 4.0f, hero->f25C4));
        }
        hero->f1A0 = vu0_resize_copy_in(hero->f1A0, speed.f[0], saved);
        hero->f130 = hero->f1A0;
    }
    func_0051D3D8(hero, 0);
    bend = hero->f1E2C * func_00454140(pitch) * -7.0f;
    func_00476678(&hero->fB0, &hero->f1E24, bend, 0.007f, 0.17f, paced(D_0021DE7C, 1.2217305f, hero->f25C4), 0);
    bank = clamped(turn * 47.0f, -0.87266463f, 0.87266463f);
    hero->f930[0].speed = 0.009f;
    hero->f930[0].rate = 0.22f;
    hero->f930[1].speed = 0.04f;
    hero->f930[1].rate = 0.2f;
    hero->f930[2].speed = 0.02f;
    hero->f930[2].rate = 0.2f;
    hero->f930[0].z = bend * 1.5f;
    hero->f930[0].x = bend * 1.4f;
    hero->f930[0].y = bank;
    hero->f930[3].speed = 0.03f;
    hero->f930[3].rate = 0.22f;
    hero->f930[3].y = turn * 40.0f;
    hero->f930[3].z = bend * 1.1f;
    hero->f930[4].speed = 0.03f;
    hero->f930[4].rate = 0.22f;
    hero->f930[4].y = turn * 40.0f;
    hero->f930[4].z = bend * 1.1f;
}
