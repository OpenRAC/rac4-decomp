/* cflags: -ffast-math -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

typedef union Vec {
    vu0_q q;
    f32 f[4];
} Vec;
typedef struct Hero Hero;
typedef struct Object {
    char _p0[0x20];
    u8 f20;
    char _p21[0x8B];
    struct Object **fAC;
    char _pB0[0xC];
    s16 fBC;
} Object;
typedef struct Pad {
    char _p0[0x1D4];
    s32 f1D4;
} Pad;
struct Hero {
    char _p0[0x20];
    vu0_q f20[4];
    char _p60[0x40];
    Vec fA0;
    char _pB0[0x80];
    Vec f130;
    char _p140[0x10];
    vu0_q f150;
    char _p160[0x168];
    f32 f2C8;
    char _p2CC[0x2E];
    s16 f2FA;
    char _p2FC[0x74];
    s32 f370;
    char _p374[0xBE];
    u8 f432;
    char _p433[0x1C1];
    s16 f5F4;
    char _p5F6[2];
    f32 f5F8;
    char _p5FC[0x5C];
    f32 f658;
    char _p65C[0x1124];
    f32 f1780;
    f32 f1784;
    char _p1788[0x358];
    s32 f1AE0;
    char _p1AE4[0x1C0];
    s32 f1CA4;
    char _p1CA8[0x20];
    f32 f1CC8;
    char _p1CCC[4];
    vu0_q f1CD0;
    char _p1CE0[0x20];
    f32 f1D00;
    char _p1D04[8];
    u8 f1D0C;
    u8 f1D0D;
    u8 f1D0E;
    char _p1D0F[5];
    f32 f1D14;
    char _p1D18[4];
    s16 f1D1C;
    char _p1D1E[0x52];
    f32 f1D70;
    f32 f1D74;
    char _p1D78[0x18];
    f32 f1D90;
    s16 f1D94;
    char _p1D96[2];
    s16 f1D98;
    char _p1D9A[0x296];
    s32 f2030;
    char _p2034[0x2BC];
    Object *f22F0;
    char _p22F4[0x24];
    s32 f2318;
    char _p231C[0x2A8];
    f32 f25C4;
    char _p25C8[4];
    s32 f25CC;
    char _p25D0[0x9D];
    u8 f266D;
    char _p266E[0x79A];
    f32 f2E08;
    char _p2E0C[0xE4];
    Object *f2EF0;
    char _p2EF4[0xC];
    Pad *f2F00;
};

extern f32 D_0021DE74;
extern f32 D_0021DE7C;
extern f32 D_0021DE80;
extern s32 D_0021EE54;
extern s32 D_L01_002238D0;
extern s32 D_L01_002238D8;
extern Object *D_L01_00247900[];
extern Hero *D_003367B8[];

extern void func_00415F40(Object *, Hero *, s32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, Object *, s32);
extern s32 func_00444060(vu0_q *, f32, s32, Object *, s32);
extern void func_00474E58(Object *, Object *, s32, vu0_q, vu0_q, f32);
extern s32 func_00478000(Object *);
extern void func_00479BB8(s32 *, s32);
extern s32 func_00490330(s32, s32, s32, Pad *);
extern void func_004E9380(s32, s32, s32, f32, f32, f32, f32);
extern void func_00515078(Hero *, s32, s32, s32);
extern void func_005153A0(Hero *, s32, s32, s32);
extern void func_00515640(Hero *);
extern s32 func_005167E8(Hero *);
extern void func_0051C2E8(Hero *, s32, f32);
extern void func_0051CCC0(Hero *, s32, f32, f32, f32);
extern void func_0051D040(Hero *, f32, f32);
extern void func_0051D090(Hero *, f32);
extern void func_0051ED78(Hero *);
extern void func_0051F378(Hero *);
extern void func_00520170(Hero *);
extern void func_00520D40(Hero *, f32);
extern void func_00525638(Hero *, vu0_q *, vu0_q *, f32);
extern void func_00525878(Hero *, vu0_q *, vu0_q *, f32);
extern f32 func_00525D80(Hero *, vu0_q *);

static inline s32 lower(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

static inline f32 paced(f32 rate, f32 amount, f32 time) {
    return rate * amount * time;
}

static inline vu0_q four(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

static inline f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static inline vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];
    r[0] = vu0_turn4(v, m);
    return r[0];
}

static inline Hero *hero_at(s32 index) {
    return *(Hero **)((index << 2) + (s32)D_003367B8);
}

// Updates the hero while he is in the air: speed and gravity, objects he jumps onto, steering, ledges, sounds and the landing.
void func_0052DDB8(Hero *hero) {
    s32 touched;
    f32 height;
    s32 i;

    if (hero->f1D98 != 0 && hero->f432 != 0) {
        hero->f1780 = hero->f1784;
    } else if (hero->f25CC == 0x67) {
        hero->f1780 = hero->f1784;
        if (hero->f1D0C != 0) {
            f32 most = paced(D_0021DE7C, 7.25f, hero->f25C4);
            hero->f1780 = most < hero->f1784 ? most : hero->f1784;
        }
    } else {
        if (hero->f1D0C != 0) {
            func_0051C2E8(hero, 0, paced(D_0021DE7C, 7.25f, hero->f25C4));
        }
        func_0051C2E8(hero, 0, hero->f1D14);
    }
    if (D_0021EE54 == 0 && vu0_lane_z(hero->f130.q) <= 0.0f) {
        s32 count = func_00444060(&hero->fA0.q, 0.05f, 1, hero->f2EF0, 0);
        s32 k;

        for (k = 0; k < count; k++) {
            Object *object = D_L01_00247900[k];
            s32 free = 1;
            Hero *other;
            s32 j;

            if (object != 0 && object->f20 != 0xFE && object->f20 != 0xFD && object->fBC == 0x1099) {
                for (j = 0, other = hero_at(0); j < 10; other = hero_at(++j)) {
                    if (other != 0 && other->f22F0 != 0 && other->f22F0->f20 != 0xFE && other->f22F0->f20 != 0xFD &&
                        other->f2318 == 6 && other->f22F0->fAC != 0 && *other->f22F0->fAC == object) {
                        free = 0;
                        break;
                    }
                }
                if (free) {
                    func_00415F40(object, hero, 0);
                }
            }
        }
    }
    if (hero->f25CC == 0x12) {
        if (hero->f370 == 0x11) {
            func_005153A0(hero, 3, 0x10, 1);
            if (D_L01_002238D0 != 0) {
                func_004E9380(D_L01_002238D0, D_L01_002238D8, 0, vec_x(hero->fA0.q), vec_y(hero->fA0.q), 0.4f, 0.35f);
            }
        }
        if (hero->f658 >= 4.0f && hero->f658 <= 7.0f) {
            func_00515078(hero, 7, 0, 0);
        }
    }
    if (hero->f370 == hero->f1D1C) {
        hero->f1CD0 = hero->fA0.q;
    }
    if (hero->f1D0C != 0 ||
        (hero->f370 < hero->f1D1C && hero->f25CC != 0xB && hero->f25CC != 0x10 && hero->f25CC != 0xC &&
         hero->f25CC != 0x11 && hero->f25CC != 0x1B)) {
        f32 speed;
        f32 time;

        func_0051CCC0(hero, 0, paced(D_0021DE74, 0.015f, hero->f25C4), paced(D_0021DE74, 0.2f, hero->f25C4),
                      paced(D_0021DE7C, 15.009831f, hero->f25C4));
        speed = hero->f1784;
        if (hero->f1D0C >= 2) {
            hero->f1784 = speed * 0.4f;
        }
        if ((hero->f5F4 != 0 || (hero->f1AE0 == 1 && func_00490330(0x28, 2, 0, hero->f2F00) &&
                                 func_005167E8(hero) != 1 && func_005167E8(hero) != 0xF)) &&
            hero->f25CC != 0x10) {
            func_0051D090(hero, hero->f5F8);
        } else {
            func_0051D090(hero, 99999.0f);
        }
        hero->f1784 = speed;
        if (hero->f1D0C != 1) {
            func_0051D040(hero, hero->f1D70, hero->f1D74);
        }
        if (hero->f1D0C != 0 && hero->f2F00->f1D4 != 0 && hero->f2FA != 0) {
            hero->f1784 = 0.0f;
        }
        if (hero->f1D0C != 0) {
            func_00520D40(hero, hero->f1D74);
        }
        time = hero->f25C4;
        if (hero->f25CC == 9 && hero->f370 < hero->f1D1C + 3) {
            func_00525638(hero, &hero->f130.q, &hero->f130.q, paced(D_0021DE80, 16.0f, time) * hero->f370);
        }
        if (hero->f25CC == 0xA && hero->f370 < 0x1C) {
            func_00525638(hero, &hero->f130.q, &hero->f130.q, paced(D_0021DE80, 53.0f, hero->f25C4) * hero->f370);
        }
        if (hero->f370 < 8 && hero->f2E08 > 0.2f) {
            vu0_q from, to;

            from = hero->fA0.q;
            func_00525878(hero, &from, &from, 0.5f);
            func_00525638(hero, &to, &from, 0.95f);
            if (func_004416B0(&from, &to, 4, hero->f2EF0, 0)) {
                hero->f1D94 = 1;
            }
        }
    } else {
        func_0051F378(hero);
        if (hero->f25CC == 0x12) {
            f32 speed = length_xy(hero->f130.q);
            f32 most = paced(D_0021DE7C, 3.7f, hero->f25C4);

            hero->f130.q = vu0_resize_xy(&hero->f130.q, most < speed ? most : speed);
        }
    }
    if (hero->f2C8 > hero->f1D00) {
        f32 next = hero->f1D00 + paced(D_0021DE7C, 6.0f, hero->f25C4);
        hero->f1D00 = hero->f2C8 < next ? hero->f2C8 : next;
    }
    height = vu0_lane_z(hero->fA0.q);
    if (lower(height, hero->f1D00)) {
        hero->f1D00 = height;
    }
    if (hero->f370 > hero->f1D1C && func_00525D80(hero, &hero->f130.q) < 0.001f &&
        (hero->f1D0D == 0 || hero->f1CA4 < hero->f370) && hero->f370 >= 0xF) {
        hero->f1D0E = 1;
        if (hero->f1CC8 != 0.0f) {
            hero->f1D90 = hero->f1CC8;
        }
    }
    func_00520170(hero);
    if ((hero->f266D == 0 || hero->f1AE0 != 2) && (hero->f25CC == 0x10 || hero->f25CC == 0xD)) {
        func_00479BB8(&hero->f2030, hero->f370 < 0xB ? 0 : 2);
    }
    if ((hero->f266D == 0 || hero->f1AE0 != 2) && hero->f25CC == 0x83) {
        func_00479BB8(&hero->f2030, hero->f370 < 0xC ? 0 : 2);
    }
    if (hero->f25CC == 0x10 && hero->f370 >= 8 && hero->f658 < 28.0f) {
        vu0_q point, push;

        point = four(vu0_pair_const_q(0x3F4CCCCD, 0), vu0_pair_const_q(0x3E99999A, 0));
        point = turned(point, hero->f20);
        point = vu0_add_xyz(point, hero->fA0.q);
        touched = func_00444060(&point, 0.9f, 0, hero->f2EF0, 0);
        if (touched != 0) {
            push = hero->f150;
            push = vu0_scale_xyz(push, vu0_const_x(0x40E00000));
            for (i = 0; i < touched; i++) {
                if (func_00478000(D_L01_00247900[i])) {
                    func_00474E58(D_L01_00247900[i], hero->f2EF0, 0x800, hero->fA0.q, push, 1.0f);
                }
            }
        }
    }
    if (hero->f25CC == 0x38 && hero->f1D0E == 0 && lower(paced(D_0021DE7C, 1.5f, hero->f25C4), vu0_lane_z(hero->f130.q))) {
        func_00515640(hero);
    }
    func_0051ED78(hero);
}
