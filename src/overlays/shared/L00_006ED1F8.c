/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x30];
    void (*f30)(Hero *);
    u8 pad34[0x3C - 0x34];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
} HeroVt;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x31 - 0x20];
    u8 f31;
    u8 pad32[0x74 - 0x32];
    u16 f74;
};

typedef struct {
    u8 pad0[0x44];
    f32 f44;
} State;

typedef struct {
    s32 f0;
    State *f4;
} Net;

typedef struct {
    u8 pad0[0x2B0];
    Moby *f2B0;
    u8 pad2B4[0x2B8 - 0x2B4];
    Hero *f2B8;
    Hero *f2BC;
} Vehicle;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Pad;

typedef struct {
    u8 pad0[0x32];
    u8 f32;
    u8 pad33;
    s8 f34;
} Rules;

struct Hero {
    u8 pad0[0x14];
    HeroVt *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    f32 fB0[2];
    f32 fB8;
    u8 padBC[0x110 - 0xBC];
    vu0_q f110;
    u8 pad120[0x130 - 0x120];
    vu0_q f130;
    u8 pad140[0x150 - 0x140];
    vu0_q f150;
    u8 pad160[0x2C8 - 0x160];
    f32 f2C8;
    f32 f2CC;
    u8 pad2D0[0x430 - 0x2D0];
    s16 f430;
    u8 pad432[0xB8C - 0x432];
    f32 fB8C;
    u8 padB90[0xC3C - 0xB90];
    f32 fC3C;
    u8 padC40[0x1848 - 0xC40];
    s32 f1848;
    u8 pad184C[0x1DA0 - 0x184C];
    u8 f1DA0[0x1ED0 - 0x1DA0];
    s32 f1ED0;
    u8 pad1ED4[0x1EDE - 0x1ED4];
    u8 f1EDE;
    u8 pad1EDF[0x1F9C - 0x1EDF];
    f32 f1F9C;
    u8 pad1FA0[0x22F0 - 0x1FA0];
    Moby *f22F0;
    Moby *f22F4;
    u8 pad22F8[0x2318 - 0x22F8];
    s32 f2318;
    u8 pad231C[0x2340 - 0x231C];
    Moby *f2340;
    u8 pad2344[0x25C0 - 0x2344];
    s16 f25C0;
    u8 pad25C2[0x25C4 - 0x25C2];
    f32 f25C4;
    u8 f25C8;
    u8 f25C9;
    u8 f25CA;
    u8 pad25CB;
    s32 f25CC;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 f25D4;
    u8 pad25D8[0x2660 - 0x25D8];
    u8 f2660;
    u8 pad2661;
    u8 f2662;
    u8 f2663;
    u8 pad2664[0x2666 - 0x2664];
    u8 f2666;
    u8 pad2667[0x266C - 0x2667];
    u8 f266C;
    u8 pad266D[0x2672 - 0x266D];
    u8 f2672;
    u8 pad2673[0x26F0 - 0x2673];
    vu0_q f26F0[32];
    u8 pad28F0[0x2C78 - 0x28F0];
    s32 f2C78;
    s32 f2C7C;
    u8 pad2C80[0x2DDC - 0x2C80];
    s32 f2DDC;
    u8 pad2DE0[0x2E20 - 0x2DE0];
    f32 f2E20;
    u8 pad2E24[0x2E7C - 0x2E24];
    s32 f2E7C;
    u8 pad2E80[0x2EAC - 0x2E80];
    f32 f2EAC[3];
    u8 pad2EB8;
    s8 f2EB9;
    u8 f2EBA;
    u8 pad2EBB;
    s16 f2EBC;
    u8 pad2EBE[0x2ECC - 0x2EBE];
    u8 f2ECC;
    u8 pad2ECD[0x2ED5 - 0x2ECD];
    s8 f2ED5;
    u8 f2ED6;
    u8 pad2ED7[0x2EE8 - 0x2ED7];
    s32 f2EE8;
    u8 pad2EEC[0x2EF0 - 0x2EEC];
    Moby *f2EF0;
    Vehicle *f2EF4;
    u8 pad2EF8[0x2EFC - 0x2EF8];
    Pad *f2EFC;
    u8 pad2F00[0x2F10 - 0x2F00];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2F28 - 0x2F18];
    Net *f2F28;
    u8 pad2F2C[0x2F58 - 0x2F2C];
    f32 f2F58;
    s32 f2F5C;
    u8 pad2F60[0x2F90 - 0x2F60];
    f32 f2F90;
    u8 pad2F94[0x2FCB - 0x2F94];
    u8 f2FCB;
    u8 pad2FCC[0x3A14 - 0x2FCC];
    u8 f3A14;
    u8 pad3A15[0x3A20 - 0x3A15];
    vu0_q f3A20;
    u8 pad3A30[0x3A58 - 0x3A30];
    f32 f3A58;
    u8 pad3A5C[0x3A70 - 0x3A5C];
    f32 f3A70;
};

typedef struct {
    f32 rate;
} Rate;

extern Rate seconds_per_frame;
extern s32 game_frame_count;
extern s32 current_level;
extern Rules *match_rules;
extern s32 is_multiplayer;
extern u8 D_002204C7;

extern void func_L00_006ED170(Hero *);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern void func_00477650(Moby *, s16 *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void func_L00_006EE598(Hero *);
extern void hero_net_camera_follow_packet(Hero *);
extern void func_L00_006CC380(Hero *);
extern void hero_update(Hero *);
extern void func_L00_005E9AA8(vu0_q *, vu0_q *, f32);
extern f32 angle_approach_directed(f32 *, f32, f32, s32);
extern void func_L00_006B57D8(Hero *);
extern void hero_find_ledge(Hero *, vu0_q *, f32 *, void *);
extern void hero_find_swingshot_target(Hero *, s32);
extern void func_005168E0(Hero *);
extern void func_00534D70(Hero *);
extern void func_L00_006C69F0(Hero *);
extern void func_L00_006B5158(Hero *);
extern s32 func_00525190(Hero *);
extern void hero_update_weapon_pitch(Hero *);
extern void hero_update_head_look(Hero *);
extern void func_L00_006B4A50(Hero *);
extern void hero_update_lean(Hero *);
extern void func_L00_006ACE58(Hero *);
extern void func_00512940(Hero *);
extern void hero_update_anim_layers(Hero *);
extern void func_005133C8(Hero *);
extern void func_L00_006B2E80(Hero *, s32);
extern void hero_update_equipment(Hero *);
extern void func_00523780(Hero *);
extern void func_005239C8(Hero *);
extern void func_L00_006ADCF0(Hero *);
extern void func_00512DC0(Hero *);
extern void func_L00_006CEE20(Hero *);
extern void func_L00_005EBBE8(Moby *, s16 *);
extern void func_L00_005E5E08(Moby *);
extern void func_L00_006B1C60(Hero *);
extern void func_00513018(Hero *);
extern s32 hero_action_history_has(Hero *, s32, s32);
extern s32 func_L00_006F3958(Hero *);
extern void func_L00_005F4610(Moby *, s32, s32);
extern s32 func_00512748(Hero *);
extern void hero_net_remote_state_sync(Hero *);
extern void func_0047ECC8(Moby *);

/* Joins two pairs of lanes. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether the player is in state 0x31 with the flag of his linked object set. */
static __inline__ s64 is_held(Hero *hero, s32 state) {
    s64 held;

    if (hero->f2EFC != 0) {
        held = 0;
        if (hero->f2EFC->f27B != 0) {
            s32 same = hero->f25CC == state;
            held = same;
        }
    } else {
        held = 0;
    }
    return held;
}

/* Whether a point lies outside the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || 1021.0f < vec_x(p) || vec_y(p) < 2.0f || 1021.0f < vec_y(p) ||
        vec_z(p) < 2.0f || 1021.0f < vec_z(p)) {
        outside = 1;
    }
    return (u8)outside;
}

/* Adds a push to both velocities and slows them down. */
static __inline__ void add_push(Hero *hero, vu0_q push) {
    hero->f130 = vu0_add_xyz(hero->f130, push);
    hero->f150 = vu0_add_xyz(hero->f150, push);
    hero->f130 = vector_limit_length(hero->f130, seconds_per_frame.rate * 3.3f * hero->f25C4);
    hero->f150 = vector_limit_length(hero->f150, seconds_per_frame.rate * 3.3f * hero->f25C4);
}

/* Whether the player is alive and in a state that lets him act. */
#define CAN_ACT(h) \
    (!((h)->f2E20 <= 0.0f) && \
     (h)->f25CC != 0x39 && \
     (h)->f25CC != 0x68 && \
     (h)->f25CC != 0x6A && \
     (h)->f25CC != 0x76 && \
     (h)->f25CC != 0x7A && \
     (h)->f25CC != 0x7B && \
     (h)->f25CC != 0x7E && \
     (h)->f25CC != 0x7F && \
     (h)->f25CC != 0x94 && \
     (h)->f25CC != 0x99 && \
     func_L00_006F3958(h) == 0)

/* Per-frame update of a remote player: hits taken, camera, movement, animation, sounds and the marks shown for his team. */
void func_L00_006ED1F8(Hero *hero) {
    Vehicle *vehicle;
    s32 airborne;
    f32 limit, height;
    s32 team;

    func_L00_006ED170(hero);
    hero->f25C4 = 1.0f;
    hero->f2F90 = -100.0f;
    height = hero->f25CC == 0x7D ? 3.0f : 2.0f;
    hero->f2F5C = func_0047BDC0(vu0_set_w(hero->fA0, vu0_w_float(height)), 400.0f, &hero->f2F58);
    if ((hero->f2F58 < 350.0f && hero->f3A14 == 0x7D) || hero->f2F58 < 20.0f || hero->f2318 == 0xF) {
        hero->f2F5C = 0;
    }
    if (hero->f2ECC != 0) {
        if (hero->f2EBA & 0x40) {
            hero->f14->f3C(hero, 0x8E, 1, 0, 1);
            hero->f2ECC = 0;
        } else if (hero->f2EB9 & 0xF0) {
            if (hero->f2E7C == 4 || hero->f2ED5 == (hero->f2EB9 >> 4) - 1) {
                if (hero->f25CC != 0x16) {
                    if (!(is_held(hero, 0x31) & 0xFF)) {
                        func_00477650(hero->f2EF0, &hero->f2EBC);
                        hero->f14->f3C(hero, 0x16, 1, 0, 1);
                    }
                    { f32 *by = hero->f2EAC; add_push(hero, vu0_set_w(join(vu0_load_pair(by[0], by[1]), vu0_load_pair(by[2], 0)), vu0_w_bits(0))); }
                }
                hero->f2ED5 = -1;
                hero->f2ECC = 0;
            }
        } else if (hero->f2EBA & 0x20) {
            hero->f2ECC = 0;
        } else {
            if (hero->f25CC != 0x16) {
                if (!(is_held(hero, 0x31) & 0xFF)) {
                    hero->f14->f3C(hero, 0x16, 1, 0, 1);
                }
                { f32 *by = hero->f2EAC; add_push(hero, vu0_set_w(join(vu0_load_pair(by[0], by[1]), vu0_load_pair(by[2], 0)), vu0_w_bits(0))); }
            }
            hero->f2ECC = 0;
        }
    }
    hero->f25C8 = 0;
    hero->f25C9 = 0;
    hero->f25CA = 0;
    hero->f25C0 = 0;
    func_L00_006EE598(hero);
    hero_net_camera_follow_packet(hero);
    func_L00_006CC380(hero);
    hero->f14->f30(hero);
    if (D_002204C7 == 0 || hero->f2F5C >= 0 || hero->f1848 != 0 || hero->f25CC == 1 || hero->f25CC == 0x1D ||
        hero->f25CC == 0x2B || (hero->f2F10 & 7) == (game_frame_count & 7)) {
        hero_update(hero);
    } else {
        hero->f110 = hero->fA0;
        hero->f2FCB = 0;
        hero->f2672 = 1;
        func_L00_005E9AA8(&hero->fA0, &hero->f3A20, hero->f3A70);
        angle_approach_directed(&hero->fB8, hero->f3A58, 0.14544411f, 0);
        hero_update(hero);
    }
    if (is_outside(hero->fA0)) {
        if (hero->f2C7C >= 2) {
            hero->f2C7C--;
            hero->f2C78 = (hero->f2C78 + 31) % 32;
        }
        hero->fA0 = *(hero->f2C78 + hero->f26F0);
    }
    func_L00_006B57D8(hero);
    hero_find_ledge(hero, &hero->fA0, hero->fB0, hero->f1DA0);
    if (hero->f25CC == 0x71 || hero->f25CC == 0x31 || hero->f25CC == 0x98) {
        hero->f2672 = 1;
    } else {
        hero->f2672 = 0;
    }
    limit = 1.5f;
    if (hero->f430 == -1) {
        limit = 6.0f;
    }
    airborne = 0;
    if (hero->f2C8 == 0.0f || limit < hero->f2CC) {
        airborne = 1;
    }
    if (hero->f25D4 != 0x14 && hero->f25CC != 0x83 && hero->f2ED6 == 0 && (hero->f2318 == 0xE || airborne)) {
        hero_find_swingshot_target(hero, airborne);
        if (hero->f2318 != 0xE && airborne && (hero->f2666 == 0 || hero->f2EE8 != 0) && hero->f2663 == 0 &&
            hero->f1EDE != 0) {
            func_005168E0(hero);
            hero->f266C = 1;
        }
    } else {
        hero->f1EDE = 0;
        hero->f1ED0 = 0;
    }
    func_00534D70(hero);
    func_L00_006C69F0(hero);
    if (hero->f2EF0 != 0 && hero->f2F5C >= 0 && (hero->f2F10 & 7) == (game_frame_count & 7)) {
        func_L00_006B5158(hero);
    } else if (hero->f2340 != 0 && hero->f2340->f74 != 0) {
        hero->fB8C = 0.01f;
        hero->fC3C = 0.01f;
    }
    if (hero->f2660 != 0 ||
        (func_00525190(hero) && hero->f2EF0 != 0 && (hero->f2EF0->f31 != 0 || hero->f1848 != 0)) ||
        hero->f25CC == 1 || hero->f25CC == 0x1D || (hero->f2F10 & 7) == (game_frame_count & 7)) {
        hero_update_weapon_pitch(hero);
    }
    if (hero->f2EF0 != 0 && (hero->f2EF0->f31 != 0 || hero->f1848 != 0)) {
        hero_update_head_look(hero);
        func_L00_006B4A50(hero);
    }
    hero_update_lean(hero);
    if (hero->f2EF0 != 0 && (hero->f2EF0->f31 != 0 || hero->f1848 != 0)) {
        func_L00_006ACE58(hero);
    } else {
        func_00512940(hero);
    }
    hero_update_anim_layers(hero);
    func_005133C8(hero);
    func_L00_006B2E80(hero, 0);
    hero_update_equipment(hero);
    if (hero->f2662 != 0) {
        func_00523780(hero);
    } else {
        func_005239C8(hero);
    }
    if (hero->f2EF0 != 0 && hero->f2EF0->f31 != 0) {
        func_L00_006ADCF0(hero);
    }
    func_00512DC0(hero);
    func_L00_006CEE20(hero);
    if (hero->f2EBC != 0) {
        func_L00_005EBBE8(hero->f2EF0, &hero->f2EBC);
    }
    if (hero->f2EF0 != 0 && hero->f2EF0->f31 != 0) {
        func_L00_005E5E08(hero->f2EF0);
    }
    if (hero->f2EF0 != 0 && hero->f2EF0->f31 != 0) {
        func_L00_006B1C60(hero);
    }
    if (func_00525190(hero)) {
        hero->f2DDC = 0x20;
    }
    func_00513018(hero);
    vehicle = hero->f2EF4;
    if (vehicle != 0 && (vehicle->f2B8 == hero || vehicle->f2BC == hero)) {
        hero->fA0 = vehicle->f2B0->f10;
    }
    if (hero->f25CC != 0x99 && hero_action_history_has(hero, 0x99, 10) == 0) {
        Net *net = hero->f2F28;

        if (net != 0 && net->f4 != 0) {
            f32 health = net->f4->f44;

            hero->f2E20 = health;
            hero->f1F9C = health;
        }
    }
    if (is_multiplayer != 1 || match_rules->f32 == 0) {
        if (is_multiplayer != 1 || (hero->f2EE8 == 0 && CAN_ACT(hero))) {
            if (hero->f2EF4 == 0) {
                func_L00_005F4610(hero->f2EF0, 0, hero->f2F14);
            }
        }
    } else {
        team = func_00512748(hero);
        if (hero->f2F14 != 1 && CAN_ACT(hero)) {
            if (hero->f2EF4 == 0) {
                func_L00_005F4610(hero->f2EF0, 0, team);
            }
        } else if (CAN_ACT(hero)) {
            func_L00_005F4610(hero->f2EF0, 1, team);
        }
    }
    hero_net_remote_state_sync(hero);
    if (current_level == 0x36 || current_level == 0x4A) {
        if (hero->f2EF0 != 0 && !(match_rules->f32 != 0 && match_rules->f34 != 0 && hero->f2F14 == 1)) {
            func_0047ECC8(hero->f2EF0);
            if (hero->f22F0 != 0) {
                func_0047ECC8(hero->f22F0);
            }
            if (hero->f22F4 != 0) {
                func_0047ECC8(hero->f22F4);
            }
        }
    }
}
