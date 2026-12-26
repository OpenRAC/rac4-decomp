/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    u8 pad00[0x4C];
    s32 (*view)(Player *);
} PlayerClass;

struct Player {
    u8 pad0000[0x14];
    PlayerClass *cls;
    u8 pad0018[0xA0 - 0x18];
    vu0_q position;
    u8 pad00B0[0x266D - 0xB0];
    u8 local;
    u8 pad266E[0x26E4 - 0x266E];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 index;
    s32 team;
    u8 pad2F18[0x31F0 - 0x2F18];
};

/* What the blast keeps for itself. */
typedef struct {
    vu0_q up;
    vu0_q turn;
    u8 shown;
    u8 pad21;
    u8 hurts;
    u8 left;
    s32 time;
    f32 f28;
    s32 f2C;
    u8 pad30[8];
    s32 f38;
    Player *owner;
    s32 near; /* 1 in front of a player, 0 far from all of them */
    s32 kind;
    s32 small;
    u8 pad4C[4];
    vu0_q way;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x32 - 0x21];
    s16 range;
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 cls;
    u8 entered;
    u8 padBF;
    vu0_q rows[3];
};

typedef struct {
    vu0_q position;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    f32 f40;
    u8 pad44[4];
    s32 f48;
    u8 pad4C[0x470 - 0x4C];
} View;

typedef struct {
    vu0_q direction;
    Moby *moby;
    s32 flags;
    u8 b18;
    u8 level;
    u16 cls;
    f32 damage;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} Damage;

typedef struct {
    u8 pad00[0x2F];
    u8 level;
} Item;

typedef struct {
    s32 pad00[6];
    f32 f18;
    s32 pad1C[7];
} Level;

typedef struct {
    u8 pad000[0x104];
    s32 hits[20];
    s32 misses[20];
    u8 pad1A4[0x2A0 - 0x1A4];
} Stats;

typedef struct {
    vu0_q q;
} Vec;

/* What the last trace hit. */
typedef struct {
    u8 pad00[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q position;
} Hit;

typedef struct {
    u32 flags;
    u8 pad004[0x2F0 - 4];
    s32 f2F0;
} Guber;

typedef struct {
    s32 *count;
} Players;
extern Players hero_count_ptr;
extern Player hero_list_full_pal[];
typedef struct {
    s32 value;
} Mode;
extern Mode multiplayer_match_mode;
extern Player *current_hero;
extern Player *hero_pointers_pal[];
extern s32 D_00223220[2];
extern s32 D_L00_00222390[2];
extern View cameras[];
extern vu0_q D_L00_0022CAC0;
extern u8 *particle_texture_table[];
extern s32 D_00221318;
extern Moby *sphere_hit_mobys[];
extern Hit trace_result;
extern s32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern f32 damage_bonus_per_mod;
extern Stats hero_stats[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_byte(u8 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern void moby_delete_pal(Moby *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void func_00474368(Moby *, s32, s32);
extern void damage_record_init_pal(Damage *, Moby *, s32, vu0_q, f32);
extern void moby_damage_queue(Moby *, Damage *);
extern f32 *moby_get_damage_vars_pal(Moby *);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 color_cycle_get(s32);
extern u8 *particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern u8 *particle_spawn_shrinking_spark(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q *, s32, s32, s32, s32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern Guber *moby_get_guber(Moby *);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern Item *func_0054A290__pal(s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 weapon_get_omega_mod(s32, s32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern s32 moby_has_collision(Moby *);
extern void moby_get_aim_point(Moby *, vu0_q *, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern Level *alpha_mod_def_get_level(s32);
extern void explosive_shot_blast_draw(Moby *);
extern void blast_near_hero_burst(vu0_q, vu0_q, s32);
extern void explosive_shot_blast_throw_dirt(vu0_q);
extern void explosive_shot_burst_spawn(Moby *, vu0_q, vu0_q);
extern void explosive_shot_blast_effects(Moby *, vu0_q *);
extern void blast_screen_flash_draw(Moby *);
extern void eruptor_light(Moby *);
extern void particle_spawn_trail_type_77(f32, f32, f32, f32, vu0_q *, vu0_q *, s32, u32, u32, s32, s32);
extern f32 weapon_get_distance_damage(Player *, s32, f32, f32, f32);
extern vu0_q quaternion_half_turn_between(void *, vu0_q, vu0_q, s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* Whether a player is further away than half the range of the blast. */
static __inline__ s32 is_far(Player *player, Moby *moby) {
    s32 far = moby->range * 0.5f < distance(player->position, moby->position);

    return (u8)far;
}

/* Whether a player is closer than a third of the range of the blast. */
static __inline__ s32 is_close(Player *player, Moby *moby) {
    s32 close = distance(player->position, moby->position) < moby->range / 3.0f;

    return (u8)close;
}

/* The way from one point to another. */
static __inline__ vu0_q between(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* A time of 60 updates a second in the 50 of this version. */
static __inline__ s32 frames(s32 time) {
    return (time * 5 + 2) / 6;
}

/* Turns an angle and a speed into the x and y of *v; z becomes 0. */
static __inline__ void flat_velocity(vu0_q *v, f32 angle, f32 rate) {
    struct {
        f32 x, y;
    } pair;
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair.x = vec_x(lanes);
    pair.y = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_pack(vu0_pair_floats(pair.y * rate, pair.x * rate), vu0_pair_const(0, 0)));
}

/* The product of two quaternions. */
static __inline__ vu0_q quat_product(vu0_q *a, vu0_q *b) {
    vu0_q product;

    quat_multiply(&product, a, b);
    return product;
}

static __inline__ vu0_q quat_mul(vu0_q a, vu0_q b) {
    return quat_product(&a, &b);
}

/* *v scaled to a length, at most to limit. The one caller passes a length below its limit, so the test folds away and
 * only the load of the limit is left. */
static __inline__ vu0_q resize_limited(const vu0_q *v, f32 length, f32 limit) {
    if (length > limit) {
        length = limit;
    }
    return vu0_resize_at(v, length);
}

/* Whether this is the first update since the last change of state. */
static __inline__ s32 is_first(Moby *moby) {
    u8 entered = moby->entered;

    if ((entered ^ 1) & 1) {
        moby->entered = entered | 1;
        return 1;
    }
    return 0;
}

/* Collects what a blast of a player reaches. */
static __inline__ s32 find_targets(s32 index, vu0_q *position, Moby *moby, f32 range) {
    s32 count;

    if (index >= 0 && hero_pointers_pal[index] != NULL) {
        index = hero_pointers_pal[index]->team;
    } else {
        index = -1;
    }
    player_mobys_restore_collision_except(index);
    count = coll_test_sphere(position, range, 0, moby, NULL);
    player_mobys_clear_collision();
    return count;
}

/* The record of a moby, if it is one of a player. */
static __inline__ Guber *guber_of(Moby *moby) {
    Guber *guber = moby_get_guber(moby);

    if (guber != NULL && ((guber->flags & guber_uid_type_mask) >> guber_uid_type_shift) == 0) {
        return guber;
    }
    return NULL;
}

/* Sets the push of a hit. */
static __inline__ void set_push(Damage *hit, vu0_q push) {
    hit->direction = push;
    hit->direction = vu0_set_w(hit->direction, vu0_w_bits(0x45AFDF66));
}

/* Counts a hit or a miss of a weapon for one of the first two players. */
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

/* Runs the blast of a bomb: sparks, glares and a camera shake at first, then it hurts what it reaches, and goes. */
void explosive_shot_blast_update(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player = vars->owner;

    switch (moby->state) {
    case 0: {
        Player *seen;
        s32 i;

        moby->state = 1;
        vars->time = 17;
        vars->f28 = 0.8000001f;
        vars->f2C = 0x7F;
        vars->left = 33;
        vars->near = camera_test_sphere(moby->position, moby->range, NULL);
        if (vars->near == 0) {
            vars->near = 1;
        }
        if (vars->near == 1) {
            s32 j;

            Player *other;

            seen = hero_list_full_pal;
            for (j = 0, other = seen; j < *hero_count_ptr.count; j++, other = &seen[j]) {
                if (vars->owner == other) {
                    vars->near = 3;
                } else if (vars->near != 3 && (multiplayer_match_mode.value == 1 || is_far(other, moby))) {
                    vars->near = 0;
                }
            }
        }
        if (vars->near == -1) {
            s32 j;

            Player *other;

            seen = hero_list_full_pal;
            for (j = 0, other = seen; j < *hero_count_ptr.count; j++, other = &seen[j]) {
                if (vars->owner == other) {
                    vars->near = 3;
                } else if (vars->near != 3 && is_close(other, moby)) {
                    vars->near = 0;
                }
            }
        }
        if (vars->near == 3) {
            vars->near = 1;
        }
        if (vars->shown && vars->near != -1) {
            vu0_q side, spin;
            vu0_q streak;
            vu0_q up;
            vu0_q drift;
            Vec spot;
            vu0_q *pos = &moby->position;
            f32 yaw;
            s32 pieces, sparks, trails, j, k, m;
            u32 glow, white, dark, dim;

            if (vars->near == 1 && vars->small == 0) {
                explosive_shot_blast_effects(moby, pos);
            }
            explosive_shot_burst_spawn(moby, 0, vars->up);
            pieces = vars->near == 1 ? 7 : 3;
            for (j = 0; j < pieces; j++) {
                vu0_q *rows = moby->rows;
                vu0_q place;
                f32 along;

                along = rand_range_pal(0.0f, 5.0f);
                place = vu0_add_xyz(moby->position, vu0_scale_xyz(rows[0], vu0_float_x(along)));
                along = rand_range_pal(0.0f, 5.0f);
                place = vu0_add_xyz(place, vu0_scale_xyz(rows[1], vu0_float_x(along)));
                explosive_shot_blast_throw_dirt(place);
            }
            side = quaternion_half_turn_between(D_00223220, vars->up, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0)), 1);
            spin = vu0_axis_quat(vars->up, rand_angle_pal() * 0.5f);
            vars->turn = quat_mul(side, spin);
            if (vars->near == 1) {
                blast_near_hero_burst(moby->position, vars->turn, vars->kind == 2);
            }
            yaw = math_atan2_pal(vec_x(cameras[0].position) - vec_x(moby->position),
                                vec_y(cameras[0].position) - vec_y(moby->position));
            sparks = vars->near == 1 ? 75 : 25;
            if (vars->small) {
                sparks = 0;
            }
            for (k = 0; k < sparks; k++) {
                f32 angle, size, width, lift;
                u32 bright, fade;

                bright = 0x3F8080FF;
                fade = 0x8080FF;
                angle = angle_add_pal(yaw, rand_range_signed_pal(0.0f, 2.268928f));
                flat_velocity(&streak, angle, rand_range_pal(18.0f, 27.0f) * 0.020000001f);
                lift = rand_range_pal(0.0f, 14.0f) * 0.020000001f;
                streak = vu0_set_z(streak, vu0_float_x(lift));
                if (vars->kind == 2) {
                    bright = color_cycle_get(0x3F);
                    fade = bright & 0xFFFFFF;
                }
                size = rand_range_pal(0.8f, 1.2f);
                width = vars->near == 1 ? 2.5f : 3.5f;
                particle_spawn_trail_type_77(0.04f, size, 2.7f, width, pos, &streak, 25, bright, fade, frames(rand_int_pal(25, 35)), 0);
            }
            glow = 0xBF204060;
            white = 0xC0FFFFFF;
            dark = 0x46787878;
            dim = 0x2D787878;
            if (vars->kind == 2) {
                glow = color_cycle_get(0xBF);
                white = color_cycle_get(0xE0);
                dark = color_cycle_get(0x46);
                dim = color_cycle_get(0x2D);
            }
            particle_spawn_flat_ring(pos, 0x1C, 23.1f, 0.1f, glow, 2, 1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_flat_ring(pos, 0x1C, 16.5f, 0.1f, glow, 2, -1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_flat_ring(pos, 0x1C, 11.55f, 0.1f, white, 2, 1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_flat_ring(pos, 0x1C, 8.25f, 0.1f, white, 2, -1, *(vu0_q *)D_L00_00222390, 0.0f, 1);
            particle_spawn_shrinking_spark(pos, 0x21, 3.96f, 2.8f, dark, 2, 2, (vu0_q *)D_L00_00222390, 0, 2, 6, 1);
            particle_spawn_shrinking_spark(pos, 0x21, 7.4800005f, 2.8f, dark, 2, -1, (vu0_q *)D_L00_00222390, 1, 2, 6, 1);
            particle_spawn_shrinking_spark(pos, 0x21, 8.8f, 6.0f, dim, 2, 1, (vu0_q *)D_L00_00222390, 1, 2, 6, 1);
            if (vars->near == 1 && vars->small == 0) {
                eruptor_light(moby);
            }
            trails = vars->near == 1 ? 100 : 30;
            for (m = 0; m < trails; m++) {
                f32 yaw, angle, speed;
                s32 color;
                u8 *spark;

                yaw = math_atan2_pal(vec_x(current_hero->position) - vec_x(D_L00_0022CAC0),
                                    vec_y(current_hero->position) - vec_y(D_L00_0022CAC0));
                rand_range_signed_pal(1.0f, 2.0f);
                up_vector_at(pos, &up, 0);
                up = resize_limited(&up, -0.65f, 1.0f);
                spot.q = vu0_add_xyz(moby->position, up);
                speed = 15.0f;
                if (vars->small) {
                    speed = 7.5f;
                }
                angle = angle_add_pal(yaw, rand_range_signed_pal(0.0f, -6.2831855f));
                flat_velocity(&drift, angle, speed * 0.020000001f);
                if (vars->small) {
                    vu0_q *rows = moby->rows;
                    f32 rise = rand_range_signed_pal(0.0f, 0.050000004f);

                    drift = vu0_add_xyz(drift, vu0_scale_xyz(rows[2], vu0_float_x(rise)));
                }
                color = 0x4080FF;
                if (vars->kind == 2) {
                    color = color_cycle_get(0);
                }
                spark = func_L00_0061AB40(&spot.q, &drift, frames(rand_int_pal(20, 40)), color, rand_int_pal(-2, -4), 0x70, 0,
                                            vars->near == 1 ? 168000.0f : 294000.0f,
                                            vars->near == 1 ? 252000.02f : 420000.0f, 0.0f, 0);
                if (spark != NULL) {
                    spark[2] = *particle_texture_table[0x5C / 4];
                }
            }
        }
        callback_list_append_pal(&D_00221318, blast_screen_flash_draw, moby);
        for (i = 0, seen = hero_pointers_pal[0]; i < 10; i++, seen = hero_pointers_pal[i]) {            if (seen != NULL && seen->local && vars->small == 0 && distance(seen->position, moby->position) < 15.0f) {
                cameras[seen->cls->view(seen)].f20 = 0.45f;
                cameras[seen->cls->view(seen)].f28 = 33;
                cameras[seen->cls->view(seen)].f2C = 0;
                cameras[seen->cls->view(seen)].f40 = 0.15f;
                cameras[seen->cls->view(seen)].f48 = 21;
                cameras[seen->cls->view(seen)].f2C = 0;
            }
        }
    }
    case 1: {
        Vec center;
        f32 radius;
        s32 bonus, count, i;

        center.q = vu0_resize_at(&vars->way, (1.0f - vars->time / 17.0f) * 10.0f);
        center.q = vu0_add_xyz(center.q, moby->position);
        radius = 7.0f;
        bonus = alpha_mod_installed_count(vars->owner->inventory, 7, 5);
        if (bonus > 0) {
            Level level = *alpha_mod_def_get_level(5);

            radius += level.f18 * bonus;
        }
        if (vars->kind) {
            radius *= 1.25f;
        }
        if (multiplayer_match_mode.value == 1) {
            player_mobys_restore_collision_except(player->team);
        }
        if (is_first(moby)) {
            count = find_targets(vars->owner->index, &center.q, moby, radius);
        } else {
            count = 0;
        }
        for (i = 0; i < count; i++) {
            if (moby_get_damage_vars_pal(sphere_hit_mobys[i]) || (sphere_hit_mobys[i]->flags & 0x4000)) {
                if (((vars->owner != NULL && sphere_hit_mobys[i] != vars->owner->moby) || sphere_hit_mobys[i]->cls == 0x1068) &&
                    sphere_hit_mobys[i]->cls != 0xA5A) {
                    vu0_q place;
                    vu0_q back;
                    Vec from;
                    vu0_q away;

                    moby_get_aim_point(sphere_hit_mobys[i], &place, 0);
                    back = vars->way;
                    vu0_normalize(&back);
                    from.q = vu0_sub_xyz(moby->position, back);
                    if (sphere_hit_mobys[i]->cls != 0x1E41 && sphere_hit_mobys[i]->cls != 0x20C4 &&
                        fabs_asm(vec_z(moby->position) - vu0_lane_z(sphere_hit_mobys[i]->position)) > 4.0f) {
                        continue;
                    }
                    if (sphere_hit_mobys[i]->cls != 0x20C4 && sphere_hit_mobys[i]->cls != 0x2008) {
                        s32 open = moby_has_collision(sphere_hit_mobys[i]) != 0;
                        s32 hit = coll_test_line(&from.q, &place, 2, NULL, 0) != 0;

                        if (hit && trace_result.moby == sphere_hit_mobys[i]) {
                            place = trace_result.position;
                            hit = 0;
                        }
                        if (!open && hit) {
                            continue;
                        }
                    }
                    away = between(from.q, place);
                    vu0_normalize(&away);
                    {
                        vu0_q push = away;
                        f32 damage;

                        if (multiplayer_match_mode.value == 1 || vars->owner == NULL) {
                            damage = weapon_get_distance_damage(player, 7, radius, distance(place, from.q), 0.0f);
                        } else {
                            damage = weapon_get_level_value(vars->owner->inventory, 7, 1, 1);
                        }
                        if (multiplayer_match_mode.value == 1) {
                            Guber *guber = guber_of(sphere_hit_mobys[i]);

                            if (guber != NULL && guber->f2F0 == 0 &&
                                vu0_lane_z(sphere_hit_mobys[i]->position) - vu0_lane_z(moby->position) > 0.5f) {
                                damage *= 0.2f;
                            }
                        }
                        if (damage <= 0.0f) {
                            continue;
                        }
                        if (vars->owner == NULL || vars->hurts) {
                            Damage event;
                            s32 power;

                            damage_record_init_pal(&event, moby, 0x81801, push, damage);
                            set_push(&event, push);
                            event.f20 = 1;
                            event.b18 = 5;
                            event.level = func_0054A290__pal(7, 0)->level;
                            if (multiplayer_match_mode.value == 1) {
                                event.level = 3;
                            }
                            event.cls = sphere_hit_mobys[i]->cls;
                            event.f28 = vars->f38;
                            if (weapon_get_omega_mod(vars->owner->inventory, 7) == 3) {
                                event.flags |= 0x800000;
                            }
                            if (weapon_get_omega_mod(vars->owner->inventory, 7) == 7) {
                                event.flags |= 0x80;
                            }
                            if (weapon_get_omega_mod(vars->owner->inventory, 7) == 8) {
                                event.flags |= 0x40;
                            }
                            if (weapon_get_omega_mod(vars->owner->inventory, 7) == 6) {
                                event.flags |= 0x100;
                            }
                            if (weapon_get_omega_mod(vars->owner->inventory, 7) == 5) {
                                event.flags |= 0x400;
                            }
                            power = alpha_mod_installed_count(vars->owner->inventory, 7, 4);
                            if (power > 0) {
                                event.flags |= 0x20;
                                event.level += power;
                                event.direction = vu0_scale_xyz(event.direction, vu0_float_x(power * damage_bonus_per_mod + 1.0f));
                            }
                            if (vars->kind) {
                                event.flags |= 0x2000000;
                            }
                            moby_damage_queue(sphere_hit_mobys[i], &event);
                        }
                    }
                }
            }
        }
        if (multiplayer_match_mode.value == 1) {
            player_mobys_clear_collision();
        }
        if (multiplayer_match_mode.value != 1) {
            if (count) {
                count_hit(vars->owner->index, 7);
            } else {
                count_miss(vars->owner->index, 4);
            }
        }
        if (timer_tick_pal(&vars->time)) {
            func_00474368(moby, 2, -1);
        }
    }
    case 2:
        callback_list_append_pal(&D_00221318, explosive_shot_blast_draw, moby);
        if (timer_tick_byte(&vars->left)) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        moby_delete_pal(moby);
        break;
    }
}
