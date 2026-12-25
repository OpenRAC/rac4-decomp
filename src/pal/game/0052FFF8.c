/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 kind;
    u8 pad08[0x20 - 0x8];
    s32 f20;
    u8 pad24[0x2C - 0x24];
} Attack;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad00[0x54];
    u8 f54;
} Info;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    u8 pad00B0[0xB8 - 0xB0];
    f32 fB8;
    u8 pad00BC[0x130 - 0xBC];
    vu0_q f130[4];
    vu0_q f170;
    u8 pad0180[0x2FE - 0x180];
    s16 f2FE;
    u8 pad0300[0x370 - 0x300];
    s32 f370;
    u8 pad0374[0x640 - 0x374];
    f32 f640;
    u8 pad0644[0x64C - 0x644];
    s32 f64C;
    u8 pad0650[0x658 - 0x650];
    f32 f658;
    u8 pad065C[0x1780 - 0x65C];
    f32 f1780;
    u8 pad1784[0x1790 - 0x1784];
    vu0_q f1790;
    f32 f17A0;
    u8 pad17A4[0x1810 - 0x17A4];
    vu0_q f1810;
    u8 pad1820[0x1834 - 0x1820];
    Target *target;
    s32 f1838;
    f32 f183C;
    u8 pad1840[0x1844 - 0x1840];
    f32 f1844;
    u8 pad1848[0x184C - 0x1848];
    s16 f184C;
    u8 pad184E[0x2309 - 0x184E];
    u8 f2309;
    u8 pad230A[0x25C4 - 0x230A];
    f32 f25C4;
    u8 pad25C8[0x2659 - 0x25C8];
    u8 f2659;
    u8 pad265A[0x26E4 - 0x265A];
    s32 f26E4;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Info *f2EF0;
} Hero;

typedef struct {
    f32 value;
} Rate;

extern Attack D_003D3A68[];
extern Rate D_0021DE74;
extern Rate D_0021DE7C;
extern Rate D_0021DE80;
extern s32 D_0021EE54;
extern s32 D_0021EEA8;
extern f32 func_00454370(f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern void func_0051CCC0(Hero *, s32, f32, f32, f32);
extern void func_0051D040(Hero *, f32, f32);
extern void func_0051D090(Hero *, f32);
extern void func_0051D170(Hero *, const vu0_q *);
extern void func_0051FFF8(Hero *, f32, f32, f32);
extern f32 func_00520DF8(Hero *, const vu0_q *, s32);
extern void func_00521880(Hero *, f32, f32, f32);
extern void func_005253B8(Hero *, vu0_q *, vu0_q *, f32);
extern s32 func_0054BCF0(s32, s32, s32);

static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

static __inline__ f32 ratio(f32 value, f32 divisor) {
    return value / divisor;
}

static __inline__ f32 distance_xy(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, *b))), saved));
}

static __inline__ f32 distance_xyz(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(*a, *b)), vu0_ones(), acc), saved));
}

/* An attack step of the hero: lunges at the target at a speed that depends on the distance and on the attack's row in
   the table, turns to the target or the stick, and moves. */
void func_0052FFF8(Hero *hero) {
    Attack *attack;
    f32 distance, off, scale, reach, range, high, angle, size, speed, factor;
    s32 turn, bonus;

    attack = &D_003D3A68[hero->f184C];
    hero->f1780 = 0.0f;
    if (hero->target != 0 && hero->f370 < 3) {
        distance = distance_xy(&hero->target->position, &hero->position);
        if (D_0021EEA8 != 0) {
            distance = distance_xyz(&hero->target->position, &hero->position);
        }
        distance = distance - 0.5f;
        distance = distance > 0.0f ? distance : 0.0f;
        if (attack->kind == 0) {
            reach = 0.75f;
            range = 0.8f;
            high = 4.0f;
        } else if (attack->kind == 1) {
            reach = 0.6f;
            range = 1.7f;
            high = 4.0f;
        } else {
            reach = 1.3f;
            range = 1.7f;
            high = 1.9f;
        }
        off = distance - reach;
        if (fabs_asm(off) < range + 4.5f) {
            scale = ratio(off, 0.9f);
            scale = high < scale ? high : scale;
            if (1.0f < scale) {
                hero->f1844 = scale;
            }
        }
    }
    switch (attack->kind) {
    case 0:
        if (hero->f658 < 18.0f) {
            hero->f1780 = paced(D_0021DE7C.value, 4.4f, hero->f25C4) * hero->f1844;
        }
        break;
    case 1:
        if (hero->f64C != 0 || hero->f658 < 9.0f) {
            if (8.0f < hero->f658) {
                hero->f1780 = paced(D_0021DE7C.value, 3.0f, hero->f25C4) * hero->f1844;
            } else if (7.0f < hero->f658) {
                hero->f1780 = paced(D_0021DE7C.value, 4.5f, hero->f25C4) * hero->f1844;
            } else {
                hero->f1780 = paced(D_0021DE7C.value, 5.7f, hero->f25C4) * hero->f1844;
            }
        }
        break;
    case 3:
        if (hero->f64C != 0 || hero->f658 < 12.0f) {
            hero->f1780 = paced(D_0021DE7C.value, 3.7f, hero->f25C4) * hero->f1844;
        }
        break;
    }
    speed = 1.0f;
    if (hero->f2EF0->f54 == 0x30 && 9.0f <= hero->f658 && hero->f658 <= 15.0f) {
        speed = 0.7f;
    }
    bonus = func_0054BCF0(hero->f26E4, 15, 1);
    if (bonus != 0) {
        factor = (f32)bonus * 0.05f;
        factor += 1.0f;
        speed *= factor;
    }
    func_00476080(&hero->f640, speed, 0.25f);
    if (hero->f1838 != 0 || hero->target != 0) {
        if (hero->f2659 != 0) {
            angle = func_00520DF8(hero, &hero->f1810, 0);
        } else {
            angle = func_00454370(hero->f183C, hero->fB8);
        }
        size = fabs_asm(angle);
        if (attack->kind == 1 && 0.0f < angle) {
            hero->f640 = 1.0f / (size + 1.0f);
        }
        hero->f17A0 = hero->f183C;
        hero->f1790 = hero->f1810;
        func_0051CCC0(hero, 0, paced(D_0021DE74.value, 0.05f, hero->f25C4), paced(D_0021DE74.value, 0.2f, hero->f25C4),
                      paced(D_0021DE7C.value, 16.929693f, hero->f25C4));
    } else {
        turn = 1;
        if ((attack->kind == 1 && hero->f64C == 0 && 7.0f < hero->f658) || (attack->kind == 2 && D_0021EE54 == 1)) {
            turn = 0;
        }
        if (turn) {
            func_0051FFF8(hero, 7.5f, 1.134464f, 0.9599311f);
        }
    }
    func_0051D040(hero, paced(D_0021DE80.value, 37.0f, hero->f25C4), paced(D_0021DE80.value, 28.0f, hero->f25C4));
    if (hero->f1838 != 0) {
        if (hero->f2659 != 0) {
            func_0051D170(hero, &hero->f1810);
        } else {
            func_0051D090(hero, hero->f183C);
        }
    } else {
        func_0051D090(hero, 99999.0f);
    }
    if (hero->f2FE != 0) {
        func_005253B8(hero, hero->f130, &hero->f170, paced(D_0021DE80.value, 25.0f, hero->f25C4));
    } else {
        func_005253B8(hero, hero->f130, hero->f130, paced(D_0021DE80.value, 54.0f, hero->f25C4));
    }
    func_00521880(hero, 3.7f, 0.0f, 0.35f);
}
