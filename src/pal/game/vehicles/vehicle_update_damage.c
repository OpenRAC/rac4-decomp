/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Player Player;
typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x1C];
    s32 (*f1C)(Player *, s32);
    u8 pad20[0x3C - 0x20];
    void (*set_state)(Player *, s32, s32, s32, s32);
    u8 pad40[0x4C - 0x40];
    s32 (*get_screen_index)(Player *);
    u8 pad50[0x58 - 0x50];
    s32 (*is_in_state)(Player *, s32);
} Methods;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x2C - 0x20];
    u8 hit_slot;
    u8 pad2D[0x34 - 0x2D];
    u16 mode_flags;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[2];
    s16 state_frames;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xB8 - 0x9C];
    Moby *parent;
    s16 cls;
};

struct Player {
    s32 id;
    u8 pad4[0x14 - 0x4];
    Methods *vt;
    u8 pad18[0x3E8 - 0x18];
    s32 vehicle_hit_cooldown;
    u8 pad3EC[0x2662 - 0x3EC];
    u8 f2662;
    u8 pad2663[0x266D - 0x2663];
    u8 is_local;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    s32 f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
    u8 pad2F14[0x2F4C - 0x2F14];
    Moby *last_vehicle_moby;
    s32 last_vehicle_frame;
    u8 pad2F54[0x2FEA - 0x2F54];
    u8 net_slot;
};

typedef struct {
    u8 pad00[0x20];
    Moby *attacker;
    u8 pad24[5];
    u8 f29;
    u8 pad2A[0x3C - 0x2A];
    Moby *moby;
} Hit;

typedef struct {
    u8 pad00[0x30];
    f32 blast_radius;
    u8 pad34[0xC4 - 0x34];
    f32 (*modify_damage)(Moby *, Hit *, f32);
} Info;

typedef struct {
    u8 pad000[0x250];
    vu0_q velocity;
    u8 pad260[0x2B0 - 0x260];
    Moby *moby;
    u8 pad2B4[4];
    Player *driver;
    Player *passenger;
    u8 pad2C0[8];
    s32 detonate_time;
    u8 pad2CC[0x2D8 - 0x2CC];
    u32 flags;
    s16 kind;
    u8 pad2DE[0x2E8 - 0x2DE];
    f32 health;
    u8 pad2EC[0x2FE - 0x2EC];
    u8 f2FE;
    u8 pad2FF[0x308 - 0x2FF];
    s32 f308;
    s32 team;
    s32 wreck_frame;
    s32 last_damage_time;
    u8 pad318[0x324 - 0x318];
    Info *vehicle_class;
    u8 pad328[8];
    s32 spawn_effect;
} Vehicle;

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q normal;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    s32 pad54[3];
    u32 f60;
    u32 f64;
    u32 f68;
    s32 f6C;
    s16 f70;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} Trail;

typedef struct {
    vu0_q push;
    Moby *source;
    s32 flags;
    u8 first;
    u8 second;
    u16 id;
    f32 damage;
    s32 f20;
} Damage;

typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
} Health;

typedef struct {
    u8 on;
} Flag;

typedef struct {
    u8 pad00[0x1E];
    u8 bolt_multiplier;
    u8 bolt_multiplier_count;
} Totals;

typedef struct {
    u8 pad00[0x218];
    s32 time_ms;
} Profile;

f32 vehicle_destroy_blast_damage = 25.0f;
f32 vehicle_destroy_blast_extra_reach = 4.0f;
f32 vehicle_hit_push_per_damage[1] = {0.8f};
f32 vehicle_hit_push_min[1] = {0.060000002f};
f32 vehicle_hit_push_max[1] = {0.10000001f};
f32 vehicle_hit_slowdown_per_damage = 0.08f;
f32 vehicle_hit_velocity_keep_max = 0.8f;
f32 vehicle_hit_velocity_keep_min = 0.0f;
extern Totals player_progress;
extern Profile online_session_state_pal;
extern s32 level_game_time_pal[];
extern u8 local_is_host[];
extern s32 session_host_client_id[];
extern s32 game_frame_count[1];
extern s32 is_online_game;
extern s32 object_id_type_shift;
extern u32 object_id_type_mask;
extern s32 juggernaut_player;
extern s32 D_L00_00222390[2];
extern f32 level_death_height;
extern Hit damage_queue[];
extern Moby *D_L01_00247900[];
extern Player *hero_list[];
extern Trail vehicle_damage_trail_template;

extern u32 __fixunssfsi(f32);
extern s32 explosion_spawn(vu0_q, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void shatter_explosion_spawn_simple(Trail *, s32);
extern void rumble_start_id(s32, s32);
extern s32 coll_sphere_mobys(vu0_q *, f32, s32, Moby *, s32);
extern s32 game_is_challenge_mode(void);
extern f32 rand_range_pal(f32, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern Health *moby_get_damage_vars_pal(Moby *);
extern void moby_clear_tint_pal(Moby *, void *);
extern void moby_update_tint(Moby *, s32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32,
                          s32, s32);
extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void moby_resolve_hit(Moby *, f32 *, f32 *, vu0_q *, u8 *, Hit *);
extern void moby_update_status_effects(Moby *);
extern void hud_multiplier_set_forward(s32, s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern Player *func_00511D08(Player *);
extern s32 func_00511D80(Moby *);
extern Player *moby_resolve_from_parents(Moby *);
extern s32 hero_record_attacker(Player *, Moby *, s32);
extern void hero_kill(Player *, s32);
extern void vehicle_event_send(Vehicle *, u32, u16, s32);
extern void vehicle_exit_driver(Vehicle *, Player *, s32, s32);

static __inline__ Hit *hit_at(s32 i) {
    return damage_queue + i;
}

static __inline__ f32 min_of(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 max_of(f32 a, f32 b) {
    return a < b ? b : a;
}

/* The hit that waits for a moby, or none. */
static __inline__ Hit *hit_on(Moby *moby, s32 mask) {
    if (moby->hit_slot == 0xFF || hit_at(moby->hit_slot)->moby != moby) {
        return 0;
    }
    return moby_damage_get(moby, mask, 0);
}

/* Whether the vehicle has fallen under the level's lowest height and is not wrecked yet. */
static __inline__ s32 is_lost(Vehicle *vehicle) {
    Flag lost;

    lost.on = 0;

    if (vehicle->health > 0.0f && vu0_lane_z(vehicle->moby->pos) < level_death_height && vehicle->moby->f67 != 7 &&
        vehicle->moby->f67 != 8 && vehicle->moby->f67 != 9 && vehicle->moby->f67 != 10) {
        lost.on = vehicle->moby->f67 != 11;
    }
    return lost.on;
}

static __inline__ vu0_q between(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;

    return vu0_sub_xyz(*to, start);
}

/* The length of a vector's first three lanes. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Takes the hits on a vehicle: they cost it strength and push it, and when none is left it is wrecked. A wreck throws
   its riders out, damages what is near it and blows up. */
void vehicle_update_damage(Vehicle *vehicle) {
    Info *info = vehicle->vehicle_class;
    u8 react[16];
    f32 damage;
    f32 friendly;
    vu0_q dir;
    Hit *hit;

    moby_update_status_effects(vehicle->moby);
    if (vehicle->spawn_effect != 0) {
        vehicle->moby->hit_slot = 0xFF;
        moby_update_tint(vehicle->moby, 0);
        return;
    }
    if (is_online_game == 1) {
        hit = hit_on(vehicle->moby, 0xFFFFFFF);
    } else {
        hit = hit_on(vehicle->moby, 1);
    }
    if (hit != 0 && hit->attacker != 0 &&
        ((vehicle->driver != 0 && !hero_record_attacker(vehicle->driver, hit->attacker, 0)) ||
         (vehicle->passenger != 0 && !hero_record_attacker(vehicle->passenger, hit->attacker, 0)))) {
        vehicle->moby->hit_slot = 0xFF;
        return;
    }
    moby_resolve_hit(vehicle->moby, &damage, &friendly, &dir, react, hit);
    if (damage != 0.0f &&
        ((vehicle->driver == 0 && vehicle->passenger == 0 && local_is_host[0] != 0) ||
         (vehicle->driver != 0 && vehicle->driver->is_local != 0) ||
         (vehicle->passenger != 0 && vehicle->passenger->is_local != 0))) {
        if (hit->f29 >= 3 && (hit->attacker == 0 || hit->attacker->cls != 0x15A5)) {
            damage *= 2.5f;
        }
        if (info->modify_damage != 0) {
            damage = info->modify_damage(vehicle->moby, hit, damage);
        } else if (is_online_game != 1) {
            if (hit->attacker != 0) {
                Moby *moby;

                for (moby = hit->attacker; moby != 0; moby = moby->parent) {
                    if (func_00511D80(moby) || moby->cls == 0x268B) {
                        damage = 0.0f;
                        break;
                    }
                }
            }
        } else if (hit->attacker != 0) {
            Player *player = moby_resolve_from_parents(hit->attacker);

            if (player != 0 && player->vt->f1C(player, vehicle->team) &&
                (is_online_game != 1 || ((player->id & object_id_type_mask) >> object_id_type_shift) != 0 || player->player_index != juggernaut_player)) {
                damage = 0.0f;
            }
        }
        if (damage > 0.0f) {
            f32 left = vehicle->health - damage;

            if (vehicle->driver != 0) {
                hero_record_attacker(vehicle->driver, hit->attacker, 0);
            }
            if (vehicle->passenger != 0) {
                hero_record_attacker(vehicle->passenger, hit->attacker, 0);
            }
            if ((vehicle->driver != 0 || vehicle->passenger != 0) && is_online_game == 0 && game_is_challenge_mode()) {
                Player *player;
                s32 i;

                player_progress.bolt_multiplier = 0;
                player_progress.bolt_multiplier_count = 0;
                for (i = 0, player = hero_list[0]; i < 10; player = hero_list[++i]) {
                    if (player != 0) {
                        hud_multiplier_set_forward(player->vt->get_screen_index(player), player_progress.bolt_multiplier + 1);
                    }
                }
            }
            moby_get_damage_vars_pal(vehicle->moby)->f2A = 0x27;
            vehicle->last_damage_time = online_session_state_pal.time_ms;
            vehicle_event_send(vehicle, __fixunssfsi(left), 14, -1);
            if (hit->attacker != 0 && vehicle->moby->cls == 0x2054 && vehicle->driver != 0) {
                f32 rate = max_of(min_of(1.0f - damage * vehicle_hit_slowdown_per_damage, vehicle_hit_velocity_keep_max), vehicle_hit_velocity_keep_min);
                vu0_q gap;
                f32 push;
                vu0_q way;

                vehicle->velocity = vu0_scale_xyz(vehicle->velocity, vu0_float_x(rate));
                push = max_of(min_of(damage * vehicle_hit_push_per_damage[0] * 0.020000001f, vehicle_hit_push_max[0]), vehicle_hit_push_min[0]);
                gap = vu0_sub_xyz(vehicle->moby->pos, hit->attacker->pos);
                way = vu0_resize_copy(gap, push);
                way = vu0_max_z(way, vu0_const_x(0xBE4CCCCE));
                way = vu0_min_z(way, vu0_const_x(0x3CA3D70B));
                vehicle->velocity = vu0_add_xyz(vehicle->velocity, way);
            }
        }
    }
    if (vehicle->health < 0.0f) {
        vehicle->health = 0.0f;
    }
    if (vehicle->health <= 0.0f && vehicle->moby->f67 != 9 && vehicle->moby->f67 != 11 && vehicle->moby->f67 != 10) {
        vehicle_event_send(vehicle, 0xFFFFFFFF, 6, session_host_client_id[0]);
    } else if (is_lost(vehicle)) {
        vehicle->health = 0.0f;
        vehicle_event_send(vehicle, 0xFFFFFFFF, 6, session_host_client_id[0]);
    }
    vehicle->moby->hit_slot = 0xFF;
    if ((vehicle->moby->f67 == 9 && level_game_time_pal[0] >= vehicle->detonate_time) ||
        (vehicle->moby->f67 == 11 && vehicle->detonate_time <= 0)) {
        Player *driver;
        vu0_q speed;

        vehicle->moby->collision = 0;
        vehicle->moby->mode_flags |= 0x41;
        vehicle->flags &= 0xFFFFFCFF;
        driver = vehicle->driver;
        if (driver != 0) {
            Player *other = func_00511D08(driver);

            if (other != 0) {
                vehicle->f308 = other->net_slot + 1;
                rumble_start_id(0x1C, driver->f2F00);
            }
            if (vehicle->flags & 0x4800000) {
                if (vehicle->moby->f67 == 11) {
                    if (driver->vt->is_in_state(driver, 0x94)) {
                        driver->vt->set_state(driver, 0x94, 0, 0, 0);
                    } else {
                        driver->vt->set_state(driver, 0x76, 0, 0, 0);
                    }
                    driver->f2662 = 2;
                    vehicle_exit_driver(vehicle, driver, 0, 0);
                    if (driver->vt->is_in_state(driver, 0x94)) {
                        hero_kill(driver, 0);
                    } else {
                        driver->vt->set_state(driver, 0x76, 0, 0, 0);
                    }
                    driver->f2662 = 2;
                } else {
                    vehicle_exit_driver(vehicle, driver, 0, 0);
                    if (driver->vt->is_in_state(driver, 0x39)) {
                        driver->vt->set_state(driver, 0x39, 1, 0, 1);
                    }
                }
            } else {
                driver->moby->collision = 0;
                driver->f2662 = 1;
            }
            driver->last_vehicle_moby = vehicle->moby;
            driver->last_vehicle_frame = game_frame_count[0];
            driver->vehicle_hit_cooldown = 50;
        }
        if (vehicle->passenger != 0) {
            Player *other = func_00511D08(vehicle->passenger);

            if (other != 0) {
                vehicle->f308 = other->net_slot + 1;
                rumble_start_id(0x1C, vehicle->passenger->f2F00);
            }
            if (vehicle->flags & 0x4000000) {
                if (vehicle->passenger->vt->is_in_state(vehicle->passenger, 0x39)) {
                    vehicle->passenger->vt->set_state(vehicle->passenger, 0x39, 1, 0, 1);
                } else {
                    vehicle->passenger->vt->set_state(vehicle->passenger, 0x76, 0, 0, 0);
                }
            } else {
                vehicle->passenger->moby->collision = 0;
                vehicle->passenger->f2662 = 1;
            }
            vehicle->passenger->last_vehicle_moby = vehicle->moby;
            vehicle->passenger->last_vehicle_frame = game_frame_count[0];
            vehicle->passenger->vehicle_hit_cooldown = 50;
        }
        moby_clear_tint_pal(vehicle->moby, 0);
        speed = vector_limit_length(vehicle->velocity, 0.10000001f);
        if (vehicle->moby->f67 == 11) {
            moby_break_into_pieces(vehicle->moby, 0x3FF, speed, 1.0f, 1.5f, 0.5f, 0.75f, 255, 1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f,
                          0, 3, 0, 0);
        } else {
            Damage blast;
            Trail trail;
            f32 size;
            vu0_q normal;

            switch (vehicle->kind) {
            case 1:
                size = 1.25f;
                break;
            case 5:
                size = 1.5f;
                break;
            case 2:
            case 6:
                size = 0.75f;
                break;
            case 0:
            default:
                size = 1.0f;
                break;
            }
            explosion_spawn(vehicle->moby->pos, size, 10.0f, 1, 25, 20, 20, 20, 45, 2, 0.0f, 0.0f, 0, 0, 0, 0, 1, 0, 0, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                          *(vu0_q *)D_L00_00222390);
            if (is_online_game == 1) {
                f32 reach;
                s32 count;
                s32 i;

                reach = size * 4.0f + vehicle_destroy_blast_extra_reach;
                reach = max_of(reach, info->blast_radius + vehicle_destroy_blast_extra_reach);
                blast.f20 = 1;
                blast.source = vehicle->moby;
                blast.flags = 0x81801;
                blast.first = 2;
                blast.second = 3;
                blast.id = vehicle->moby->cls;
                count = coll_sphere_mobys(&vehicle->moby->pos, reach, 9, vehicle->moby, 0);
                for (i = 0; i < count; i++) {
                    vu0_q way = between(&vehicle->moby->pos, &D_L01_00247900[i]->pos);
                    f32 distance = length_of(way);

                    if (distance <= info->blast_radius) {
                        blast.damage = vehicle_destroy_blast_damage;
                    } else {
                        blast.damage = max_of(min_of((distance - info->blast_radius) / (reach - info->blast_radius) * vehicle_destroy_blast_damage,
                                                         vehicle_destroy_blast_damage), 1.0f);
                    }
                    blast.push = vu0_scale_xyz(way, vu0_float_x(1.5f / distance));
                    blast.push = vu0_set_w(blast.push, vu0_w_bits(0x45AFDF66));
                    moby_damage_queue(D_L01_00247900[i], &blast);
                }
            }
            normal = gravity_get_direction(vehicle->moby->pos, 1);
            trail = vehicle_damage_trail_template;
            trail.f38 = size * rand_range_pal(1.2f, 2.0f);
            trail.f34 = 4.0f;
            trail.f74 = 3.0f;
            trail.normal = normal;
            trail.f30 = 10.0f;
            trail.f42 = 35;
            trail.f40 = 45;
            trail.f70 = 2;
            trail.f4C = 0.45f;
            trail.f4A = 15;
            trail.f48 = 40;
            trail.f3E = 10;
            trail.f3C = 15;
            trail.f50 = 2.0f;
            trail.position = vehicle->moby->pos;
            shatter_explosion_spawn_simple(&trail, 5);
            moby_spawn_particles_pal(vehicle->moby, 0x3FF, speed, 1, 35, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 255, -1.0f, -1.0f, 180, 0,
                          0);
        }
        vehicle->f2FE = vehicle->moby->f67 == 11;
        vehicle->moby->f67 = 10;
        vehicle->moby->state_frames = 0;
        vehicle->wreck_frame = game_frame_count[0];
    }
}
