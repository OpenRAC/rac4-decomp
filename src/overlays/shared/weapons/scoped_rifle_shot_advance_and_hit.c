/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x266D];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 damage_multiplier;
} Player;

typedef struct {
    vu0_q direction;
    u8 pad10[0x41 - 0x10];
    u8 f41;
    u8 pad42[0x49 - 0x42];
    u8 f49;
    u8 pad4A;
    u8 f4B;
    u8 pad4C[0x64 - 0x4C];
    Player *player;
    Moby *f68;
} ScopedShotVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xAC - 0x21];
    ScopedShotVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 cls;
};

typedef struct {
    vu0_q push;
    Moby *source_moby;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 source_class;
    f32 amount;
    s32 f20;
} DamageRecord;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
} TraceResult;

typedef struct {
    u32 id;
} Guber;

typedef struct {
    u8 pad0[0x2F];
    u8 f2F;
} WeaponDef;

typedef struct {
    u8 pad0[0x104];
    s32 hits[20];
    s32 misses[83];
} Stats;

extern Stats hero_stats[];
extern s32 multiplayer_match_mode;
extern u32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern f32 damage_bonus_per_mod;
extern TraceResult trace_result;
extern Player *hero_pointers[];
extern vu0_q shot_line_hit_points[];
extern Moby *shot_line_hit_mobys[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, DamageRecord *);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, f32, vu0_q, vu0_q);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern Guber *moby_get_guber(Moby *);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern WeaponDef *weapon_def_get(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 moby_has_collision(Moby *);
extern s32 shot_find_mobys_on_line(Moby *, vu0_q, vu0_q);
extern void scoped_rifle_shot_hit(Moby *, vu0_q *);
extern void scoped_rifle_send_hit(Moby *, Moby *);
extern void scoped_rifle_shot_explode(Moby *, vu0_q);

typedef struct {
    vu0_q q;
} Point;

/* The team of a player, -1 if there is none. */
static __inline__ s32 team_of(s32 index) {
    if (index >= 0) {
        Player *player = hero_pointers[index];

        index = player ? player->team : -1;
    } else {
        index = -1;
    }
    return index;
}

/* The player that an object belongs to, 0 for none. */
static __inline__ Guber *player_of(Moby *moby) {
    Guber *object = moby_get_guber(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->id & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? object : 0;
    }
    return player;
}

/* Whether the last hit was on one of the switches that a shot sets off. */
static __inline__ s32 on_switch(TraceResult *hit) {
    Moby *moby = hit->moby;
    s32 valid = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->cls == 0x186D || moby->cls == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for something between two points and sets it off when it is a switch. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 player) {
    s32 hit;

    player_mobys_restore_collision_except(team_of(player));
    hit = coll_test_line(from, to, 2, 0, 0);
    if (hit) {
        if (on_switch(&trace_result)) {
            Moby *other = trace_result.moby;

            if ((u8)(other->state ^ 3) == 0) {
                moby_set_state(other, 4, -1);
            }
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Where the last hit was. */
static __inline__ vu0_q *hit_point(void) {
    return &trace_result.point;
}

/* Counts a shot that hit. */
static __inline__ void count_hit(s32 player, s32 weapon) {
    if (player < 2) {
        hero_stats[player].hits[weapon]++;
    }
}

/* Counts a shot that missed. */
static __inline__ void count_miss(s32 player, s32 weapon) {
    if (player < 2) {
        hero_stats[player].misses[weapon]++;
    }
}

/* Moves a shot from a point to where the moby is now and lets it hit what is on the way: every moby along the line, or
 * online only the first one. Returns whether the shot ends here. */
s32 scoped_rifle_shot_advance_and_hit(Moby *moby, vu0_q *start) {
    ScopedShotVars *vars = moby->vars;
    DamageRecord damage;
    vu0_q path;
    vu0_q way;
    Point from;
    Point to;
    DamageRecord *query;
    vu0_q place;
    s32 flags;
    s32 power;

    damage.source_moby = moby;
    damage.flags = 0x801;
    if (vars->f41 != 0) {
        damage.flags = 0x2000801;
    }
    damage.amount = weapon_get_level_value(vars->player->inventory, 5, 0, vars->player->damage_multiplier);
    damage.f20 = 1;
    damage.push = vars->direction;
    vu0_normalize(&damage.push);
    damage.push = vu0_set_w(damage.push, vu0_w_bits(0x45AFDF66));
    damage.f18 = 1;
    damage.f19 = weapon_def_get(5, 0)->f2F;
    damage.source_class = moby->cls;
    power = alpha_mod_installed_count(vars->player->inventory, 5, 4);
    if (power > 0) {
        damage.flags |= 0x20;
        damage.f19 += power;
        damage.push = vu0_scale_xyz(damage.push, vu0_float_x(power * damage_bonus_per_mod + 1.0f));
    }
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 3) {
        damage.flags |= 0x800000;
    }
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 7) {
        damage.flags |= 0x80;
    }
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 8) {
        damage.flags |= 0x40;
    }
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 6) {
        damage.flags |= 0x100;
    }
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 5) {
        damage.flags |= 0x400;
    }
    place = moby->pos;
    query = 0;
    player_mobys_restore_collision_except(vars->player->team);
    if (vars->f49 != 0) {
        query = &damage;
    }
    path = vu0_sub_xyz(place, *start);
    vu0_normalize(&path);
    from.q = *start;
    to.q = moby->pos;
    way = path;
    flags = 0x801;
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 3) {
        flags = 0x800801;
    }
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 7) {
        flags |= 0x80;
    }
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 8) {
        flags |= 0x40;
    }
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 6) {
        flags |= 0x100;
    }
    if (weapon_get_omega_mod(vars->player->inventory, 5) == 5) {
        flags |= 0x400;
    }
    if (multiplayer_match_mode != 1) {
        s32 stopped = 0;
        s32 hit;
        s32 count;
        s32 i;
        vu0_q kept;

        hit = trace(&from.q, &to.q, vars->player->player_index);
        if (hit || (coll_test_line(&from.q, &to.q, 1, 0, 0) && trace_result.moby != 0 && trace_result.moby->state != 0xFE &&
                    trace_result.moby->state != 0xFD && (trace_result.moby->cls == 0x2108 || trace_result.moby->cls == 0x2092))) {
            to.q = moby->pos = *hit_point();
            stopped = 1;
            scoped_rifle_shot_explode(moby, way);
            scoped_rifle_shot_hit(moby, &to.q);
        }
        kept = moby->pos;
        count = shot_find_mobys_on_line(moby, from.q, to.q);
        for (i = 0; i < count; i++) {
            Moby *target = shot_line_hit_mobys[i];

            moby->pos = shot_line_hit_points[i];
            if (target == vars->player->moby) {
                continue;
            }
            if (target != vars->f68 && vars->player->is_local == 0 && !moby_has_collision(target) &&
                (vars->f68 != 0 || player_of(target))) {
                continue;
            }
            moby_get_guber(target);
            if (vars->player != 0 && vars->player->is_local != 0 && vars->f49 != 0 && vars->f4B == 0) {
                scoped_rifle_send_hit(moby, target);
            }
            if (vars->f68 == 0 && vars->player->is_local == 0 && target != 0) {
                f32 strength = weapon_get_level_value(vars->player->inventory, 5, 0, vars->player->damage_multiplier);

                moby_damage_queue_hit(target, moby, flags, strength, moby->pos, damage.push);
            }
            moby_damage_queue_hit(target, moby, damage.flags, damage.amount, moby->pos, damage.push);
            scoped_rifle_shot_explode(moby, way);
        }
        if (multiplayer_match_mode != 1) {
            if (count != 0) {
                count_hit(vars->player->player_index, 5);
            } else {
                count_miss(vars->player->player_index, 5);
            }
        }
        player_mobys_clear_collision();
        moby->pos = kept;
        if (stopped) {
            return 1;
        }
    } else if (coll_test_line(&from.q, &to.q, 0, vars->player->moby, query)) {
        if (trace_result.moby == 0 || trace_result.moby == vars->f68 || vars->player->is_local != 0 ||
            moby_has_collision(trace_result.moby) || (vars->f68 == 0 && !player_of(trace_result.moby))) {
            vu0_q point = *hit_point();
            vu0_q spot;
            vu0_q back = point;
            s32 is_player;

            point = vu0_add_xyz(point, vu0_scale_xyz(way, vu0_lit_x(0.5f)));
            back = vu0_add_xyz(back, vu0_scale_xyz(way, vu0_lit_x(-0.25f)));
            moby->pos = point;
            spot = back;
            is_player = player_of(trace_result.moby) != 0;
            if (vars->player != 0 && vars->player->is_local != 0 && vars->f49 != 0 && vars->f4B == 0) {
                scoped_rifle_send_hit(moby, trace_result.moby);
            }
            if (vars->f68 == 0 && vars->player->is_local == 0 && trace_result.moby != 0) {
                f32 strength = weapon_get_level_value(vars->player->inventory, 5, 0, vars->player->damage_multiplier);

                moby_damage_queue_hit(trace_result.moby, moby, flags, strength, trace_result.point, damage.push);
                if (multiplayer_match_mode != 1) {
                    count_hit(vars->player->player_index, 5);
                }
            } else {
                count_miss(vars->player->player_index, 5);
            }
            scoped_rifle_shot_explode(moby, way);
            scoped_rifle_shot_hit(moby, &spot);
            player_mobys_clear_collision();
            if (!is_player) {
                sound_play_moby(0, 0, moby);
            }
            return 1;
        }
    }
    player_mobys_clear_collision();
    return 0;
}
