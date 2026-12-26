/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hero Hero;
typedef struct TetherBeamVars TetherBeamVars;

typedef struct {
    u8 pad00[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*f4C)(Hero *);
} HeroVt;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    TetherBeamVars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad000[0x1A0];
    s32 f1A0;
} Pad;

struct Hero {
    u8 pad0000[0x14];
    HeroVt *methods;
    u8 pad0018[0x20 - 0x18];
    vu0_q f20;
    u8 pad0030[0x39C - 0x30];
    s16 f39C;
    u8 pad039E[0x5F0 - 0x39E];
    Moby *auto_aim_target;
    s16 strafe_timer;
    u8 pad05F6[0x19FC - 0x5F6];
    Moby *lock_target;
    u8 pad1A00[0x1A20 - 0x1A00];
    f32 lock_progress;
    u8 pad1A24[0x1A80 - 0x1A24];
    vu0_q aim_point;
    u8 pad1A90[0x1AE0 - 0x1A90];
    s32 view_mode;
    u8 pad1AE4[0x25CC - 0x1AE4];
    s32 state;
    u8 pad25D0[0x266D - 0x25D0];
    u8 is_local;
    u8 pad266E[0x26BC - 0x266E];
    s32 f26BC;
    u8 pad26C0[0x26E0 - 0x26C0];
    s32 beam_hit_time;
    u8 pad26E4[0x2E20 - 0x26E4];
    f32 health;
    u8 pad2E24[0x2F00 - 0x2E24];
    Pad *pad;
};

struct TetherBeamVars {
    s32 player_uid;
    Moby *target;
    s16 f8;
    s32 fC;
    s16 f10;
    u8 f12;
    u8 f13;
    u8 pad14[0x50 - 0x14];
    vu0_q f50;
};

extern s32 level_game_time[];
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern u8 tether_beam_mp_targeting_enabled;

extern s32 timer_tick_short(s16 *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void sound_stop_moby_voices(Moby *, s32);
extern void hero_equip_item_mobys(Hero *, s32);
extern void hero_cancel_weapon_action(Hero *);
extern s32 hero_take_weapon_message(Hero *, s32, s32, u8 *);
extern s32 ui_player_widgets_create_level(s32);
extern Hero *player_get(s32);
extern s32 hero_weapon_is_usable(Hero *, s32);
extern void tether_beam_mark_target(Moby *, Moby *);
extern void tether_beam_fire(Moby *, Moby *, vu0_q, vu0_q);
extern void tether_beam_init(Moby *);
extern void target_marker_add(s32, Moby *, u32, const vu0_q *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern Moby *weapon_target_get(Hero *, vu0_q *, vu0_q *, f32, f32, f32, f32, f32, s32, s32);

/* The player that owns the object, or none. */
static __inline__ Hero *owner_of(TetherBeamVars *vars) {
    Hero *hero = 0;

    if (vars->player_uid != -1) {
        hero = player_get(vars->player_uid);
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
static __inline__ void forget(TetherBeamVars *vars) {
    if (vars != 0 && vars->f12 != 0) {
        qzero_r(&vars->f50);
        vars->target = 0;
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

    return hero_take_weapon_message(hero, 0, 1, state);
}

/* Per-frame update of a beam weapon: picks what it is aimed at, asks whether the player fires, and draws the beam or lets go of the target. Without a player it shoots at its own target. */
void tether_beam_update(Moby *moby) {
    TetherBeamVars *vars;
    Hero *hero;
    Moby *target;
    f32 range, share;
    s32 fire;
    vu0_q from, aim, dir;

    if (moby->state == 0) {
        tether_beam_init(moby);
    }
    vars = moby->pvars;
    hero = owner_of(vars);
    timer_tick_short(&vars->f10);
    if (hero != 0 && hero->state == 1) {
        hero->methods->f3C(hero, 0x1D, 1, 0, 1);
    }
    if (moby->state != 1) {
        return;
    }
    if (hero != 0) {
        if (hero->is_local != 0 && hero->health > 0.0f && hero->view_mode != 0 && hero->state != 0x17 && hero->state != 0x18 &&
            hero->state != 0x19 && hero->state != 0x1A && ui_player_widgets_create_level(hero->methods->f4C(hero)) == 0) {
            if (hero->is_local != 0) {
                target_marker_add(hero->methods->f4C(hero), moby, 0x800FF000, 0, 0x56, -1, 4, 0.7f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
        moby_joint_world_position(moby, 0, &from);
        range = multiplayer_match_mode != 1 ? 20.0f : 8.0f;
        if (hero->view_mode != 0) {
            vu0_q gap = vu0_sub_xyz(hero->aim_point, from);
            vu0_resize_apart(dir, gap, range);
        } else {
            dir = hero->f20;
        }
        aim = dir;
        target = 0;
        share = share_of(&hero->lock_progress, 0.45f, 1.0f);
        share = smaller(1.0f, share);
        share = larger(0.0f, share);
        if (multiplayer_match_mode != 0 || coop_campaign_active != 1 || vars->target == 0) {
            if (hero->view_mode == 0) {
                if (multiplayer_match_mode == 1) {
                    target = weapon_target_get(hero, &from, &aim, 0.87266463f, 2.6179938f, 8.0f, 0.31415927f, 0.31415927f, 0, 0);
                } else {
                    target = weapon_target_get(hero, &from, &aim, 1.3962634f, 2.6179938f, 30.0f, 0.31415927f, 0.31415927f, 0, 0);
                }
                tether_beam_mark_target(moby, target);
            } else if (share != 0.0f && hero->lock_target != 0 && distance2(hero->lock_target->position, from) < 64.0f) {
                target = hero->lock_target;
                tether_beam_mark_target(moby, target);
            }
        } else if (is_near(vars->target->position, from, range)) {
            target = vars->target;
        }
        fire = 0;
        if (multiplayer_match_mode != 1 || tether_beam_mp_targeting_enabled == 0) {
            s32 kind = trigger_of(hero);

            if (hero->f39C < 3 && (hero_weapon_is_usable(hero, 0) || kind == 8 || kind == 4)) {
                fire = 1;
            }
        } else {
            s32 kind = trigger_of(hero);

            if (hero->f39C < 3 && hero->health > 0.0f && ((hero->pad->f1A0 & 0x80) || kind == 8 || kind == 4)) {
                fire = 1;
            }
        }
        if (fire) {
            if (vars->f10 == 0) {
                hero_equip_item_mobys(hero, -1);
                vars->f10 = 10;
            }
            tether_beam_fire(moby, target, from, aim);
            if (multiplayer_match_mode == 1 && target != 0) {
                if (tether_beam_mp_targeting_enabled != 0) {
                    hero->auto_aim_target = target;
                    hero->strafe_timer = 1;
                }
                hero->beam_hit_time = level_game_time[0];
            }
        } else {
            hero_cancel_weapon_action(hero);
            vars->f10 = 10;
            sound_stop_moby_voices(moby, 1);
            forget(vars);
            if (multiplayer_match_mode == 1 && tether_beam_mp_targeting_enabled != 0) {
                hero->auto_aim_target = 0;
                hero->strafe_timer = 0;
                hero->f26BC = 1;
            }
        }
    } else if (vars->fC != 0) {
        if ((moby->fBE & 4) && vars->target != 0) {
            vu0_q place;

            moby_joint_world_position(moby, 0, &place);
            tether_beam_fire(moby, 0, place, vu0_sub_xyz(vars->target->position, place));
        } else {
            sound_stop_moby_voices(moby, 1);
            forget(vars);
        }
    }
}
