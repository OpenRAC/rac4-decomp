/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x10];
    s32 player;
    s32 f14;
    s32 amount;
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 count;
    s16 lifetime_timer;
    u8 pad22[0x12];
    f32 speed;
    s32 f38[2];
    void *particles[8];
    u8 pad60[0x10];
    vu0_q place;
} HealUnitVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x6A - 0x21];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    HealUnitVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 flags;
};

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x40];
    vu0_q middle;
    u8 pad100[0x2E20 - 0x100];
    f32 health;
    u8 pad2E24[0x2EBC - 0x2E24];
    s32 tint[13];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 index;
    u8 pad2F14[0x10];
    f32 max_health;
} Player;

typedef struct {
    s32 healed;
    u8 pad04[0x29C];
} Stats;

extern Moby *main_heal_unit;
extern Stats hero_stats[];
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 multiplayer_match_mode[1];
s32 pending_heal_total[1] = {0};

extern void heal_unit_init(Moby *);
extern void heal_unit_release(Moby *);
extern void heal_unit_stick_to_ground(Moby *);
extern void heal_unit_turn_points(Moby *);
extern s32 heal_unit_sees_player(Moby *, Player *);
extern s32 heal_unit_get_heal_amount(Moby *);
extern void heal_unit_update_trails(Moby *);
extern s32 zone_point_is_in_current_zone(vu0_q);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern s32 timer_tick_short(s16 *);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void moby_set_tint(Moby *, s32, s32, s32 *);
extern vu0_q gravity_move_point(vu0_q, vu0_q, f32);
extern s32 moby_get_random_volume_points(Moby *, vu0_q *, s32, s32);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);
extern Player *local_hero_get(s32);

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(a, b);

    v = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());
    saved[0] = v;
    return vu0_read_x(v);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* A number, or 0 if it is negative. */
static __inline__ s32 at_least_0(s32 x) {
    return x >= 0 ? x : 0;
}

/* A quarter of a vector. */
static __inline__ vu0_q quarter_of(vu0_q v) {
    return vu0_scale_xyz(v, vu0_lit_x(0.25f));
}

/* x, kept between low and high. */
static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    x = x > high ? high : x;
    return x < low ? low : x;
}

/* Whether a moby is in its state for the first time. */
static __inline__ s32 enter(Moby *moby) {
    s32 first = !(moby->flags & 1);

    if (first) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* Moves a moby towards a point, faster and faster. */
static __inline__ void approach(Moby *moby, HealUnitVars *vars, vu0_q target) {
    vu0_q way = vu0_sub_xyz(target, vars->place);
    f32 far = length_of(way);

    math_approach(&vars->speed, 0.5f, 1.0f / 180.0f);
    vars->speed = clamp(vars->speed, 0.0f, far);
    way = vu0_scale_xyz(way, vu0_float_x(vars->speed / far));
    moby->position = vu0_add_xyz(moby->position, way);
    vars->place = gravity_move_point(moby->position, moby->position, -0.5f);
}

/* The one of 16 frames in which a moby looks around. */
static __inline__ s32 turn_of(Moby *moby) {
    return ((s32)moby >> 8) & 15;
}

/* Sets the last lane of a vector. */
static __inline__ void put_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* Takes what has been given off the sum that all units have promised. */
static __inline__ void settle(HealUnitVars *vars) {
    pending_heal_total[0] = at_least_0(pending_heal_total[0] - vars->amount);
    vars->amount = 0;
}

/* Heals a player. */
static __inline__ void heal(Player *player, s32 amount) {
    f32 sum = player->health + amount;

    player->health = sum < player->max_health ? sum : player->max_health;
}

/* A repair unit that lies on the ground: it waits for a hurt player nearby, flies there and heals the player. It goes away
   with the object that made it or when its time is up. The empty loop is the constructor of the 32 points, which has
   nothing to do. */
void heal_unit_update(Moby *moby) {
    HealUnitVars *vars = moby->vars;
    HealUnitVars *main_vars = NULL;

    if (main_heal_unit != NULL && main_heal_unit->state != 0xFE && main_heal_unit->state != 0xFD && main_heal_unit->class_id == 0x189A) {
        main_vars = main_heal_unit->vars;
    } else {
        main_heal_unit = NULL;
    }
    if (moby->state == 0) {
        heal_unit_init(moby);
    } else if (main_vars == NULL) {
        heal_unit_release(moby);
        return;
    }
    if (main_heal_unit == moby) {
        heal_unit_turn_points(moby);
    }
    switch (moby->state) {
        case 1: {
            s32 player = -1;

            heal_unit_stick_to_ground(moby);
            if (moby->state == 1 && main_vars != NULL
                && (vars->particles[0] != 0 || vars->particles[1] != 0 || vars->particles[2] != 0 || vars->particles[3] != 0
                    || vars->particles[4] != 0 || vars->particles[5] != 0 || vars->particles[6] != 0 || vars->particles[7] != 0)
                && (multiplayer_match_mode[0] != 1 || moby->timer >= 8) && (game_frame_count & 15) == turn_of(moby)) {
                f32 best = 101.0f;
                s32 i;

                for (i = 0; i < hero_count_ptr[0]; i++) {
                    Player *p = local_hero_get(i);
                    f32 d = distance2(moby->position, p->position);

                    if (p != NULL && p->health > 0.0f && p->health + pending_heal_total[0] < p->max_health && d <= best
                        && heal_unit_sees_player(moby, p)) {
                        best = d;
                        player = i;
                    }
                }
            }
            if (player >= 0) {
                vars->player = player;
                vars->amount = heal_unit_get_heal_amount(moby);
                pending_heal_total[0] += vars->amount;
                moby_set_state(moby, 2, -1);
            }
            heal_unit_update_trails(moby);
            if (timer_tick_short(&vars->lifetime_timer)) {
                heal_unit_release(moby);
                return;
            }
            break;
        }
        case 2: {
            Player *player;

            if (enter(moby)) {
                vars->speed = 0.0f;
            }
            heal_unit_update_trails(moby);
            player = local_hero_get(vars->player);
            if (player == NULL) {
                break;
            }
            approach(moby, vars, player->middle);
            if (distance2(player->middle, vars->place) < 0.1f * 0.1f) {
                if (vars->amount > 0) {
                    vu0_q points[32], from, to;
                    f32 old;
                    s32 n;

                    for (n = 31; n != -1; n--) {
                    }
                    if (moby_get_random_volume_points(player->moby, points, 32, -1)) {
                        s32 k;

                        for (k = 0; k < 32; k++) {
                            vu0_q way = vu0_sub_xyz(*(points + k), player->middle);
                            f32 speed = rand_range(1.0f, 3.0f) * (1.0f / 60.0f);

                            from = vu0_resize_at(&way, speed);
                            to = quarter_of(from);
                            to = vu0_add_z(to, vu0_lit_x(-0.06666667f));
                            put_w(&from, rand_range(0.1f, 0.2f));
                            put_w(&to, vec_w(from) * 2.0f);
                            particle_spawn_type2(&points[k], &from, &to, 0xF0707080, 0x707080, 10, 20, 20, 0x10019);
                        }
                    }
                    old = player->health;
                    if (old > 0.0f) {
                        heal(player, vars->amount);
                    }
                    settle(vars);
                    if (multiplayer_match_mode[0] != 1) {
                        s32 gained = player->health - old;

                        if (player->index < 2) {
                            hero_stats[player->index].healed += gained;
                        }
                    }
                    moby_set_tint(player->moby, 1, 0xF0707080, player->tint);
                    if (vars->f1D) {
                        sound_play_class_on_moby(1, 0x20, moby, 0x200);
                    } else {
                        sound_play_class_on_moby(1, 0x20, moby, 0x1F5);
                    }
                }
                heal_unit_release(moby);
                return;
            }
            break;
        }
        case 3:
            break;
        case 4:
            if ((game_frame_count & 15) == turn_of(moby) && zone_point_is_in_current_zone(moby->position)) {
                moby_set_state(moby, 1, -1);
            }
            break;
    }
    if (moby->timer < 0xFFFF) {
        moby->timer++;
    }
}
