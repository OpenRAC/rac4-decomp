/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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

extern Player *hero_pointers[];
extern Moby *sphere_hit_mobys[];
extern Hit trace_result;
u8 flail_swing_hit = 0;
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern void player_mobys_clear_collision(void);
extern Body *moby_get_damage_vars(Moby *);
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

static __inline__ f32 dot_at(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1];
    saved[0] = vu0_sum_lo_xyz(vu0_mul(*a, *b), vu0_ones());
    return vu0_read_x(saved[0]);
}
static __inline__ f32 grown4(s32 n, f32 base) { return n * 0.3f + base; }
static __inline__ s32 target_owner(s32 *target) {
    s32 owner = *target;

    if (owner >= 0) {
        Player *player = hero_pointers[owner];

        owner = player != 0 ? player->owner : -1;
    } else {
        owner = -1;
    }
    return owner;
}


static __inline__ s32 strike(vu0_q *place, Moby *moby, f32 radius) {
    return coll_test_sphere(place, 0x1000, moby, 0, radius);
}

/* Hits every object around a place that lies in front of it, behind it or anywhere, except the player's own, with a push away from the player.
 * The do-while round the counter's first value gives the counter its place among the saved registers. */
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
    flail_swing_hit = count != 0;
    do {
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
                body = moby_get_damage_vars(hit);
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
                damage->push = vu0_resize_at(&way, 0.083333336f);
                extra = alpha_mod_installed_count(vars->player->inventory, 15, 4);
                if (extra > 0) {
                    damage->flags |= 0x20;
                    damage->power = power + extra;
                    damage->push = vu0_scale_xyz(damage->push, vu0_float_x(grown4(extra, 1.0f)));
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
