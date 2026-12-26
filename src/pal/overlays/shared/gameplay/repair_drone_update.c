/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    s16 player;
    s16 vehicle;
    s32 f4;
    s32 amount;
    s32 fC;
    s32 f10;
    f32 speed;
    s32 f18[2];
    void *particles[8];
    vu0_q f40;
    vu0_q place;
} RepairDroneVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x67 - 0x21];
    u8 f67;
    u8 pad68[2];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    RepairDroneVars *vars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[2];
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
    u8 pad2F28[0x31F0 - 0x2F28];
} Player;

typedef struct {
    u8 pad000[0x2B0];
    Moby *moby;
    s32 f2B4;
    s32 driver;
    s32 passenger;
    u8 pad2C0[0x28];
    f32 health;
    f32 max_health;
} Vehicle;

typedef struct {
    s32 healed;
    u8 pad04[0x29C];
} Stats;

typedef struct {
    u8 pad0[0x247A4];
    u16 f247A4;
} World;

extern Moby *repair_drone_leader;
extern World message_records;
extern Player *D_003660F8__pal[];
extern Player hero_list_full[];
extern Stats hero_stats[];
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
extern s32 D_0021E8A4__pal;
s32 repair_promised_hero_health[1] = {0};
s32 repair_promised_vehicle_health[1] = {0};

extern void repair_drone_init(Moby *);
extern void repair_drone_release(Moby *);
extern void repair_drone_stick_to_ground(Moby *);
extern void repair_drone_rotate_orbit_points(void);
extern s32 repair_drone_can_see_hero(Moby *, Player *);
extern s32 repair_drone_can_see_vehicle(Moby *, Vehicle *);
extern s32 repair_drone_hero_heal_amount(Moby *);
extern s32 repair_drone_vehicle_heal_amount(Moby *);
extern void repair_drone_update_particles(Moby *);
extern s32 zone_point_is_in_current_zone(vu0_q);
extern s32 vehicle_get_count_level(void);
extern void moby_get_aim_point(Moby *, vu0_q *, s32);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern void message_request_once_pal(s32, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void moby_set_tint(Moby *, s32, s32, s32 *);
extern vu0_q gravity_move_point(vu0_q, vu0_q, f32);
extern s32 moby_get_random_volume_points(Moby *, vu0_q *, s32, s32);
extern s32 sound_play_class_on_moby_pal(s32, s32, Moby *, s32);
extern Player *local_hero_get_pal(s32);
extern Vehicle *vehicle_get(s32);
extern void vehicle_event_send(Vehicle *, u32, u16, s32);

/* The distance between two points, seen from above. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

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
static __inline__ void approach(Moby *moby, RepairDroneVars *vars, vu0_q target) {
    vu0_q way = vu0_sub_xyz(target, vars->place);
    f32 far = length_of(way);

    math_approach(&vars->speed, 0.6f, 0.008f);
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
static __inline__ void settle(RepairDroneVars *vars) {
    repair_promised_hero_health[0] = at_least_0(repair_promised_hero_health[0] - vars->amount);
    vars->amount = 0;
}

/* Heals a player. */
static __inline__ void heal(Player *player, s32 amount) {
    f32 sum = player->health + amount;

    player->health = sum < player->max_health ? sum : player->max_health;
}

/* A flying repair unit: it follows its parent, waits for a hurt player or vehicle nearby, flies there and heals it. The
   empty loop is the constructor of the 32 points, which has nothing to do. */
void repair_drone_update(Moby *moby) {
    RepairDroneVars *vars = moby->vars;
    RepairDroneVars *main_vars = NULL;
    s32 i;

    if (repair_drone_leader != NULL) {
        main_vars = repair_drone_leader->vars;
    }
    if (moby->state == 0) {
        repair_drone_init(moby);
    }
    if (repair_drone_leader == moby) {
        repair_drone_rotate_orbit_points();
    }
    if (message_records.f247A4 == 0) {
        Player *p;

        for (i = 0, p = D_003660F8__pal[0]; i < 10; p = D_003660F8__pal[++i]) {
            if (p != NULL && distance(p->position, moby->position) < 6.0f) {
                message_request_once_pal(0x30A3, 0x6DD, 2);
            }
        }
    }
    switch (moby->state) {
        case 1:
            if (moby->parent->state >= 6 || moby->parent == moby) {
                func_00474368(moby, 2, -1);
                vars->f10 = 0;
            } else {
                moby->position = moby->parent->position;
                vars->place = gravity_move_point(moby->position, moby->position, -0.5f);
            }
            repair_drone_update_particles(moby);
            break;
        case 2: {
            s32 player = -1;
            s32 vehicle = -1;

            repair_drone_stick_to_ground(moby);
            if (moby->state == 2 && main_vars != NULL
                && (vars->particles[0] != 0 || vars->particles[1] != 0 || vars->particles[2] != 0 || vars->particles[3] != 0
                    || vars->particles[4] != 0 || vars->particles[5] != 0 || vars->particles[6] != 0 || vars->particles[7] != 0)
                && (D_0021E8A4__pal != 1 || moby->timer >= 8) && (game_frame_count & 15) == turn_of(moby)) {
                f32 best = 401.0f;
                Player *p;

                for (i = 0, p = &hero_list_full[0]; i < hero_count_ptr[0]; p = &hero_list_full[++i]) {
                    f32 d;

                    if (p->health <= 0.0f || p->max_health <= p->health + repair_promised_hero_health[0]) {
                        continue;
                    }
                    d = distance2(moby->position, p->position);
                    if (best < d || !repair_drone_can_see_hero(moby, p)) {
                        continue;
                    }
                    best = d;
                    player = i;
                }
                if (player < 0) {
                    Vehicle *v;
                    s32 j;

                    for (j = 0, v = vehicle_get(0); j < vehicle_get_count_level(); v = vehicle_get(++j)) {
                        f32 d;

                        if (v == NULL || v->moby == NULL || (v->driver == 0 && v->passenger == 0) || v->health <= 0.0f
                            || v->max_health <= v->health + repair_promised_vehicle_health[0]) {
                            continue;
                        }
                        d = distance2(moby->position, v->moby->position);
                        if (best < d || !repair_drone_can_see_vehicle(moby, v)) {
                            continue;
                        }
                        best = d;
                        vehicle = j;
                    }
                }
            }
            if (player >= 0) {
                vars->player = player;
                vars->amount = repair_drone_hero_heal_amount(moby);
                repair_promised_hero_health[0] += vars->amount;
                func_00474368(moby, 3, -1);
            } else if (vehicle >= 0) {
                vars->vehicle = vehicle;
                vars->amount = repair_drone_vehicle_heal_amount(moby);
                repair_promised_vehicle_health[0] += vars->amount;
                func_00474368(moby, 4, -1);
            }
            repair_drone_update_particles(moby);
            break;
        }
        case 3: {
            Player *player;
            vu0_q points[32], from, to;

            if (enter(moby)) {
                vars->speed = 0.0f;
            }
            repair_drone_update_particles(moby);
            player = local_hero_get_pal(vars->player);
            if (player == NULL) {
                break;
            }
            approach(moby, vars, player->middle);
            if (distance2(player->middle, vars->place) < 0.1f * 0.1f) {
                if (vars->amount > 0) {
                    s32 n;

                    for (n = 31; n != -1; n--) {
                    }
                    if (moby_get_random_volume_points(player->moby, points, 32, -1)) {
                        s32 k;

                        for (k = 0; k < 32; k++) {
                            vu0_q way = vu0_sub_xyz(*(points + k), player->middle);
                            f32 speed = rand_range_pal(1.0f, 3.0f) * 0.020000001f;

                            from = vu0_resize_at(&way, speed);
                            to = vu0_scale_xyz(from, vu0_lit_x(0.25f));
                            to = vu0_add_z(to, vu0_lit_x(-0.080000006f));
                            put_w(&from, rand_range_pal(0.1f, 0.2f));
                            put_w(&to, vec_w(from) * 2.0f);
                            particle_spawn_type2(&points[k], &from, &to, 0xF0707080, 0x707080, 8, 17, 17, 0x10019);
                        }
                    }
                    if (D_0021E8A4__pal == 1) {
                        if (player->health > 0.0f) {
                            heal(player, vars->amount);
                        }
                        settle(vars);
                    } else {
                        Player *p;
                        s32 j;

                        for (j = 0, p = D_003660F8__pal[0]; j < 10; p = D_003660F8__pal[++j]) {
                            if (p != NULL) {
                                f32 old = p->health;
                                s32 gained;

                                if (old > 0.0f) {
                                    heal(p, vars->amount);
                                }
                                gained = p->health - old;
                                if (p->index < 2) {
                                    hero_stats[p->index].healed += gained;
                                }
                            }
                        }
                        settle(vars);
                    }
                    moby_set_tint(player->moby, 1, 0xF0707080, player->tint);
                    sound_play_class_on_moby_pal(1, 0x20, moby, 0x1F5);
                }
                repair_drone_release(moby);
                return;
            }
            break;
        }
        case 4: {
            Vehicle *v;
            vu0_q spot;

            if (enter(moby)) {
                vars->speed = 0.0f;
            }
            repair_drone_update_particles(moby);
            v = vehicle_get(vars->vehicle);
            if (v != NULL && v->moby->f67 != 7 && v->moby->f67 != 8) {
                moby_get_aim_point(v->moby, &spot, 0);
                approach(moby, vars, spot);
                if (distance2(spot, vars->place) < 0.1f * 0.1f) {
                    if (vars->amount > 0) {
                        repair_promised_vehicle_health[0] -= vars->amount;
                        if (v->health > 0.0f) {
                            f32 sum = v->health + vars->amount;
                            f32 high = v->max_health + 1.0f;

                            vehicle_event_send(v, (s32)((sum > high ? high : sum) * 100.0f), 15, -1);
                        }
                    }
                } else {
                    break;
                }
            }
            repair_drone_release(moby);
            return;
        }
        case 6:
            if ((game_frame_count & 15) == turn_of(moby) && zone_point_is_in_current_zone(moby->position)) {
                func_00474368(moby, 2, -1);
            }
            break;
        case 5:
            break;
    }
    if (moby->timer < 0xFFFF) {
        moby->timer++;
    }
}
