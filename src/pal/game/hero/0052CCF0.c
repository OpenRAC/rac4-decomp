/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x38];
    void (*f38)(Hero *);
} Class;

typedef struct {
    u8 pad0[0x44];
    f32 f44;
    u8 pad48[0xC];
    u8 f54;
} Anim;

struct Hero {
    u8 pad0000[0x14];
    Class *f14;
    u8 pad0018[0x88];
    vu0_q fA0;
    u8 pad00B0[0x80];
    vu0_q f130;
    u8 pad0140[0x20];
    vu0_q f160;
    vu0_q f170;
    u8 pad0180[0x34];
    f32 f1B4;
    u8 pad01B8[0x4];
    f32 f1BC;
    u8 pad01C0[0xC0];
    vu0_q f280;
    u8 pad0290[0x3C];
    f32 f2CC;
    u8 pad02D0[0x1C];
    s32 f2EC;
    u8 pad02F0[0xE];
    s16 f2FE;
    u8 pad0300[0xBA];
    s16 f3BA;
    u8 pad03BC[0x7B];
    u8 f437;
    u8 pad0438[0x1BC];
    s16 f5F4;
    u8 pad05F6[0x4A];
    f32 f640;
    u8 pad0644[0x14];
    f32 f658;
    u8 pad065C[0x1124];
    s32 f1780;
    u8 pad1784[0xC];
    vu0_q f1790;
    f32 f17A0;
    f32 f17A4;
    u8 pad17A8[0x1C8];
    vu0_q f1970;
    u8 pad1980[0x30];
    f32 f19B0;
    u8 pad19B4[0x358];
    u8 f1D0C;
    u8 pad1D0D[0x8B7];
    f32 f25C4;
    u8 pad25C8[0x4];
    s32 f25CC;
    u8 pad25D0[0x8];
    s32 f25D8;
    u8 pad25DC[0x8];
    s32 f25E4;
    s32 f25E8;
    u8 pad25EC[0x6E];
    u8 f265A;
    u8 pad265B[0x6];
    u8 f2661;
    u8 f2662;
    u8 pad2663[0xA];
    u8 f266D;
    u8 pad266E[0x76];
    s32 f26E4;
    u8 pad26E8[0x600];
    f32 f2CE8;
    u8 pad2CEC[0x4];
    vu0_q f2CF0;
    u8 pad2D00[0x120];
    f32 f2E20;
    u8 pad2E24[0xC];
    f32 f2E30;
    u8 pad2E34[0x99];
    u8 f2ECD;
    u8 f2ECE;
    u8 pad2ECF[0x1];
    u8 f2ED0;
    u8 pad2ED1[0x1F];
    Anim *f2EF0;
    u8 pad2EF4[0x1C];
    s32 f2F10;
};

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[8];
} Options;

typedef struct {
    f32 value;
} Rate;

extern Options D_00171DB8;
extern Rate D_0021DE74, seconds_per_frame, seconds_per_frame_squared;
extern s32 D_00220C60;

extern s32 func_00513728(Hero *, s32);
extern void func_005146F8(Hero *, f32, f32, f32, f32);
extern void func_00514B88(Hero *, s32, s32);
extern void hero_read_stick_movement(Hero *, s32, f32);
extern void hero_turn_to_heading(Hero *, s32, f32, f32, f32);
extern void hero_approach_speed(Hero *, f32, f32);
extern void func_0051D1D8(Hero *);
extern void hero_block_steep_ground(Hero *, s32);
extern void func_00520D40(Hero *, f32);
extern s32 func_00521880(Hero *, f32, f32, f32);
extern s32 func_005237C8(Hero *);
extern void hero_set_anim(Hero *, s32, s32, s32, f32);
extern void func_005253B8(Hero *, vu0_q *, vu0_q *, f32);
extern s32 func_0054A308(s32, s32);

/* A rate per second as a step of this frame. */
static __inline__ f32 paced(f32 rate, f32 k, f32 dt) {
    return rate * k * dt;
}

/* A speed measured by a rate per second, as a step of this frame. The factor 5 / 6 (whole is 6) converts a 60 Hz step;
   whole is an argument because -ffast-math makes a multiplication of a constant divisor. */
static __inline__ f32 share_of(f32 speed, f32 whole, f32 rate, f32 k, f32 dt) { return speed * 5.0f / whole / (rate * k * dt); }

/* The smaller of a value and its limit. */
static __inline__ f32 at_most(f32 value, f32 limit) {
    return value > limit ? limit : value;
}

/* The larger of a value and its limit. */
static __inline__ f32 at_least(f32 value, f32 limit) {
    return value < limit ? limit : value;
}

/* Clears a vector. */
static __inline__ void clear(vu0_q *v) {
    qzero(v);
}

/* Says whether the hero stands still or is held by one of two flags. */
static __inline__ s32 is_held(Hero *hero) {
    return hero->f25CC == 1 || hero->f25CC == 0x1D || hero->f2ECE || hero->f2ED0;
}

/* State handler for standing: turns the hero to the stick, plays the turn or idle animation, brakes and moves him. */
void func_0052CCF0(Hero *hero) {
    f32 brake;
    u8 held;

    if ((hero->f25D8 == 0x76 || hero->f25D8 == 0x94) && hero->f25CC == 0x99) {
        hero->f14->f38(hero);
        return;
    }
    if (hero->f2661) {
        func_00514B88(hero, 0xF, 0x1E);
    }
    func_00521880(hero, 3.7f, 0.0f, 0.35f);
    if (D_00171DB8.fA8[hero->f2F10] || ((held = is_held(hero)) != 0 && (hero->f2662 || !hero->f266D))) {
        hero->f1790 = hero->f1970;
        hero->f17A0 = hero->f19B0;
    } else if (hero->f5F4) {
        hero->f1790 = hero->f2CF0;
        hero->f17A0 = hero->f2CE8;
    } else {
        hero_read_stick_movement(hero, 0, 1.0f);
    }
    if (hero->f25CC == 3 && func_005237C8(hero)) {
        return;
    }
    if (!hero->f2ECE && !hero->f3BA) {
        if (hero->f25CC == 4 || hero->f25CC == 1 || hero->f25CC == 0x1D || hero->f2ECD) {
            if (hero->f25CC == 4) {
                hero_turn_to_heading(hero, 0, paced(D_0021DE74.value, 0.002f, hero->f25C4),
                              paced(D_0021DE74.value, 0.07f, hero->f25C4),
                              paced(seconds_per_frame.value, 6.981317f, hero->f25C4));
            } else {
                hero_turn_to_heading(hero, 0, paced(D_0021DE74.value, 0.037f, hero->f25C4),
                              paced(D_0021DE74.value, 0.13f, hero->f25C4),
                              paced(seconds_per_frame.value, 12.217304f, hero->f25C4));
            }
            if (paced(seconds_per_frame.value, 0.34906584f, hero->f25C4) < fabs_asm(hero->f17A4)) {
                s32 sequence = 6;

                if (hero->f2EF0->f54 != sequence && hero->f658 >= 21.0f) {
                    s32 frames = 7;

                    if (hero->f2E20 == 1.0f) {
                        frames = 10;
                    }
                    if (hero->f25E4 == 0x22 || hero->f25D8 == 0x22) {
                        frames = 12;
                    }
                    if (hero->f25E4 == 0x85 || hero->f25D8 == 0x85) {
                        frames = 12;
                    }
                    if (hero->f25D8 == 0x13 || hero->f25D8 == 0x91) {
                        frames = 11;
                    }
                    if (hero->f25E4 == 6 || hero->f25E4 == 0x2C) {
                        frames = 15;
                    }
                    if (hero->f25E8 == 4 && hero->f1D0C >= 5) {
                        frames = 11;
                    }
                    if (sequence == 6) {
                        hero_set_anim(hero, sequence, D_00220C60, 0, frames);
                    } else {
                        hero_set_anim(hero, sequence, 0, 0, frames);
                    }
                    hero->f640 = at_most(at_least(share_of(fabs_asm(hero->f17A4), 6.0f, seconds_per_frame.value, 3.3161256f, hero->f25C4), 0.55f), 2.5f);
                }
            } else if (hero->f17A4 == 0.0f && !hero->f265A) {
                if (hero->f2EF0->f54 != func_00513728(hero, 0)) {
                    hero_set_anim(hero, func_00513728(hero, 0), 0, 0, 6.0f);
                }
            }
        }
    }
    hero->f1780 = 0;
    if (hero->f25CC == 3) {
        f32 left;

        brake = paced(seconds_per_frame_squared.value, 27.0f, hero->f25C4) * at_most(hero->f1BC + 1.0f, 1.0f);
        hero->f2E30 = brake;
        left = hero->f1B4 / brake;
        if (left > 4.0f && hero->f2EF0->f44 < 5.5f) {
            func_005146F8(hero, 13.0f, left, 0.5f, -1.0f);
            hero->f640 = at_most(hero->f640, 1.1f);
        } else if (hero->f2EF0->f44 > 6.5f) {
            hero->f640 = 1.0f;
        }
    } else if (hero->f25CC == 4 || hero->f2ECD) {
        brake = paced(seconds_per_frame_squared.value, 27.0f, hero->f25C4);
    } else {
        brake = paced(seconds_per_frame_squared.value, 17.7f, hero->f25C4);
    }
    hero_approach_speed(hero, 0.0f, brake);
    clear(&hero->f130);
    func_00520D40(hero, brake);
    if (hero->f437 && func_0054A308(hero->f26E4, 0x12)) {
        if (hero->f2CC > 0.2f) {
            func_005253B8(hero, &hero->f130, &hero->f160, paced(seconds_per_frame_squared.value, 22.0f, hero->f25C4));
            return;
        }
        func_005253B8(hero, &hero->f130, &hero->f130, paced(seconds_per_frame_squared.value, 54.0f, hero->f25C4));
        if (hero->f2EC) {
            hero->fA0 = hero->f280;
            hero->f2CC = 0.0f;
            hero->f2FE = 0;
        }
        return;
    }
    hero_block_steep_ground(hero, 0);
    if (hero->f2FE) {
        if (hero->f25CC != 0x94) {
            func_005253B8(hero, &hero->f130, &hero->f170, paced(seconds_per_frame_squared.value, 25.0f, hero->f25C4));
            func_0051D1D8(hero);
        }
    } else if (hero->f25CC != 0x94) {
        func_005253B8(hero, &hero->f130, &hero->f130, paced(seconds_per_frame_squared.value, 54.0f, hero->f25C4));
    }
}
