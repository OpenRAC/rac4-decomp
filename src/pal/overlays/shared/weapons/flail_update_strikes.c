/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

struct FlailVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x44 - 0x20];
    f32 frame;
    u8 pad48[0x54 - 0x48];
    u8 sequence;
    u8 pad55[0xAC - 0x55];
    struct FlailVars *vars;
    u8 padB0[8];
    s32 parent;
    u8 padBC[4];
    vu0_q fC0;
    u8 padD0[0x10];
    vu0_q up_direction;
} Moby;

typedef struct {
    u8 pad0[0x390];
    vu0_q f390;
} Target;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
    u8 pad30[0x25CC - 0x30];
    s32 state;
    u8 pad25D0[0x26E4 - 0x25D0];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[8];
    Target *target;
    u8 pad2F00[0x2FB0 - 0x2F00];
    f32 scale;
} Player;

typedef struct FlailVars {
    u8 pad0[0x310];
    vu0_q last;
    u8 pad320[9];
    u8 f329;
    u8 timer;
    u8 f32B;
    u8 pad32C[0x33C - 0x32C];
    Moby *tip_moby;
    u8 pad340[4];
    Player *owner;
    u8 pad348[0x370 - 0x348];
    f32 charge;
    u8 pad374[8];
    s16 attack_index;
    s16 f37E;
    u8 pad380[0x5F0 - 0x380];
    vu0_q f5F0;
} FlailVars;

typedef struct {
    vu0_q push;
    Moby *moby;
    u32 flags;
    u8 f18;
    u8 power;
    u8 pad1A[0x16];
} DamageRecord;

typedef struct {
    s32 pad0[6];
    f32 f18;
    s32 pad1C[7];
} Level;

typedef struct {
    u8 pad0[0x2F];
    u8 power;
} Item;

/* A point in memory of its own. */
typedef struct {
    vu0_q q;
} Place;

extern vu0_q collision_hit_point;
extern vu0_q coll_normal;
extern s32 game_frame_count;
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern void damage_record_init_pal(DamageRecord *, Moby *, s32, f32, vu0_q);
extern Item *func_0054A290__pal(s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);
extern void flail_spawn_hit_glow(vu0_q, vu0_q);
extern s32 timer_tick_byte(u8 *);
extern Level *alpha_mod_def_get_level(s32);
extern void flail_hit_in_radius(Moby *, vu0_q, vu0_q, f32, DamageRecord *, s32, s32, s32, f32);
extern void flail_strike_effects(Moby *, vu0_q, vu0_q);
extern s32 coll_line_if_near(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void func_L01_00453F00(Player *, vu0_q, vu0_q);

/* The z axis as a vector. */
static __inline__ vu0_q z_axis(void) {
    vu0_q v[1];

    v[0] = vu0_rotated_axis();
    return v[0];
}

/* A vector written through its address. */
static __inline__ void set_vec(vu0_q *out, vu0_q v) {
    *out = v;
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_vec(&r, v);
    vu0_normalize(&r);
    return r;
}

/* Distance of two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q away = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(away), vu0_ones()), saved));
}

/* Runs the player's melee weapon: builds its damage, finds what the tip touches, and strikes during the attack that plays. */
void flail_update_strikes(Moby *moby) {
    DamageRecord damage;
    vu0_q point, normal, forward, facing;
    s32 touched;
    FlailVars *vars = moby->vars;
    Player *player = vars->owner;
    s32 upgrades;
    f32 range;

    facing = forward = vu0_resize_copy(player->f20, 2.0f);
    if (player->state == 0x14) {
        damage_record_init_pal(&damage, moby, 0x801, weapon_get_level_value(vars->owner->inventory, 15, 1, vars->owner->scale), facing);
    } else {
        damage_record_init_pal(&damage, moby, 0x801, weapon_get_level_value(vars->owner->inventory, 15, 0, vars->owner->scale),
                      facing = forward); /* FAKEMATCH: facing has the value already; the second set keeps cse from joining the two variables, whose copy is an instruction. */
    }
    damage.power = func_0054A290__pal(15, 0)->power;
    if (weapon_get_omega_mod(vars->owner->inventory, 15) == 7) {
        damage.flags |= 0x80;
    }
    if (weapon_get_omega_mod(vars->owner->inventory, 15) == 8) {
        damage.flags |= 0x40;
    }
    if (weapon_get_omega_mod(vars->owner->inventory, 15) == 3) {
        damage.flags |= 0x800000;
    }
    if (weapon_get_omega_mod(vars->owner->inventory, 15) == 5) {
        damage.flags |= 0x400;
    }
    normal = z_axis();
    touched = 0;
    moby_joint_world_position_pal(vars->tip_moby, 0, &point);
    if (coll_sphere_push(&point, 1.0f, 0, moby->parent)) {
        vu0_q up, away, sparks;

        up = unit_of(coll_normal);
        touched = 1;
        normal = up;
        point = collision_hit_point;
        away = unit_of(vu0_sub_xyz(point, vars->last));
        sparks = unit_of(vu0_add_xyz(vu0_scale_xyz(away, vu0_const_x(0x40400000)), up));
        flail_spawn_hit_glow(point, sparks);
        vars->last = point;
        if (timer_tick_byte(&vars->timer) == 0) {
            range = vars->charge + 2.0f;
            upgrades = alpha_mod_installed_count(vars->owner->inventory, 15, 5);
            if (upgrades > 0) {
                Level level = *alpha_mod_def_get_level(5);

                range += level.f18 * upgrades;
            }
            flail_hit_in_radius(moby, vars->tip_moby->position, vu0_zero_r(), range, &damage, 1, 0, 0, 0.0f);
            vars->charge += 0.32000002f;
        }
    }
    switch (vars->owner->moby->sequence) {
    case 0x30: {
        s32 first = vars->attack_index == 4;
        s32 second = vars->attack_index == 0x11;
        s32 third = vars->attack_index == 0xC;

        if (first || second || third) {
            vu0_q way;

            range = 7.0f;
            if (first) {
                range = 3.0f;
            }
            upgrades = alpha_mod_installed_count(vars->owner->inventory, 15, 5);
            if (upgrades > 0) {
                Level level = *alpha_mod_def_get_level(5);

                range += level.f18 * upgrades;
            }
            way = vars->owner->target->f390;
            flail_hit_in_radius(moby, vu0_add_xyz(player->moby->position, vu0_resize_at(&player->moby->up_direction, 1.15f)),
                              way, range, &damage, first, second, third, 0.0f);
        }
        break;
    }
    case 0x32: {
        s32 first = vars->attack_index == 5;

        if ((game_frame_count & 7) == 0 || first) {
            vu0_q way;

            range = 6.0f;
            upgrades = alpha_mod_installed_count(vars->owner->inventory, 15, 5);
            if (upgrades > 0) {
                Level level = *alpha_mod_def_get_level(5);

                range += level.f18 * upgrades;
            }
            way = unit_of(vu0_sub_xyz(vars->tip_moby->position, moby->position));
            flail_hit_in_radius(moby, vu0_add_xyz(player->moby->position, vu0_resize_at(&player->moby->up_direction, 1.15f)),
                              way, range, &damage, 0, 1, 0, 0.25f);
        }
        break;
    }
    case 0x33:
        if (vars->f329 || vars->owner->moby->frame <= 13.0f || !touched) {
            break;
        }
        {
            vu0_q ray, step, end, way;
            Place start;

            start.q = player->moby->position;
            step = vu0_resize_at(&player->moby->up_direction, 1.15f);
            start.q = vu0_add_xyz(start.q, step);
            ray = vu0_sub_xyz(point, start.q);
            end = vu0_add_xyz(vu0_scale_xyz(ray, vu0_const_x(0x3F000000)), start.q);
            way = unit_of(ray);
            if (coll_line_if_near(&start.q, &end, 2, moby, 0)) {
                end = collision_hit_point;
                end = vu0_add_xyz(end, vu0_scale_xyz(way, vu0_const_x(0xBDCCCCCD)));
            }
            range = 4.0f;
            upgrades = alpha_mod_installed_count(vars->owner->inventory, 15, 5);
            if (upgrades > 0) {
                Level level = *alpha_mod_def_get_level(5);

                range += level.f18 * upgrades;
            }
            flail_hit_in_radius(moby, end, way, range, &damage, 1, 0, 0, 0.0f);
            flail_strike_effects(moby, point, normal);
            if (vars->f37E) {
                func_L01_00453F00(vars->owner, point, moby->fC0);
            }
        }
        break;
    case 0x2B:
        if (vars->owner->moby->frame <= 8.0f || !touched) {
            break;
        }
        {
            vu0_q ray, step, end, way;
            Place start;

            if (vars->f32B && distance(vars->f5F0, point) < 2.0f) {
                vars->f5F0 = point;
                break;
            }
            if (vars->f32B && vars->owner->moby->frame <= 13.0f) {
                break;
            }
            vars->f32B++;
            vars->f5F0 = point;
            start.q = player->moby->position;
            step = vu0_resize_at(&player->moby->up_direction, 1.15f);
            start.q = vu0_add_xyz(start.q, step);
            ray = vu0_sub_xyz(point, start.q);
            end = vu0_add_xyz(vu0_scale_xyz(ray, vu0_const_x(0x3F000000)), start.q);
            way = unit_of(ray);
            if (coll_line_if_near(&start.q, &end, 2, moby, 0)) {
                end = collision_hit_point;
                end = vu0_add_xyz(end, vu0_scale_xyz(way, vu0_const_x(0xBDCCCCCD)));
            }
            range = 4.0f;
            upgrades = alpha_mod_installed_count(vars->owner->inventory, 15, 5);
            if (upgrades > 0) {
                Level level = *alpha_mod_def_get_level(5);

                range += level.f18 * upgrades;
            }
            flail_hit_in_radius(moby, end, way, range, &damage, 1, 0, 0, 0.0f);
            flail_strike_effects(moby, point, normal);
            if (vars->f37E) {
                func_L01_00453F00(vars->owner, point, moby->fC0);
            }
        }
        break;
    }
}
