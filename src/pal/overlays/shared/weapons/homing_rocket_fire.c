/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"

typedef struct Moby Moby;
typedef struct HomingRocketPvars HomingRocketPvars;

struct Moby {
    s32 f0;
    u8 pad4[0x10 - 4];
    vu0_q pos;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 mode_flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0x90 - 0x74];
    s32 owner;
    u8 pad94[0xAC - 0x94];
    HomingRocketPvars *vars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 cls;
    u8 padBE[2];
    vu0_q basis[3];
};

typedef struct {
    s32 team;
    s32 f4;
    u8 pad8[0xAA0 - 8];
    s32 delay;
} Info;

typedef struct {
    s32 id;
    u8 pad4[0xA0 - 4];
    vu0_q pos;
    u8 padB0[0x5B0 - 0xB0];
    vu0_q up;
    u8 pad5C0[0x1AE0 - 0x5C0];
    s32 view_mode;
    u8 pad1AE4[0x25CC - 0x1AE4];
    s32 state;
    u8 pad25D0[0x2660 - 0x25D0];
    u8 weapon_lowered;
    u8 pad2661[0x266D - 0x2661];
    u8 remote;
    u8 pad266E[0x26E4 - 0x266E];
    s32 weapons;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x2F28 - 0x2F18];
    Info *info;
} Hero;

struct HomingRocketPvars {
    u8 pad0[0x40];
    f32 aim[4];
    Moby *target;
    f32 height;
    f32 speed;
    f32 f5C;
    f32 f60;
    s16 time;
    u8 f66;
    u8 f67;
    f32 f68;
    s32 slot;
    vu0_q forward;
    vu0_q f80;
    vu0_q f90;
    s32 path;
    u8 padA4[4];
    Hero *owner;
    f32 fAC;
    f32 lock_radius_squared;
    s32 id;
    s32 team;
    u8 padBC;
    u8 fBD;
    u8 padBE;
    u8 fBF;
};

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x38 - 0x14];
    u8 f38;
} Health;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

typedef struct {
    u32 value;
} Counter;

Counter rocket_slot_counter = {0};
extern u32 guber_uid_type_mask;
extern u32 guber_uid_type_shift;
extern vu0_q homing_rocket_default_aim[];
extern s32 multiplayer_match_mode;
extern s32 team_rockets[][6];
extern Hero *hero_pointers_pal[];
extern Hit trace_result;
extern vu0_q collision_hit_point[];
extern vu0_q rocket_trail_points[][4];

extern Moby *moby_spawn_pal(s32, s32);
extern f32 weapon_get_shot_speed(s32);
extern s32 weapon_get_special_mod(s32, s32);
extern void homing_rocket_slot_unreserve_level(s32);
extern Hero *moby_get_guber(Moby *);
extern s32 dme_get_median_ping(u32 *, s32);
extern void homing_rocket_get_launch_direction(Hero *, vu0_q *, vu0_q *, f32, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern Health *moby_get_damage_vars_pal(Moby *);
extern void player_mobys_restore_collision_except(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, void *);
extern void player_mobys_clear_collision(void);
extern void func_00474368(Moby *, s32, s32);
extern void homing_rocket_get_tail_position_level(Moby *, vu0_q *);
extern void func_00421C48(HomingRocketPvars *);
extern void moby_update_bounds(Moby *);
extern s32 projectile_path_alloc(Moby *, vu0_q *, void *, f32, f32, f32);

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* a over b. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* The distance between a and b. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The point at a height above the object, along its own up axis. */
static __inline__ vu0_q above(Moby *moby, f32 height) {
    return vu0_add_xyz(moby->pos, vu0_scale_xyz(moby->basis[2], vu0_float_x(height)));
}

/* The player that owns the object, 0 for none. */
static __inline__ Hero *player_of(Moby *moby) {
    Hero *object = moby_get_guber(moby);
    Hero *player = 0;

    if (object != 0) {
        player = ((object->id & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? object : 0;
    }
    return player;
}

/* Whether the player has the upgrade that makes its rockets slow and long-lived. */
static __inline__ s64 is_slow(Hero *hero) {
    s64 r = 0;

    if (hero != 0 && hero->weapons != 0 && weapon_get_special_mod(hero->weapons, 4) == 1) {
        s32 set = hero->view_mode != 0;
        r = set;
    }
    return r;
}

/* Whether the player is in the game. */
static __inline__ s64 is_present(Hero *hero) {
    s64 r = 0;

    if (hero != 0 && hero->state != 0x9B && hero->info != 0) {
        s32 set = hero->info->f4 != 0;
        r = set;
    }
    return r;
}

/* Asks for the time that a message to the player's machine takes. */
static __inline__ void ask_ping(u32 *ping, Hero *hero) {
    *ping = 0;
    dme_get_median_ping(ping, hero->info->team);
}

/* Whether the player is on another machine. */
static __inline__ s32 is_remote(Hero *hero) {
    return hero->remote != 0;
}

/* The team of the player's vehicle or partner, -1 for none. */
static __inline__ s32 team_of(Hero *hero) {
    s32 id = hero->player_index;

    if (id >= 0) {
        Hero *other = hero_pointers_pal[id];

        id = other != 0 ? other->team : -1;
    } else {
        id = -1;
    }
    return id;
}

/* Whether m is a live object of one of two classes. */
static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->cls == 0x186D || m->cls == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

/* Whether m is in the given state. */
static __inline__ s32 in_state(Moby *m, s32 state) {
    return m->state == state;
}

/* Tests the line between two points for a team and wakes a pod that it hits. */
static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *ignore, void *record, s32 team) {
    s32 hit;

    player_mobys_restore_collision_except(team);
    hit = coll_test_line(from, to, mode, ignore, record);
    if (hit != 0) {
        if (is_pod(trace_result.moby) && in_state(trace_result.moby, 3)) {
            func_00474368(trace_result.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Tests the line between two points for a player, past its own object. */
static __inline__ s32 trace_for(Hero *hero, vu0_q *from, vu0_q *to) {
    Moby *ignore = hero->moby;

    return trace(from, to, 0, ignore, 0, team_of(hero));
}

/* Turns the basis so that its first row is front, with up as the direction to stay close to. */
static __inline__ void look(vu0_q *m, vu0_q up, vu0_q front) {
    vu0_q side = unit_of(vu0_cross_xyz(front, up, front));

    m[0] = front;
    m[1] = side;
    m[2] = vu0_cross_xyz(side, front, side);
}

/* The same with the second and third row made in one variable. */
static __inline__ void look_along(vu0_q *m, vu0_q up, vu0_q front) {
    vu0_q across;
    vu0_q unit;

    across = vu0_cross_xyz(front, up, front);
    unit = unit_of(across);
    m[0] = front;
    m[1] = unit;
    across = vu0_cross_xyz(unit, front, unit);
    m[2] = across;
}

/* Fires a homing rocket from pos at a target, or along a direction without one, and returns it. For a target on another
 * machine the rocket is slowed by the time that the connection takes. */
Moby *homing_rocket_fire(Moby *launcher, vu0_q *pos, Moby *target, vu0_q direction, Hero *hero, s32 shot_id, s32 kind, f32 height,
                        f32 lock_radius) {
    Moby *rocket;
    HomingRocketPvars *vars;
    f32 speed;
    vu0_q start;
    s32 time;

    if (hero == 0) {
        return 0;
    }
    rocket = moby_spawn_pal(0x108C, 0xC0);
    if (rocket != 0) {
        rocket->f30 = 0xFF;
        rocket->f32 = 0xFF;
        rocket->f31 = 1;
        rocket->mode_flags |= 0x100;
        rocket->state = 0;
        rocket->parent = launcher;
        vars = rocket->vars;
        if (rocket_slot_counter.value >= 0x31) {
            rocket_slot_counter.value = 0;
        }
        vars->slot = rocket_slot_counter.value;
        rocket_slot_counter.value = (s32)(rocket_slot_counter.value + 1) % 0x30;
        vars->owner = hero;
        rocket->owner = hero->id;
        speed = weapon_get_shot_speed(4);
        if (is_slow(hero) & 0xFF) {
            speed = 0.6f;
        }
        ((u8 *)vars)[0x4D] = kind;
        vars->team = -1;
        vars->id = -1;
        qzero_f4(&vars->f80);
        if (hero->remote != 0) {
            homing_rocket_slot_unreserve_level(shot_id);
        }
        if (target != 0) {
            Hero *other = player_of(target);

            if (other != 0) {
                if ((is_present(hero) & 0xFF) && shot_id != -1) {
                    s32 team = hero->info->team;

                    vars->id = shot_id;
                    vars->team = team;
                    team_rockets[team][shot_id] = (s32)rocket;
                }
                if (other->remote == 0 && (is_present(other) & 0xFF)) {
                    f32 d = distance(other->pos, *pos);

                    if (6.0f < d) {
                        u32 ping;
                        f32 lead, wait, most;

                        ask_ping(&ping, other);
                        ping += (s32)((f32)(other->info->delay * 4) * 20.0f);
                        lead = 6.0f / d * 3.0f;
                        lead = lead > 3.0f ? 3.0f : lead;
                        wait = ratio(ratio((f32)ping * 50.0f, 1000.0f) + lead, d);
                        most = 0.7f / speed;
                        wait = wait > most ? most : wait;
                        speed = 1.0f / (1.0f / speed + wait);
                    } else {
                        vars->fBF = 1;
                    }
                } else if (is_remote(other)) {
                    vars->fBD = 1;
                }
            }
        }
        rocket->pos = *pos;
        {
            vu0_q aim, up;

            if (target != 0) {
                aim = above(target, height);
            } else {
                aim = homing_rocket_default_aim[0];
            }
            if (target != 0) {
                vu0_q *basis = rocket->basis;

                aim = vu0_sub_xyz(aim, rocket->pos);
                up = hero->moby->basis[2];
                look(basis, up, unit_of(aim));
            } else {
                look_along(rocket->basis, hero->up, direction);
                if (multiplayer_match_mode == 1 && hero->view_mode != 0 && hero->weapon_lowered == 0) {
                    homing_rocket_get_launch_direction(hero, rocket->basis, pos, 1.0f, 75.0f, 0.5235988f);
                }
            }
        }
        ((f32 *)&rocket->basis[0])[3] = 0.0f;
        ((f32 *)&rocket->basis[1])[3] = 0.0f;
        ((f32 *)&rocket->basis[2])[3] = 0.0f;
        vars->lock_radius_squared = lock_radius * lock_radius;
        vars->f5C = rand_range_pal(2.0f, 5.0f);
        if (target != 0) {
            vars->f5C = 0.0f;
        }
        vars->f60 = rand_range_signed_pal(6.0f, 10.0f);
        vars->speed = speed;
        vars->f68 = rand_angle_pal();
        vars->target = target;
        vars->f67 = 1;
        vars->f66 = 1;
        vars->fAC = 3.0f;
        if (hero->remote != 0) {
            vars->fAC = 1.0f;
        }
        vars->forward = rocket->basis[0];
        vars->f90 = 0;
        if (target != 0) {
            Health *health = moby_get_damage_vars_pal(target);

            if (health != 0) {
                health->f10 |= 0x80;
                if (health->f38 != 0) {
                    vars->f66 = 0;
                }
            }
        }
        if (is_slow(hero) & 0xFF) {
            time = 0x3E8;
        } else {
            time = 95.0f / speed;
        }
        vars->time = time;
        if (target != 0) {
            vu0_q aim = above(target, height);

            vec_unpack(vars->aim, aim);
            vars->height = height;
        }
        start = launcher->pos;
        start = vu0_copy_z(start, *pos);
        if (trace_for(hero, &start, pos)) {
            func_00474368(rocket, 4, -1);
            rocket->pos = collision_hit_point[0];
        }
        homing_rocket_get_tail_position_level(rocket, rocket_trail_points[vars->slot]);
        func_00421C48(vars);
        moby_update_bounds(rocket);
        rocket->scale *= 2.5f;
        vars->path = projectile_path_alloc(rocket, 0, 0, 1.0f, 1.0f, 1.0f);
    }
    return rocket;
}
