/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 index;
} Player;

typedef struct {
    vu0_q direction, bounce;
    u8 pad20[4];
    f32 damage;
    s32 flags;
    u8 pad2C[4];
    Player *owner;
    u8 state, still;
    u8 pad36[4];
    u8 landed, bounces;
    f32 push;
    u8 pad40[0x10];
    vu0_q contact, last, start;
    s32 step;
    u8 pad84[0x90 - 0x84];
    s32 ricochet_count;
    s32 hit_player;
    Moby *ignored_moby;
} Vars;

typedef struct {
    u8 pad00[0x46];
    u8 kind;
} MobyClass;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[4];
    MobyClass *class;
    u8 pad28[4];
    u8 surface;
    u8 pad2D[0xAC - 0x2D];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    u16 kind;
};

typedef struct {
    vu0_q direction;
    void *source;
    s32 flags;
    u8 b18, level;
    u16 kind;
    f32 damage;
    s32 pad20[4];
} BouncingShotDamageRecord;

typedef struct {
    u8 pad00[0x2F];
    u8 level;
} Item;

typedef struct {
    s32 pad0[6];
    f32 blast_radius_per_mod;
    s32 pad1C[7];
} Level;

typedef struct {
    u8 pad000[0x104];
    s32 hits[20];
    s32 misses[20];
    u8 pad1A4[0x2A0 - 0x1A4];
} Stats;

extern Stats hero_stats[];
extern s32 multiplayer_match_mode;
f32 damage_bonus_per_mod = 0.4f;
/* What the last trace hit. */
typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[0x34];
} Hit;

extern Hit trace_result;

extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern vu0_q straight_shot_pick_direction(Moby *, vu0_q);
extern void shot_predict_impact(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void damage_record_init_pal(BouncingShotDamageRecord *, Moby *, s32, vu0_q, f32);
extern Item *func_0054A290__pal(s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void moby_damage_queue(Moby *, BouncingShotDamageRecord *);
extern void sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern Level *alpha_mod_def_get_level(s32);
extern s32 explosion_spawn_preset(vu0_q *, f32, f32, s32, Moby *, Moby *);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, BouncingShotDamageRecord *);

/* Whether a shot may hit something: anything but the moby that fired it. */
static __inline__ s32 is_hit(Moby *moby, Moby *target) {
    s32 hit = 0;

    if (target == 0 || target != moby->parent) {
        hit = 1;
    }
    return hit;
}

/* The kind of a moby's class, 0 without a class. */
static __inline__ s32 class_kind(Moby *moby) {
    s32 kind = 0;

    if (moby != 0 && moby->class != 0) {
        kind = moby->class->kind;
    }
    return kind;
}

/* Counts a hit or a miss of the second weapon for one of the first two players. */
static __inline__ void count_hit(s32 index, s32 weapon) {
    if (index < 2) {
        hero_stats[index].hits[weapon]++;
    }
}

static __inline__ void count_miss(s32 index, s32 weapon) {
    if (index < 2) {
        hero_stats[index].misses[weapon]++;
    }
}

/* The sound of a shot on something that has none of its own. */
static __inline__ void impact_sound(Moby *moby) {
    if (trace_result.moby == 0 || trace_result.moby->surface == 0xFF) {
        sound_play_class_on_moby_pal(0, 0, moby, 0x1095);
    }
}

/* A shot reaches a point: it bounces off the ground while it may, otherwise it hurts what it hit, with the
 * damage and the blast of its owner's upgrades. */
void bouncing_shot_impact(Moby *moby, vu0_q hit_point, Moby *target, f32 hit_radius) {
    Vars *vars = moby->vars;

    if (!(u8)is_hit(moby, target)) {
        return;
    }
    if (vars->bounces != 0 && target == 0) {
        vars->ricochet_count++;
        vars->bounces++;
        vars->direction = vector_reflect_off_plane(vars->direction, vars->bounce);
        moby->pos = vu0_add_xyz(vars->contact, vu0_scale_xyz(vars->bounce, vu0_const_x(0x3C23D70A)));
        vars->direction = straight_shot_pick_direction(moby, vars->direction);
        vars->start = moby->pos;
        vars->last = moby->pos;
        vars->state = (vars->step * 5 + 2) / 6 + 10;
        vars->still = 0;
        shot_predict_impact(moby);
    } else if (vars->landed == 0) {
        BouncingShotDamageRecord damage;
        vu0_q push;
        s32 power, blast;

        moby->pos = hit_point;
        func_00474368(moby, 1, -1);
        push = vu0_scale_xyz(vars->direction, vu0_load_x(vars->push));
        push = vu0_scale_xyz(push, vu0_const_x(0x3F000000));
        push = vu0_set_w(push, vu0_w_bits(0x45AFDF66));
        damage_record_init_pal(&damage, moby, vars->flags, push, vars->damage);
        damage.b18 = 0;
        damage.level = func_0054A290__pal(2, 0)->level;
        damage.kind = moby->kind;
        if (weapon_get_omega_mod(vars->owner->inventory, 2) == 3) {
            damage.flags |= 0x800000;
        }
        if (weapon_get_omega_mod(vars->owner->inventory, 2) == 7) {
            damage.flags |= 0x80;
        }
        if (weapon_get_omega_mod(vars->owner->inventory, 2) == 8) {
            damage.flags |= 0x40;
        }
        if (weapon_get_omega_mod(vars->owner->inventory, 2) == 6) {
            damage.flags |= 0x100;
        }
        if (weapon_get_omega_mod(vars->owner->inventory, 2) == 5) {
            damage.flags |= 0x400;
        }
        power = alpha_mod_installed_count(vars->owner->inventory, 2, 4);
        if (power > 0) {
            damage.flags |= 0x20;
            damage.level += power;
            damage.direction = vu0_scale_xyz(damage.direction, vu0_float_x(power * damage_bonus_per_mod + 1.0f));
        }
        vars->hit_player = 0;
        if (target != 0 && target != vars->ignored_moby) {
            s32 kind = class_kind(target);

            if (kind == 5 || kind == 9 || kind == 0x16) {
                vars->hit_player = 1;
            }
            if (multiplayer_match_mode != 1) {
                count_hit(vars->owner->index, 2);
            }
            moby_damage_queue(target, &damage);
            impact_sound(moby);
        }
        blast = alpha_mod_installed_count(vars->owner->inventory, 2, 5);
        if (blast > 0) {
            Level level = *alpha_mod_def_get_level(5);

            explosion_spawn_preset(&hit_point, hit_radius + level.blast_radius_per_mod * blast, damage.damage * 0.5f, damage.flags, moby, target);
        } else if (target == 0) {
            if (multiplayer_match_mode != 1) {
                count_miss(vars->owner->index, 2);
            }
            coll_test_sphere(&hit_point, hit_radius, 1, vars->ignored_moby, &damage);
            impact_sound(moby);
        }
        if (vars->hit_player != 0) {
            vars->ignored_moby = trace_result.moby;
        }
    }
}
