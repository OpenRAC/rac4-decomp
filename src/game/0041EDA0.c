/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Hero *, s32, s32, s32, s32);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *f14;
    u8 pad18[0x38C - 0x18];
    s32 f38C;
    u8 pad390[0x3EC - 0x390];
    f32 f3EC;
    u8 pad3F0[0x404 - 0x3F0];
    s16 f404;
    u8 pad406[0x25CC - 0x406];
    s32 f25CC;
    u8 pad25D0[0x265A - 0x25D0];
    u8 f265A;
    u8 pad265B[0x2665 - 0x265B];
    u8 f2665;
    u8 pad2666[0x266D - 0x2666];
    u8 f266D;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *f26E4;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    void *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
};

typedef struct {
    u8 pad0[0x26];
    u8 f26;
    u8 pad27;
    u8 f28;
    u8 pad29[0x32 - 0x29];
    u16 f32;
    f32 f34;
    u8 pad38[0x50 - 0x38];
} Shot;

typedef struct {
    Moby *held;
    s16 f4;
    s16 f6;
    s32 f8;
    Hero *hero;
    f32 radius;
    f32 length;
    s32 f18;
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
    u8 *f20;
    s32 f24;
    s32 f28;
    u8 f2C;
    u8 f2D;
    u8 pad2E[2];
    s32 f30;
    u8 pad34[0x40 - 0x34];
    vu0_q center;
    u8 pad50[0xC0 - 0x50];
    Shot shot;
} Vars;

/* The variables of the thing that is thrown. */
typedef struct {
    u8 pad0[0x40];
    vu0_q velocity;
    u8 pad50[0xA0 - 0x50];
    s32 fA0;
    u8 padA4[0xC2 - 0xA4];
    u16 fC2;
    u8 padC4[0x1FC - 0xC4];
    s32 f1FC;
} HeldVars;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Model;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[2];
    u8 f23;
    Model *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u16 f36;
    u8 pad38[0x48 - 0x38];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 f54;
    u8 f55;
    u8 pad56[0x70 - 0x56];
    f32 f70;
    u8 pad74[0x9C - 0x74];
    s32 f9C;
    u8 padA0[0xAC - 0xA0];
    void *vars;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 fBE;
};

typedef struct {
    u8 pad0[0x210];
    u16 f210[8][9];
} Counts;

typedef struct {
    u8 pad0[0x4C];
    f32 f4C;
} Info;

typedef struct {
    s16 indices[64];
} List;

extern s32 game_frame_count;
extern s32 is_online_game[1];
extern s32 D_002212B0[2];
extern List mine_lists[];
extern Counts match_stats;
extern u8 D_003CD620[];

extern void func_0041A4A0(vu0_q *, Moby *, vu0_q *);
extern Moby *func_0041A7A8(Moby *, Hero *, vu0_q *, void *, s32, u32);
extern Moby *func_0041AC68(s32, s32);
extern void func_0041C7E8(Moby *, vu0_q, s32, f32, f32, f32);
extern void func_0041C960(Moby *, vu0_q);
extern void func_0041D388(Moby *);
extern void func_0041D5F0(Moby *);
extern void func_0041DC08(Moby *, s32);
extern void func_0041DF88(Moby *, s32, s32);
extern void func_0041E280(Moby *);
extern s32 func_0041E3B0(Moby *);
extern vu0_q func_0041EA18(Moby *);
extern u8 *func_00429E38(Moby *);
extern s32 func_00438D38(void *, void *);
extern void func_00438F58(s32, void *);
extern s32 timer_tick_short(s16 *);
extern void copy_aligned(void *, const void *, u32);
extern f32 func_0046C060(Moby *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 rand_below(s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern void func_00477A98(Moby *, s16 *, s16);
extern void func_004E1A58(Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void hero_find_moby_owner(Moby *, Hero **);
extern void func_005165F8(Hero *, s32);
extern void func_005168E0(Hero *);
extern s32 func_005229E0(Hero *, s32, s32, Shot *);
extern s32 func_00546940(u32);
extern s32 weapon_get_level(u8 *, s32);
extern s32 weapon_has_ammo(u8 *, s32);
extern Info *weapon_def_get(s32, s32);
extern void omega_mod_unlock(u8 *, s32, s32, s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern s32 alpha_mod_installed_count(const u8 *, s32, s32);
extern s32 func_0054A7E0(u8 *, s32);

/* True the first time it is asked in a state. */
static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Goes back to the waiting pose once the pose is over. */
static __inline__ void wait_pose(Moby *moby) {
    if (moby->f55 & 2) {
        if (moby->f54 != 1) {
            moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
        } else if (is_online_game[0] == 1) {
            moby->f48 = 0;
        }
    }
}

/* True if the thing in the hand is no longer there. */
#define IS_GONE(held) ((held) == 0 || (held)->f20 == 0xFE || (held)->f20 == 0xFD || (held)->fBC != 0x1099)

/* Length of a vector, in the x lane. */
static __inline__ vu0_q length_of(vu0_q v) {
    vu0_q saved[2], squares = vu0_mul(v, v);
    s32 acc;

    return vu0_sqrt_into(vu0_sum_acc(squares, vu0_ones(), acc), saved, squares);
}

/* Distance between two points, in the x lane. */
static __inline__ vu0_q distance_x(vu0_q from, vu0_q to) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(to, from);

    return vu0_sqrt(vu0_sum_xyz(vu0_mul(way, way), vu0_ones()), saved);
}

/* Four new random blinks. */
static __inline__ void start_blinks(Vars *vars) {
    vars->f1C = rand_below(15);
    vars->f1D = rand_below(15);
    vars->f1E = 0;
    vars->f1F = 0;
}

/* Sets the pause until the next throw. */
static __inline__ void start_pause(Moby *moby) {
    Vars *vars = moby->vars;
    f32 time = weapon_def_get(6, 0)->f4C;
    s32 level = alpha_mod_installed_count(vars->hero->f26E4, 6, 1);

    if (level != 0) {
        time *= 1.0f - level * 0.05f;
    }
    vars->f4 = time * 60.0f;
    vars->f6 = vars->f4 * 0.85f;
    vars->hero->f3EC = time;
}

/* True once a hero's pose is far enough to throw. */
static __inline__ s32 is_drawn(Moby *weapon) {
    return func_0046C060(weapon) > 17.9f;
}

/* The hand is empty and there is nothing left to throw. */
static __inline__ void wait_empty(Moby *moby, Vars *vars, Hero *hero) {
    Shot shot;
    s32 action = func_005229E0(hero, 0, 1, &shot);

    if (vars->f4 == 0 && action == 4) {
        sound_play_moby(2, 0, moby);
    }
    if (vars->f30 != -1) {
        sound_stop_handle(vars->f30);
        vars->f30 = -1;
    }
    wait_pose(moby);
    if (moby->f31 != 0 || (vars->held != 0 && vars->held->f31 != 0)) {
        func_0041DF88(moby, 0, 0);
    }
    if (weapon_has_ammo(vars->hero->f26E4, 6)) {
        moby_set_state(moby, 2, -1);
    }
}

/* The thing is in the hand: waits for the fire button. */
static __inline__ void wait_ready(Moby *moby, Vars *vars, Hero *hero) {
    Shot shot;
    s32 action, fire, special, ready;

    if (IS_GONE(vars->held)) {
        moby_set_state(moby, 2, -1);
        return;
    }
    wait_pose(moby);
    if (first_frame(moby)) {
        vars->f18 = 0;
        vars->f2C = 0;
    }
    if (vars->f30 == -1) {
        vars->f30 = sound_play_moby(0, 4, moby);
    }
    func_0041EA18(moby);
    fire = 0;
    action = func_005229E0(hero, 0, 1, &shot);
    if (vars->f4 == 0) {
        fire = action == 8;
    }
    special = vars->hero->f2EF0->f54 == 0xF;
    ready = 0;
    if (special) {
        ready = is_drawn(vars->hero->f2EF0);
        if (fire) {
            vars->f2C = 1;
        }
    }
    if (fire) {
        copy_aligned(&vars->shot, &shot, 0x50);
    }
    if ((ready && vars->f2C) || (!special && fire)) {
        vars->f8 = vars->shot.f32;
        if (is_online_game[0] == 1 && hero->f266D == 0) {
            u8 level = vars->shot.f28 / 10u;

            if (level != 0 && func_0054A7E0(hero->f26E4, 6) != level && omega_mod_allows_weapon(6, level)) {
                omega_mod_unlock(hero->f26E4, level, -1, 6);
            }
        }
        if (vars->shot.f34 >= 0.0f) {
            Moby *old = func_0041AC68(vars->shot.f26, vars->shot.f34);

            if (old != 0) {
                ((HeldVars *)old->vars)->fA0 = -1;
                old->f30 = 0xFF;
            }
        }
        moby_set_state(moby, 5, -1);
    }
    if (vars->f28 != 0) {
        func_0041E280(moby);
        vars->f28 = 0;
    } else if (func_0041E3B0(moby) && hero->f2E20 > 0.0f && hero->f404 <= 0.0f && moby->f23 != 0 &&
               (moby->f31 != 0 || (vars->held != 0 && vars->held->f31 != 0))) {
        func_0041D388(moby);
        func_0041C7E8(moby, vars->held->position, 1, 0.4f, 0.2f, 0.3f);
    }
}

/* Runs a hero's throwing arm: holds the thing in the hand, throws it, waits and makes a new one. */
void func_0041EDA0(Moby *moby) {
    Vars *vars;
    Hero *hero;

    if (moby == 0) {
        return;
    }
    vars = moby->vars;
    if (moby->f20 == 0) {
        start_blinks(vars);
        vars->f4 = 0;
        vars->f20 = func_00429E38(moby);
        vars->f28 = 0;
        vars->f24 = -1;
        vars->f30 = -1;
        hero_find_moby_owner(moby, &vars->hero);
    }
    hero = vars->hero;
    if (hero == 0) {
        return;
    }
    timer_tick_short(&vars->f4);
    if (hero->f25CC == 1) {
        hero->f14->f3C(hero, 0x1D, 1, 0, 1);
    }
    if (hero->f265A == 0 && vars->f24 >= 0) {
        func_00438F58(vars->f24, hero->f2F00);
        vars->f24 = -1;
    }
    if (hero->f38C >= 0x1F || !weapon_has_ammo(hero->f26E4, 6)) {
        func_005168E0(hero);
    }
    if (vars->hero != 0 && vars->hero->f26E4 != 0) {
        s32 level = weapon_get_level(vars->hero->f26E4, 6);

        if (level >= 0x62) {
            vars->f2D = 2;
        } else if (level >= 9) {
            vars->f2D = 1;
        }
    }
    switch (moby->f20) {
    case 0:
        func_0041D5F0(moby);
        moby_joint_world_position(moby, 1, &vars->center);
        moby_set_state(moby, 1, -1);
    case 1:
        if (moby->f55 & 2) {
            if (weapon_has_ammo(vars->hero->f26E4, 6)) {
                hero->f2665 = 0;
                moby_set_state(moby, 2, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        wait_empty(moby, vars, hero);
        break;
    case 4:
        wait_ready(moby, vars, hero);
        break;
    case 6: {
        vu0_q at;
        s32 fresh = 0;

        if (first_frame(moby)) {
            vars->f1C = 0;
            vars->f1D = 0;
            vars->f1E = 0;
            vars->f1F = 0;
            fresh = 1;
        }
        wait_pose(moby);
        if (IS_GONE(vars->held)) {
            vars->held = 0;
        }
        if (timer_tick_short(&vars->f6)) {
            vars->held = 0;
            if (weapon_has_ammo(vars->hero->f26E4, 6)) {
                hero->f2665 = 0;
                moby_set_state(moby, 2, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        } else {
            moby_joint_world_position(moby, 0, &at);
            func_0041C960(moby, at);
            func_0041DC08(moby, fresh);
            func_0041DF88(moby, 1, fresh);
        }
        break;
    }
    case 2:
        if (vars->held != 0) {
            if (vars->f2D != 0) {
                vars->held->f23 = 0x40;
                vars->held->f70 = vars->held->f24->f24 * 2.0f;
            }
        } else {
            vu0_q center, base, tip;
            Moby *held;
            HeldVars *held_vars;

            wait_pose(moby);
            start_blinks(vars);
            moby_joint_world_position(moby, 1, &center);
            moby_joint_world_position(moby, 0, &base);
            held = func_0041A7A8(moby, hero, &base, D_002212B0, game_frame_count, 0xFFFFFFFF);
            if (held == 0) {
                break;
            }
            vars->held = held;
            held->f70 *= 1.5f;
            moby_joint_world_position(moby, 2, &tip);
            vu0_store_x(&vars->length, length_of(vu0_sub_xyz(tip, held->position)));
            vars->radius = vu0_read_x(distance_x(base, center)) * 0.5f;
            vars->center = center;
            held_vars = held->vars;
            qzero(&held_vars->velocity);
            if (vars->f2D != 0) {
                vars->held->f23 = 0x30;
                vars->held->f70 *= 2.0f;
                vars->held->f34 |= 0x200;
                vars->held->f36 |= 8;
                held_vars->f1FC = vars->f2D;
            }
        }
        moby_set_state(moby, 4, -1);
        break;
    case 5: {
        Moby *held = vars->held;

        if (held != 0) {
            HeldVars *held_vars = held->vars;
            vu0_q velocity;

            held_vars->fC2 = vars->f8;
            moby_set_anim(moby, 2, 10, 0.0f);
            func_005165F8(hero, -1);
            vars->f24 = func_00438D38(D_003CD620, hero->f2F00);
            match_stats.f210[vars->hero->f2F10][func_00546940(6)]++;
            sound_play_moby(1, 0, moby);
            velocity = func_0041EA18(moby);
            held_vars->velocity = velocity;
            func_0041A4A0(&held->position, held, &velocity);
            held->f9C = 1;
            start_pause(moby);
            func_00477A98(held, mine_lists[hero->f2F10].indices, 0x3F);
            vars->held->f23 = 0xFF;
            vars->held = 0;
            moby_set_state(moby, 6, -1);
        }
        break;
    }
    case 7:
        func_004E1A58(moby, 1);
        break;
    }
}
