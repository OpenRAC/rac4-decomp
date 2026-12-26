/* cflags: -mvu0-use-vf0-vf3 -G16 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

typedef struct {
    s32 uid;
    s32 f4;
} Target;

struct Vars {
    u8 pad0[0x50];
    f32 health;
    u8 pad54[0x2F0 - 0x54];
    Target target;
    u8 pad2F8[0x314 - 0x2F8];
    s32 next_check;
    u8 pad318[0x31C - 0x318];
    s32 team;
    s32 guarded;
    u8 pad324[0x340 - 0x324];
    f32 reach_a;
    u8 pad344[0x348 - 0x344];
    Moby *shadow;
    f32 reach_b;
    u8 pad350[0x364 - 0x350];
    s32 wake;
};

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 link;
    u8 pad2D[0x30 - 0x2D];
    u8 draw;
    u8 pad31[0x60 - 0x31];
    s32 colour;
    u8 pad64[0xAC - 0x64];
    Vars *vars;
};

typedef struct {
    u8 pad0[0x3C];
    Moby *owner;
} Entry;

typedef struct {
    u8 pad0[0x20];
    Moby *source;
} Hit;

typedef struct {
    u8 pad0[0x10];
    Moby *(*body)(void *);
    u8 pad14[0x1C - 0x14];
    s32 (*blocks)(void *, s32);
} GuberMethods;

typedef struct {
    u8 pad0[0x14];
    GuberMethods *methods;
} Guber;

typedef struct {
    u8 pad0[0x5FC];
    f32 bonus[1];
} Scores;

extern s32 game_frame_count;
extern s32 null_guber_uid;
extern Scores match_player_stats;
extern Entry damage_queue[];
extern vu0_q zero_vector;
extern s32 level_game_time[];
extern s32 rand_below(s32);
extern s32 turret_event_pending_target(Moby *);
extern s32 turret_update_target(Moby *);
extern void turret_event_send_target(Moby *, s32);
extern s32 turret_find_enemy_target(Moby *, s32);
extern void gfx_put_draw_env_level(Moby *, u8 *);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void moby_resolve_hit_damage(Moby *, f32 *, Hit *);
extern Guber *moby_resolve_from_parents(Moby *);
extern void moby_flash_hit_tint(Moby *, u8 *);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32,
                          s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 sound_set_offset(s16, const vu0_q *);
extern void moby_set_state(Moby *, s32, s32);
extern s32 turret_destroyed_event_pending(Moby *);
extern void node_turret_send_destroyed(Moby *);

/* Whether two points are farther apart than a reach. */
static __inline__ s32 farther_than(vu0_q a, vu0_q b, f32 reach) {
    vu0_q saved[1];
    vu0_q delta = vu0_sub_xyz(a, b);
    saved[0] = vu0_sum_lo_xyz(vu0_mul(delta, delta), vu0_ones());
    return reach * reach < vu0_read_x(saved[0]);
}

/* The turret's think, run when the second argument is 0: now and then re-checks or picks a
   target, then applies pending damage and, at zero health, explodes. */
s32 turret_think(Moby *turret, s32 skip) {
    Vars *vars = turret->vars;
    Target *target = &vars->target;
    Hit *hit;
    f32 damage;
    f32 reduction;
    s32 now;
    s32 next;

    if (skip != 0) {
        return 0;
    }
    if (turret == 0 || turret->state == 0xFE || turret->state == 0xFD) {
        return 0;
    }
    if (vars->shadow != 0) {
        vars->shadow->colour = turret->colour;
    }
    if (target->f4 != 0) {
        return 0;
    }
    now = game_frame_count;
    if (vars->next_check < now && (now & 7) == (((s32)turret >> 8) & 7)) {
        next = rand_below(15) + 0x1E;
        vars->next_check = game_frame_count + next;
        if (turret_event_pending_target(turret) == 0) {
            if (vars->target.uid != null_guber_uid) {
                next = turret_update_target(turret);
                if (next != vars->target.uid) {
                    turret_event_send_target(turret, next);
                }
            } else {
                next = turret_find_enemy_target(turret, 0);
                if (next != vars->target.uid) {
                    turret_event_send_target(turret, next);
                }
            }
        }
    }
    if (turret->state == 0) {
        return 0;
    }
    gfx_put_draw_env_level(turret, (u8 *)vars + 0xE0);
    if (turret->link == 0xFF || (&damage_queue[turret->link])->owner != turret) {
        hit = 0;
    } else {
        hit = moby_damage_get(turret, 0x800, 0);
    }
    moby_resolve_hit_damage(turret, &damage, hit);
    if (hit != 0) {
    if (vars->team >= 0 && vars->team != 10) {
        reduction = match_player_stats.bonus[vars->team] * 0.7f;
    } else {
        reduction = 0.0f;
    }
    damage = damage - damage * reduction;
    if (hit->source != 0) {
        if (vars->health != 0.0f) {
            Guber *guber = moby_resolve_from_parents(hit->source);
            if (guber != 0 && vars->team != -2 && guber->methods->blocks(guber, vars->team) == 0) {
                s32 ok = 1;
                Moby *body = guber->methods->body(guber);
                if (vars->guarded != 0 && body != 0) {
                    f32 reach = vars->reach_b > vars->reach_a ? vars->reach_b : vars->reach_a;
                    if (farther_than(body->position, turret->position, reach)) {
                        ok = 0;
                    }
                }
                if (ok != 0) {
                    vars->health = vars->health - damage > 0.0f ? vars->health - damage : 0.0f;
                    moby_flash_hit_tint(turret, (u8 *)vars + 0xE0);
                }
            }
        }
        if (hit->source != 0 && vars->health == 0.0f) {
            if (camera_test_sphere(vu0_set_w(turret->position, vu0_w_const(0x4060)), turret->draw, 0) != -1) {
                s32 sound;
                vu0_q offset;
                explosion_spawn(turret->position, 0, 5, 5, 5, 5, 5, 0, 0.75f, 0.0f, 0.0f, 2.0f, 0, 1, 1, 0, 1, 1, 0x80800,
                              0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0,
                              0, zero_vector);
                moby_break_into_pieces(turret, 0x1F, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f,
                              1.0f, 0, 3, 0, 0);
                if (vars->guarded != 0) {
                    sound = sound_play_moby(1, 0, turret);
                } else {
                    sound = sound_play_moby(5, 0, turret);
                }
                { vu0_q xy = vu0_xy_const(0, 0); vu0_q zw = vu0_z_const(0x3F800000);
                offset = vu0_join(xy, zw); }
                sound_set_offset(sound, &offset);
            }
            moby_set_state(turret, 8, -1);
            vars->wake = level_game_time[0];
            if (turret_destroyed_event_pending(turret) == 0) {
                node_turret_send_destroyed(turret);
            }
        }
    }
    turret->link = 0xFF;
    }
    return 0;
}
