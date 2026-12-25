/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct Hero Hero;
typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Hero *);
} HeroVt;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad000[0x1A0];
    s32 f1A0;
} Pad;

struct Hero {
    u8 pad0000[0x14];
    HeroVt *f14;
    u8 pad0018[0x20 - 0x18];
    vu0_q f20;
    u8 pad0030[0x39C - 0x30];
    s16 f39C;
    u8 pad039E[0x5F0 - 0x39E];
    Moby *f5F0;
    s16 f5F4;
    u8 pad05F6[0x19FC - 0x5F6];
    Moby *f19FC;
    u8 pad1A00[0x1A20 - 0x1A00];
    f32 f1A20;
    u8 pad1A24[0x1A80 - 0x1A24];
    vu0_q f1A80;
    u8 pad1A90[0x1AE0 - 0x1A90];
    s32 f1AE0;
    u8 pad1AE4[0x25CC - 0x1AE4];
    s32 f25CC;
    u8 pad25D0[0x266D - 0x25D0];
    u8 f266D;
    u8 pad266E[0x26BC - 0x266E];
    s32 f26BC;
    u8 pad26C0[0x26E0 - 0x26C0];
    s32 f26E0;
    u8 pad26E4[0x2E20 - 0x26E4];
    f32 f2E20;
    u8 pad2E24[0x2F00 - 0x2E24];
    Pad *f2F00;
};

struct Vars {
    s32 f0;
    Moby *f4;
    s16 f8;
    s32 fC;
    s16 f10;
    u8 f12;
    u8 f13;
    u8 pad14[0x50 - 0x14];
    vu0_q f50;
};

extern s32 level_game_time[];
extern s32 D_0021E824;
extern s32 D_0021E828;
extern u8 D_0022064C;

extern s32 timer_tick_short(s16 *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void func_004E1A58(Moby *, s32);
extern void func_005165F8(Hero *, s32);
extern void func_005168E0(Hero *);
extern s32 func_005229E0(Hero *, s32, s32, u8 *);
extern s32 func_L00_006231E8(s32);
extern Hero *func_L00_006A9190(s32);
extern s32 func_L00_006CB920(Hero *, s32);
extern void func_L01_0044BD58(Moby *, Moby *);
extern void func_L01_0044C358(Moby *, Moby *, vu0_q, vu0_q);
extern void func_L01_0044C6A8(Moby *);
extern void func_L01_00539B70(s32, Moby *, u32, const vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern Moby *func_L01_0068E5D8(Hero *, vu0_q *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);

/* The player that owns the object, or none. */
static __inline__ Hero *owner_of(Vars *vars) {
    Hero *hero = 0;

    if (vars->f0 != -1) {
        hero = func_L00_006A9190(vars->f0);
    }
    return hero;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a > b ? a : b;
}

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    vu0_q d = vu0_sub_xyz(a, b);

    sum[0] = vu0_sum_xyz(vu0_mul(d, d), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* Whether two points are no farther apart than a range. The goto keeps the disc's branch over near = 0. */
static __inline__ s32 is_near(vu0_q a, vu0_q b, f32 range) {
    f32 most = range * range;
    s32 near = 1;

    if (distance2(a, b) <= most) {
        goto done;
    }
    near = 0;
done:
    return (u8)near;
}

/* Forgets the target. */
static __inline__ void forget(Vars *vars) {
    if (vars != 0 && vars->f12 != 0) {
        qzero_r(&vars->f50);
        vars->f4 = 0;
        vars->f12 = 0;
        vars->f13 = 0;
    }
}

/* How far a charge is between two values: 0 at the first, 1 at the second. */
static __inline__ f32 share_of(const f32 *charge, f32 from, f32 to) {
    f32 span = to - from;

    return (*charge - from) / span;
}

/* What the player's trigger does this frame. */
static __inline__ s32 trigger_of(Hero *hero) {
    u8 state[0x50];

    return func_005229E0(hero, 0, 1, state);
}

/* Per-frame update of a beam weapon: picks what it is aimed at, asks whether the player fires, and draws the beam or lets go of the target. Without a player it shoots at its own target. */
void func_L01_0044C7A8(Moby *moby) {
    Vars *vars;
    Hero *hero;
    Moby *target;
    f32 range, share;
    s32 fire;
    vu0_q from, aim, dir;

    if (moby->f20 == 0) {
        func_L01_0044C6A8(moby);
    }
    vars = moby->fAC;
    hero = owner_of(vars);
    timer_tick_short(&vars->f10);
    if (hero != 0 && hero->f25CC == 1) {
        hero->f14->f3C(hero, 0x1D, 1, 0, 1);
    }
    if (moby->f20 != 1) {
        return;
    }
    if (hero != 0) {
        if (hero->f266D != 0 && hero->f2E20 > 0.0f && hero->f1AE0 != 0 && hero->f25CC != 0x17 && hero->f25CC != 0x18 &&
            hero->f25CC != 0x19 && hero->f25CC != 0x1A && func_L00_006231E8(hero->f14->f4C(hero)) == 0) {
            if (hero->f266D != 0) {
                func_L01_00539B70(hero->f14->f4C(hero), moby, 0x800FF000, 0, 0x56, -1, 4, 0.7f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
        moby_joint_world_position(moby, 0, &from);
        range = D_0021E824 != 1 ? 20.0f : 8.0f;
        if (hero->f1AE0 != 0) {
            vu0_q gap = vu0_sub_xyz(hero->f1A80, from);
            vu0_resize_apart(dir, gap, range);
        } else {
            dir = hero->f20;
        }
        aim = dir;
        target = 0;
        share = share_of(&hero->f1A20, 0.45f, 1.0f);
        share = smaller(1.0f, share);
        share = larger(0.0f, share);
        if (D_0021E824 != 0 || D_0021E828 != 1 || vars->f4 == 0) {
            if (hero->f1AE0 == 0) {
                if (D_0021E824 == 1) {
                    target = func_L01_0068E5D8(hero, &from, &aim, 0.87266463f, 2.6179938f, 8.0f, 0.31415927f, 0.31415927f, 0, 0);
                } else {
                    target = func_L01_0068E5D8(hero, &from, &aim, 1.3962634f, 2.6179938f, 30.0f, 0.31415927f, 0.31415927f, 0, 0);
                }
                func_L01_0044BD58(moby, target);
            } else if (share != 0.0f && hero->f19FC != 0 && distance2(hero->f19FC->f10, from) < 64.0f) {
                target = hero->f19FC;
                func_L01_0044BD58(moby, target);
            }
        } else if (is_near(vars->f4->f10, from, range)) {
            target = vars->f4;
        }
        fire = 0;
        if (D_0021E824 != 1 || D_0022064C == 0) {
            s32 kind = trigger_of(hero);

            if (hero->f39C < 3 && (func_L00_006CB920(hero, 0) || kind == 8 || kind == 4)) {
                fire = 1;
            }
        } else {
            s32 kind = trigger_of(hero);

            if (hero->f39C < 3 && hero->f2E20 > 0.0f && ((hero->f2F00->f1A0 & 0x80) || kind == 8 || kind == 4)) {
                fire = 1;
            }
        }
        if (fire) {
            if (vars->f10 == 0) {
                func_005165F8(hero, -1);
                vars->f10 = 10;
            }
            func_L01_0044C358(moby, target, from, aim);
            if (D_0021E824 == 1 && target != 0) {
                if (D_0022064C != 0) {
                    hero->f5F0 = target;
                    hero->f5F4 = 1;
                }
                hero->f26E0 = level_game_time[0];
            }
        } else {
            func_005168E0(hero);
            vars->f10 = 10;
            func_004E1A58(moby, 1);
            forget(vars);
            if (D_0021E824 == 1 && D_0022064C != 0) {
                hero->f5F0 = 0;
                hero->f5F4 = 0;
                hero->f26BC = 1;
            }
        }
    } else if (vars->fC != 0) {
        if ((moby->fBE & 4) && vars->f4 != 0) {
            vu0_q place;

            moby_joint_world_position(moby, 0, &place);
            func_L01_0044C358(moby, 0, place, vu0_sub_xyz(vars->f4->f10, place));
        } else {
            func_004E1A58(moby, 1);
            forget(vars);
        }
    }
}
