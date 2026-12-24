/* cflags: -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct Pad Pad;

typedef struct {
    u8 pad000[0x20];
    vu0_q f20;
    u8 pad030[0x88];
    f32 fB8;
    u8 pad0BC[0x74];
    vu0_q f130;
    u8 pad140[0x30];
    vu0_q f170;
    u8 pad180[0x34];
    f32 f1B4;
    u8 pad1B8[0x146];
    s16 f2FE;
    u8 pad300[0xB4];
    s32 f3B4;
    u8 pad3B8[0x18];
    s16 f3D0;
    u8 pad3D2[0x62];
    u8 f434;
    u8 pad435[0x1AB];
    vu0_q f5E0;
    u8 pad5F0[4];
    s16 f5F4;
    u8 f5F6;
    u8 pad5F7;
    f32 f5F8;
    u8 pad5FC[0x1184];
    f32 f1780;
    u8 pad1784[0xC];
    vu0_q f1790;
    f32 f17A0;
    u8 pad17A4[4];
    f32 f17A8;
    u8 pad17AC[0x334];
    s32 f1AE0;
    u8 pad1AE4[0x18C];
    vu0_q f1C70;
    u8 pad1C80[8];
    f32 f1C88;
    u8 f1C8C;
    u8 pad1C8D[2];
    u8 f1C8F;
    s32 f1C90;
    u8 pad1C94[0x1CC];
    vu0_q f1E60;
    f32 f1E70;
    u8 pad1E74[0x4A0];
    s32 f2314;
    s32 f2318;
    u8 pad231C[0x2A8];
    f32 f25C4;
    u8 pad25C8[4];
    s32 f25CC;
    s32 f25D0;
    u8 pad25D4[0x84];
    u8 f2658;
    u8 f2659;
    u8 pad265A[7];
    u8 f2661;
    u8 pad2662[0x7A6];
    f32 f2E08;
    u8 pad2E0C[8];
    f32 f2E14;
    u8 pad2E18[0x20];
    f32 f2E38;
    u8 pad2E3C[0xC4];
    Pad *f2F00;
} Hero;

/* A rate per second. */
typedef struct {
    f32 value;
} Rate;

extern Rate D_0021DDEC;
extern Rate D_0021DDF4;
extern Rate D_0021DDF8;

extern s32 func_0048F878(s32, s32, s32, Pad *);
extern f32 func_0048F910(s32, Pad *);
extern f32 func_00453BF8(f32, f32);
extern void func_00513B88(Hero *, s32, s32);
extern void func_00513AB8(Hero *, s32, s32);
extern void func_00513D98(Hero *, s32, s32);
extern void func_00513FA8(Hero *, s32, s32, s32);
extern s32 func_00515718(Hero *);
extern void func_0051AFD8(Hero *);
extern void func_0051B668(Hero *);
extern void func_0051BB40(Hero *, s32, f32, f32, f32);
extern void func_0051BC70(Hero *);
extern void func_0051BEC0(Hero *, f32, f32);
extern void func_0051BF10(Hero *, f32);
extern void func_0051BFF0(Hero *, const vu0_q *);
extern void func_0051C058(Hero *);
extern void func_0051C258(Hero *, s32);
extern f32 func_0051D600(Hero *, vu0_q);
extern void func_0051EFB0(Hero *);
extern s32 func_005206C0(Hero *, f32, f32, f32);
extern void func_005241C0(Hero *, vu0_q *, vu0_q *, f32);

/* A rate per second as a step of this frame. */
static __inline__ f32 paced(f32 rate, f32 k, f32 dt) {
    return rate * k * dt;
}

/* The part of a turn that an angle is. */
static __inline__ f32 part_of(f32 angle, f32 whole) {
    return angle / whole;
}

/* The smaller of a value and its limit. */
static __inline__ f32 at_most(f32 value, f32 limit) {
    return value > limit ? limit : value;
}

/* The larger of a value and its limit. */
static __inline__ f32 at_least(f32 value, f32 limit) {
    return value < limit ? limit : value;
}

/* Whether the hero keeps facing one way while he moves: the strafe lock is on, or the strafe button is held in
 * the mode that allows it and no held item forbids it. */
#define STRAFES(hero)                                                                                      \
    (((hero)->f5F4 != 0 ||                                                                                 \
      ((hero)->f1AE0 == 1 && func_0048F878(0x28, 2, 0, (hero)->f2F00) && func_00515718(hero) != 1 &&       \
       func_00515718(hero) != 0xF)) &&                                                                     \
     (hero)->f25CC != 0x10)

/* State of the hero while he walks: makes water splashes, notices a sharp turn, turns and speeds him up by the
 * stick and the camera mode, and moves him. */
void func_0052C240(Hero *hero) {
    s32 wet = 0;
    f32 scale;
    f32 accel;
    f32 decel;
    f32 turn;

    if (hero->f434 != 0 && hero->f2E14 < 0.25f) {
        wet = 1;
    }
    if (hero->f2661 != 0 || wet) {
        if (D_0021DDF4.value * hero->f25C4 < hero->f1B4) {
            func_00513B88(hero, 0, 2);
        }
        if (paced(D_0021DDF4.value, 0.5f, hero->f25C4) < hero->f1B4) {
            func_00513AB8(hero, 0x28, 5);
            func_00513D98(hero, 2, 4);
        }
        func_00513FA8(hero, 5, 2, 0);
    }
    if (!STRAFES(hero)) {
        f32 angle;

        if (hero->f1B4 < paced(D_0021DDF4.value, 1.7f, hero->f25C4)) {
            hero->f1C8C = 1;
            if (fabs_asm(hero->f17A8) > 2.0943952f && hero->f2E08 == 1.0f) {
                hero->f1C8F = 1;
            }
        }
        angle = func_0048F910(1, hero->f2F00);
        if (func_00453BF8(angle, func_0048F910(7, hero->f2F00)) > 1.9198622f &&
            fabs_asm(hero->f17A8) > 1.2217305f && hero->f2E08 == 1.0f) {
            hero->f1C8F = 1;
            hero->f1C8C = 1;
        }
        if (fabs_asm(hero->f17A8) < 0.08726646f) {
            hero->f1C8C = 0;
        }
    }
    if (hero->f3B4 < 3 && fabs_asm(hero->f17A8) > 1.5707964f && hero->f5F6 != 0) {
        hero->f1C8F = 1;
        hero->f1C8C = 1;
    }
    if (hero->f1C8F != 0 && fabs_asm(hero->f17A8) < 0.06981317f) {
        hero->f1C8F = 0;
    }
    if (hero->f2E08 < 0.2f) {
        if (hero->f1C90 != 0) {
            hero->f1C8F = 1;
        }
        hero->f1790 = hero->f1C70;
        hero->f17A0 = hero->f1C88;
        hero->f1780 = 0.0f;
    } else {
        s32 item;

        func_0051B668(hero);
        item = -1;
        if (hero->f2314 == 2) {
            item = hero->f2318;
        }
        if (item == 1 && (hero->f2E38 == 1.0f || hero->f1C90 != 0) && hero->f2658 == 0) {
            hero->f1C70 = hero->f1790;
            hero->f1C88 = hero->f17A0;
            hero->f1C90 = 1;
        } else {
            hero->f1C70 = hero->f20;
            hero->f1C88 = hero->fB8;
        }
    }
    if (hero->f1E70 > 0.0f) {
        hero->f1780 += func_0051D600(hero, hero->f1E60);
        hero->f1780 = at_least(hero->f1780, paced(D_0021DDF4.value, 0.7f, hero->f25C4));
        qzero(&hero->f1E60);
    }
    scale = 1.0f;
    if (STRAFES(hero)) {
        func_0051AFD8(hero);
    } else {
        hero->f5F8 = hero->fB8;
        hero->f5E0 = hero->f20;
        if (hero->f25D0 == 1 && hero->f1C8F == 0 && hero->f2658 == 0) {
            func_0051BB40(hero, 0, paced(D_0021DDEC.value, 0.037f, hero->f25C4),
                          paced(D_0021DDEC.value, 0.13f, hero->f25C4),
                          paced(D_0021DDF4.value, 12.217304f, hero->f25C4));
        } else {
            f32 away = fabs_asm(hero->f17A8);

            if (hero->f2E08 < 0.9f || (hero->f2658 != 0 && hero->f1C8F == 0)) {
                if (away > 0.7853982f) {
                    scale = 0.0f;
                }
            }
            func_0051BC70(hero);
        }
    }
    func_0051EFB0(hero);
    if (hero->f1C8F != 0) {
        f32 limit = paced(D_0021DDF4.value, 7.25f, hero->f25C4) -
                    part_of(paced(D_0021DDF4.value, 5.5f, hero->f25C4) * fabs_asm(hero->f17A8), 3.1415927f);

        limit = at_least(limit, 0.0f);
        hero->f1780 = at_most(hero->f1780, limit);
    }
    accel = paced(D_0021DDF8.value, 37.0f, hero->f25C4) * scale;
    decel = paced(D_0021DDF8.value, 30.0f, hero->f25C4);
    if (hero->f1C8F != 0) {
        f32 part = 2.6179938f - hero->f17A8;

        part = at_most(part, 1.0f);
        part = at_least(part, 0.2f);
        hero->f1780 *= part;
        decel = paced(D_0021DDF8.value, 17.0f, hero->f25C4);
    }
    turn = fabs_asm(hero->f17A8);
    if (hero->f2E08 < 0.75f && turn > 0.61086524f) {
        f32 part = 1.0f - turn * 0.4f;

        part = at_least(part, 0.0f);
        hero->f1780 *= part;
    }
    func_0051BEC0(hero, accel, decel);
    if (hero->f1C8C != 0 || STRAFES(hero)) {
        if (hero->f2659 == 0) {
            func_0051BF10(hero, STRAFES(hero) ? hero->f5F8 : hero->f17A0);
        } else if (STRAFES(hero)) {
            func_0051BFF0(hero, &hero->f5E0);
        } else {
            func_0051BFF0(hero, &hero->f1790);
        }
    } else {
        func_0051BF10(hero, 99999.0f);
    }
    func_0051C258(hero, 0);
    if (hero->f3D0 != 0) {
        func_005206C0(hero, 5.0f, 0.2f, 0.35f);
    }
    if (hero->f2FE != 0) {
        func_005241C0(hero, &hero->f130, &hero->f170, paced(D_0021DDF8.value, 25.0f, hero->f25C4));
        func_0051C058(hero);
    } else {
        func_005241C0(hero, &hero->f130, &hero->f130, paced(D_0021DDF8.value, 54.0f, hero->f25C4));
    }
}
