/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x26E4 - 0xB0];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    struct Moby *moby;
    u8 pad2EF4[0x1C];
    s32 target;
    s32 owner;
} Player;

typedef struct {
    u8 pad0[0x344];
    Player *player;
} Vars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x30];
    vu0_q velocity;
} Moby;

typedef struct {
    u8 pad0[0x14];
    f32 speed;
} Body;

typedef struct {
    vu0_q push;
    Moby *moby;
    u32 flags;
    u8 f18;
    u8 power;
} FlailDamageRecord;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

extern Player *D_L01_003660F8[];
extern Moby *sphere_hit_mobys[];
extern Hit trace_result;
u8 flail_swing_hit_l01 = 0;
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern void player_mobys_clear_collision(void);
extern Body *moby_get_damage_vars_pal(Moby *);
extern s32 coll_line_if_near(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern void moby_damage_queue(Moby *, FlailDamageRecord *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The dot product of two vectors. */
static __inline__ f32 dot_at(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(*a, *b), vu0_ones());
    return vu0_read_x(saved[0]);
}
/* A factor that grows by 0.3 with every level. */
static __inline__ f32 grown(s32 levels, f32 base) {
    return levels * 0.3f + base;
}

/* The owner of the player that a target index names, or -1. */
static __inline__ s32 target_owner(s32 *target) {
    s32 owner = *target;

    if (owner >= 0) {
        Player *player = D_L01_003660F8[owner];

        owner = player != 0 ? player->owner : -1;
    } else {
        owner = -1;
    }
    return owner;
}

/* Lists the objects within a radius of a place; returns their number. */
static __inline__ s32 strike(vu0_q *place, Moby *moby, f32 radius) {
    return coll_test_sphere(place, 0x1000, moby, 0, radius);
}

/* Hits every object around a place that lies in front of it, behind it or anywhere, except the player's own, with a push away from the player. */
void flail_hit_in_radius(Moby *moby, vu0_q position, vu0_q direction, f32 radius, FlailDamageRecord *damage, s32 all, s32 front, s32 back, f32 limit) {
    vu0_q *from = &position;
    Vars *vars = moby->vars;
    s64 count;
    s32 i;
    u8 power;

    player_mobys_restore_collision_except(target_owner(&vars->player->target));
    count = strike(&position, moby, radius);
    player_mobys_clear_collision();
    power = damage->power;
    flail_swing_hit_l01 = count != 0;
    do { /* weight only: raises the counter's place in the register order; no plain wording gives the disc's $s3 */
        i = 0;
    } while (0);
    for (; i < count; i++) {
        Moby *hit = sphere_hit_mobys[i];

        if (hit != vars->player->moby) {
            vu0_q way = unit_of(vu0_sub_xyz(hit->position, vars->player->position));
            f32 facing = dot_at(&way, &direction);
            Body *body;
            vu0_q end;
            s32 extra;

            if (all || (front && facing > limit) || (back && facing <= limit)) {
                body = moby_get_damage_vars_pal(hit);
                if (body != 0) {
                    vu0_q step = hit->velocity;

                    step = vu0_resize_at(&step, body->speed);
                    end = vu0_add_xyz(hit->position, step);
                } else {
                    end = hit->position;
                }
                if (coll_line_if_near(from, &end, 0x1002, moby, 0) && trace_result.moby != hit) {
                    continue;
                }
                damage->push = vu0_resize_at(&way, 0.10000001f);
                extra = alpha_mod_installed_count(vars->player->inventory, 15, 4);
                if (extra > 0) {
                    damage->flags |= 0x20;
                    damage->power = power + extra;
                    damage->push = vu0_scale_xyz(damage->push, vu0_float_x(grown(extra, 1.0f)));
                }
                if (weapon_get_omega_mod(vars->player->inventory, 15) == 3) {
                    damage->flags |= 0x800000;
                }
                if (weapon_get_omega_mod(vars->player->inventory, 15) == 7) {
                    damage->flags |= 0x80;
                }
                if (weapon_get_omega_mod(vars->player->inventory, 15) == 8) {
                    damage->flags |= 0x40;
                }
                if (weapon_get_omega_mod(vars->player->inventory, 15) == 6) {
                    damage->flags |= 0x100;
                }
                if (weapon_get_omega_mod(vars->player->inventory, 15) == 5) {
                    damage->flags |= 0x400;
                }
                moby_damage_queue(hit, damage);
            }
        }
    }
}
