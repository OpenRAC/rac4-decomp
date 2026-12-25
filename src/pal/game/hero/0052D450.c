/* cflags: -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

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

extern Rate D_0021DE74;
extern Rate seconds_per_frame;
extern Rate seconds_per_frame_squared;

extern s32 func_00490330(s32, s32, s32, Pad *);
extern f32 pad_stick_angle_back(s32, Pad *);
extern f32 angle_distance(f32, f32);
extern void func_00514C58(Hero *, s32, s32);
extern void func_00514B88(Hero *, s32, s32);
extern void func_00514E68(Hero *, s32, s32);
extern void hero_spawn_particle_burst(Hero *, s32, s32, s32);
extern s32 func_005167E8(Hero *);
extern void func_0051C158(Hero *);
extern void func_0051C7E8(Hero *);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_turn_by_stick(Hero *);
extern void hero_approach_speed(Hero *, f32, f32);
extern void hero_set_velocity_from_speed(Hero *, f32);
extern void func_0051D170(Hero *, const vu0_q *);
extern void func_0051D1D8(Hero *);
extern void hero_block_steep_ground(Hero *, s32);
extern f32 hero_dot_facing(Hero *, vu0_q);
extern void func_00520170(Hero *);
extern s32 func_00521880(Hero *, f32, f32, f32);
extern void func_005253B8(Hero *, vu0_q *, vu0_q *, f32);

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
      ((hero)->f1AE0 == 1 && func_00490330(0x28, 2, 0, (hero)->f2F00) && func_005167E8(hero) != 1 &&       \
       func_005167E8(hero) != 0xF)) &&                                                                     \
     (hero)->f25CC != 0x10)

/* State of the hero while he walks: makes water splashes, notices a sharp turn, turns and speeds him up by the
 * stick and the camera mode, and moves him. */
void func_0052D450(Hero *hero) {
    s32 wet = 0;
    f32 scale;
    f32 accel;
    f32 decel;
    f32 turn;

    if (hero->f434 != 0 && hero->f2E14 < 0.25f) {
        wet = 1;
    }
    if (hero->f2661 != 0 || wet) {
        if (seconds_per_frame.value * hero->f25C4 < hero->f1B4) {
            func_00514C58(hero, 0, 2);
        }
        if (paced(seconds_per_frame.value, 0.5f, hero->f25C4) < hero->f1B4) {
            func_00514B88(hero, 0x28, 5);
            func_00514E68(hero, 2, 4);
        }
        hero_spawn_particle_burst(hero, 5, 2, 0);
    }
    if (!STRAFES(hero)) {
        f32 angle;

        if (hero->f1B4 < paced(seconds_per_frame.value, 1.7f, hero->f25C4)) {
            hero->f1C8C = 1;
            if (fabs_asm(hero->f17A8) > 2.0943952f && hero->f2E08 == 1.0f) {
                hero->f1C8F = 1;
            }
        }
        angle = pad_stick_angle_back(1, hero->f2F00);
        if (angle_distance(angle, pad_stick_angle_back(7, hero->f2F00)) > 1.9198622f &&
            fabs_asm(hero->f17A8) > 1.2217305f && hero->f2E08 == 1.0f) {
            hero->f1C8F = 1;
            hero->f1C8C = 1;
        }
        if (fabs_asm(hero->f17A8) < 0.08726646f) {
            hero->f1C8C = 0;
        }
    }
    if (hero->f3B4 < 2 && fabs_asm(hero->f17A8) > 1.5707964f && hero->f5F6 != 0) {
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

        func_0051C7E8(hero);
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
        hero->f1780 += hero_dot_facing(hero, hero->f1E60);
        hero->f1780 = at_least(hero->f1780, paced(seconds_per_frame.value, 0.7f, hero->f25C4));
        qzero(&hero->f1E60);
    }
    scale = 1.0f;
    if (STRAFES(hero)) {
        func_0051C158(hero);
    } else {
        hero->f5F8 = hero->fB8;
        hero->f5E0 = hero->f20;
        if (hero->f25D0 == 1 && hero->f1C8F == 0 && hero->f2658 == 0) {
            hero_turn_to_heading(hero, 0, paced(D_0021DE74.value, 0.037f, hero->f25C4),
                          paced(D_0021DE74.value, 0.13f, hero->f25C4),
                          paced(seconds_per_frame.value, 12.217304f, hero->f25C4));
        } else {
            f32 away = fabs_asm(hero->f17A8);

            if (hero->f2E08 < 0.9f || (hero->f2658 != 0 && hero->f1C8F == 0)) {
                if (away > 0.7853982f) {
                    scale = 0.0f;
                }
            }
            hero_turn_by_stick(hero);
        }
    }
    func_00520170(hero);
    if (hero->f1C8F != 0) {
        f32 limit = paced(seconds_per_frame.value, 7.25f, hero->f25C4) -
                    part_of(paced(seconds_per_frame.value, 5.5f, hero->f25C4) * fabs_asm(hero->f17A8), 3.1415927f);

        limit = at_least(limit, 0.0f);
        hero->f1780 = at_most(hero->f1780, limit);
    }
    accel = paced(seconds_per_frame_squared.value, 37.0f, hero->f25C4) * scale;
    decel = paced(seconds_per_frame_squared.value, 30.0f, hero->f25C4);
    if (hero->f1C8F != 0) {
        f32 part = 2.6179938f - hero->f17A8;

        part = at_most(part, 1.0f);
        part = at_least(part, 0.2f);
        hero->f1780 *= part;
        decel = paced(seconds_per_frame_squared.value, 17.0f, hero->f25C4);
    }
    turn = fabs_asm(hero->f17A8);
    if (hero->f2E08 < 0.75f && turn > 0.61086524f) {
        f32 part = 1.0f - turn * 0.4f;

        part = at_least(part, 0.0f);
        hero->f1780 *= part;
    }
    hero_approach_speed(hero, accel, decel);
    if (hero->f1C8C != 0 || STRAFES(hero)) {
        if (hero->f2659 == 0) {
            hero_set_velocity_from_speed(hero, STRAFES(hero) ? hero->f5F8 : hero->f17A0);
        } else if (STRAFES(hero)) {
            func_0051D170(hero, &hero->f5E0);
        } else {
            func_0051D170(hero, &hero->f1790);
        }
    } else {
        hero_set_velocity_from_speed(hero, 99999.0f);
    }
    hero_block_steep_ground(hero, 0);
    if (hero->f3D0 != 0) {
        func_00521880(hero, 5.0f, 0.2f, 0.35f);
    }
    if (hero->f2FE != 0) {
        func_005253B8(hero, &hero->f130, &hero->f170, paced(seconds_per_frame_squared.value, 25.0f, hero->f25C4));
        func_0051D1D8(hero);
    } else {
        func_005253B8(hero, &hero->f130, &hero->f130, paced(seconds_per_frame_squared.value, 54.0f, hero->f25C4));
    }
}
