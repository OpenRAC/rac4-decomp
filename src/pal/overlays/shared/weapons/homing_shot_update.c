/* cflags: -mvu0-use-vf0-vf5 @divpad -malign-jumps=2 -malign-loops=2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u64 flags;
    u8 pad38[0x60];
    s32 collision;
    u8 pad9C[0x10];
    struct Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
    s16 classId;
} Moby;

typedef struct Vars {
    s32 frames;
    s32 f04;
    s32 owner;
    u8 pad0C[4];
    Moby *target;
    f32 f14;
    u8 pad18[8];
    f32 phase;
    f32 min_facing;
    f32 pitchRate;
    f32 yawRate;
    vu0_q goal;
    vu0_q velocity;
    u8 pad50[0x200];
    u8 trail[4];
} Vars;

typedef struct {
    u32 id;
    u8 pad4[0x14C];
    vu0_q speed;
    u8 pad160[0x246C];
    s32 state;
    u8 pad25D0[4];
    s32 state_type;
    u8 pad25D8[0x93C];
    s32 team;
} Player;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    u8 pad2C[4];
} Query;

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
} Hit;

extern Player *D_003660F8[];
extern Hit D_L01_00242440;
extern u8 draw_camera[4];
extern u8 draw_callbacks[4];
extern u32 D_00220C28;
extern s32 D_00220C20;
extern s32 D_0021EE54;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Query *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 timer_tick_pal(s32 *);
extern void moby_delete_pal(Moby *);
extern f32 rand_range_signed_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void damage_record_init_pal(Query *, Moby *, s32, vu0_q, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern Player *moby_get_guber(Moby *);
extern void shot_update_target_point(Moby *, Vars *);
extern void trail_update(void *, vu0_q, void *);
extern s32 path_is_at_least_length(void *, void *, f32);
extern s32 shot_resolve_hit(Moby *, Vars *);
extern void homing_shot_move(Moby *, Vars *);
extern void homing_shot_explode(Moby *, Vars *);
extern void homing_shot_draw_glow(void *);

static __inline__ s32 team_of(s32 index) {
    if (index >= 0) {
        Player *player = D_003660F8[index];
        index = player ? player->team : -1;
    } else {
        index = -1;
    }
    return index;
}

static __inline__ s32 hit_shot(Hit *hit) {
    Moby *moby = hit->moby;
    s32 found = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->classId == 0x186D || moby->classId == 0x10A9)) {
        found = 1;
    }
    return (u8)found;
}

static __inline__ Player *player_of(Moby *moby) {
    Player *object = moby_get_guber(moby);
    Player *player = 0;

    if (object != 0) {
        player = ((object->id & D_00220C28) >> D_00220C20) == 0 ? object : 0;
    }
    return player;
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q b, vu0_q a) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Updates a homing shot: moves it, tests its path for a hit and explodes it, and drops or turns
   it away when its target is gone or too far off its heading. Removes it after 250 frames. */
/* Updates a homing shot: moves it, tests its path for a hit, and lets it turn away when it has lost its target.
 * The do-while (0) keeps the two first loads behind the register saves; plain wording mixes them. */
void homing_shot_update(Moby *moby) {
    Query damage_query;
    vu0_q start;
    Vars *vars;

    do {
        start = moby->position;
        vars = moby->vars;
    } while (0);

    if (vars->target != 0) {
        Moby *target = vars->target;

        if (target->state == 0xFE) {
            vars->target = 0;
        } else if (target->state == 0xFD) {
            vars->target = 0;
        } else if ((target->flags & 0x2000200000000ULL) == 0x200000000ULL) {
            vars->target = 0;
        } else if (target->collision == 0) {
            vars->target = 0;
        }
    }
    switch (moby->state) {
    case 1:
    case 2: {
        vu0_q step;
        s32 hit;

        if (++vars->frames > 250) {
            moby_delete_pal(moby);
            return;
        }
        shot_update_target_point(moby, vars);
        homing_shot_move(moby, vars);
        step = vu0_resize_at(&vars->velocity, 1.5f);
        damage_record_init_pal(&damage_query, moby, D_0021EE54 == 1 ? 0x80801 : 0x80800, step, vars->f14);
        {
            vu0_q *from = &start;
            vu0_q *to = &moby->position;
            Moby *parent = moby->parent;
            Query *q = &damage_query;

            damage_query.f28 = vars->f04;
            player_mobys_restore_collision_except(team_of(vars->owner));
            hit = coll_test_line(from, to, 0x1000, parent, q);
        }
        if (hit) {
            if (hit_shot(&D_L01_00242440)) {
                Moby *other = D_L01_00242440.moby;

                if ((u8)(other->state ^ 3) == 0) {
                    func_00474368(other, 4, -1);
                }
            }
        }
        player_mobys_clear_collision();
        if (hit && shot_resolve_hit(moby, vars)) {
            homing_shot_explode(moby, vars);
            func_00474368(moby, 3, -1);
        } else if (moby->state != 2 && vars->phase >= 0.8f) {
            vu0_q to = vu0_sub_xyz(vars->goal, moby->position);
            f32 distance = length_of(to);
            vu0_q aim;

            aim = vu0_scale_xyz(to, vu0_float_x(1.0f / distance));
            if (vars->target != 0) {
                Player *player;

                if (distance > 24.0f) {
                    math_approach(&vars->min_facing, 0.7f, 0.024f);
                } else if (distance < 10.0f) {
                    vars->min_facing = 0.95f;
                } else {
                    vars->min_facing = lerp_float_pal(0.95f, 0.7f, (distance - 10.0f) / 14.0f);
                }
                player = player_of(vars->target);
                if (player != 0) {
                    if (player->state == 0x7D) {
                        vars->min_facing += 0.3f;
                    }
                    if (player->state_type == 4) {
                        vars->min_facing += 0.01f;
                    }
                    vars->min_facing += length_of(player->speed) / 0.16000001f * 0.001f;
                }
            } else {
                vars->min_facing = -0.1f;
            }
            if (dot(unit_of(vars->velocity), aim) < vars->min_facing) {
                if (vars->target != 0) {
                    vars->target = 0;
                } else {
                    vars->pitchRate = rand_range_signed_pal(0.00069813174f, 0.0034906587f);
                    vars->yawRate = rand_range_signed_pal(0.00069813174f, 0.0034906587f);
                    func_00474368(moby, 2, -1);
                }
            }
        }
        break;
    }
    case 3:
        if (timer_tick_pal(&vars->frames)) {
            if (path_is_at_least_length(draw_camera, vars->trail, 0.1f) == 0) {
                moby_delete_pal(moby);
                return;
            }
        }
        break;
    }
    trail_update(draw_camera, moby->position, vars->trail);
    callback_list_append_pal(draw_callbacks, homing_shot_draw_glow, moby);
}
