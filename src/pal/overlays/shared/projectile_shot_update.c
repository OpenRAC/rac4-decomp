/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;
typedef struct Vars Vars;

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x46 - 0x14];
    u8 kind;
} Class;

struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Class *class_data;
    u8 pad28[0x34 - 0x28];
    u16 mode_flags;
    u8 pad36[0x6A - 0x36];
    u16 state_frames;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    Vars *pvars;
    u8 padB0[0xB8 - 0xB0];
    Moby *parent;
    s16 class_id;
    u8 padBE[0xF0 - 0xBE];
    f32 fF0;
    f32 pitch;
};

typedef struct {
    u8 pad0[0x26E4];
    s32 f26E4;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 f2F10;
    s32 f2F14;
    u8 pad2F18[0x2FB0 - 0x2F18];
    f32 f2FB0;
} Hero;

struct Vars {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    Moby *target;
    Moby *part;
    u8 pad38[0x40 - 0x38];
    vu0_q velocity;
    f32 f50;
    f32 f54;
    u8 pad58[0x60 - 0x58];
    vu0_q start;
    vu0_q normal;
    vu0_q up;
    Hero *hero;
    Moby *shooter;
    u8 pad98;
    u8 hit;
    u8 pad9A[2];
    s32 life;
    s32 padA0;
    s32 fA4;
    s32 fA8;
    s32 count;
    s32 fB0;
};

typedef struct {
    vu0_q start;
    vu0_q end;
    vu0_q velocity;
    Moby *moby;
    s32 *options;
    s32 mode;
    f32 radius;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 material;
    s32 f58;
    f32 f5C;
} ProjectileSweep;

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x5C - 8];
    Moby *f5C;
} Motion;

typedef struct {
    u8 pad0[0x26];
    s16 volley_damage_base;
    f32 f28;
    f32 speed;
    s32 pad30[2];
} Entry;

typedef struct {
    u32 f0;
} Guber;

typedef struct {
    void (*f0)(s32);
} Hook;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
} Hit;

extern s32 multiplayer_match_mode;
extern u32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern Hit trace_result;
extern vu0_q collision_hit_point[];
extern Hero *hero_pointers_pal[];

extern void sparks_spray_from_target(Moby *, f32, f32);
extern void charge_attached_update(Moby *, Vars *, s16, s32, s32, s32, s32);
extern void moby_timed_attachment_update(Moby *, Vars *, s16, s32, s32);
extern void *func_00429F80(Moby *, Hero *, Vars *, s32, s32);
extern void volley_fire(Moby *, f32, f32, s32, vu0_q, s32, s32, s32, s32);
extern Moby *effect_ricochet_spawn(vu0_q, vu0_q, vu0_q, Hero *, s32, f32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 timer_tick_pal(s32 *);
extern f32 angle_add_pal(f32, f32);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_damage_queue_hit_pal(Moby *, Moby *, f32, s32, vu0_q, vu0_q);
extern void shadow_blob_add(Moby *, f32, f32);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern s32 *moby_get_damage_vars_pal(Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern void up_vector_on_magnetic_surface(Guber *, vu0_q *, vu0_q *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern Guber *moby_get_guber(Moby *);
extern s16 weapon_get_level_pal(s32, s32);
extern s16 weapon_get_omega_mod(s32, s32);
extern Entry *func_L00_00705200(s32);
extern Moby *explosive_shot_spawn(vu0_q *, vu0_q *, s32, Hero *, vu0_q *, s32, s32, s32, s32);
extern Moby *explosive_shot_launch(vu0_q *, vu0_q *, s32, Hero *, vu0_q *, s32, s32, s32, s32);
extern void projectile_remove(Moby *);
extern s32 func_L01_0040FE28(ProjectileSweep *, Moby *);
extern void projectile_apply_motion(Moby *);
extern s32 projectile_collide_bounce(ProjectileSweep *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The same for a vector in memory. */
static __inline__ vu0_q unit_at(const vu0_q *v) {
    vu0_q r = *v;

    vu0_normalize(&r);
    return r;
}

/* The record of a moby, if it is one of a player. */
static __inline__ Guber *guber_of(Moby *moby) {
    Guber *object = moby_get_guber(moby);
    Guber *player = 0;

    if (object != 0) {
        player = ((object->f0 & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? object : 0;
    }
    return player;
}

static __inline__ s32 owner_of(s32 index) {
    if (index >= 0 && hero_pointers_pal[index] != 0) {
        index = hero_pointers_pal[index]->f2F14;
    } else {
        index = -1;
    }
    return index;
}

static __inline__ s32 is_pod(Moby *m) {
    s32 r = 0;

    if (m != 0 && m->state != 0xFE && m->state != 0xFD && (m->class_id == 0x186D || m->class_id == 0x10A9)) {
        r = 1;
    }
    return (u8)r;
}

static __inline__ s32 in_state(Moby *m, s32 state) {
    return m->state == state;
}

static __inline__ s32 trace(vu0_q *from, vu0_q *to, s32 mode, Moby *skip, s32 damage, s32 index) {
    s32 hit;

    player_mobys_restore_collision_except(owner_of(index));
    hit = coll_test_line(from, to, mode, skip, damage);
    if (hit != 0) {
        if (is_pod(trace_result.moby) && in_state(trace_result.moby, 3)) {
            func_00474368(trace_result.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

static __inline__ s32 is_outside(vu0_q p) {
    s32 r = 0;

    if (vec_x(p) < 2.0f || vec_x(p) > 1021.0f || vec_y(p) < 2.0f || vec_y(p) > 1021.0f || vec_z(p) < 2.0f || vec_z(p) > 1021.0f) {
        r = 1;
    }
    return (u8)r;
}

/* Runs a mine or shell: it flies and is swept for a hit (0, 1), sits on the moby it hit (2, 3) and goes off (4). The weapon's
 * mod in slot 7 decides what a hit does: 1 throws off a second object, 2 sticks to the target, 4 makes the blast wider.
 * The flight has a block inside the block of options and sweep: with -fopt-stack GCC gives their stack slots to the entries of
 * the later cases, as on the disc, only when their addresses are passed on from an inner block. */
void projectile_shot_update(Moby *moby) {
    Vars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        func_00474368(moby, 1, -1);
        /* fall through */
    case 1:
        projectile_apply_motion(moby);
        {
            s32 options[5] = { 0, 0x108A, 0x207B, 0x268B, 0x23F7 };
            ProjectileSweep sweep;
            {
                vu0_q ahead;
                s32 hidden;
                s32 hit;
                Hook *hook;

                f32 radius = 0.25f;

                sweep.start = vars->start;
                sweep.end = moby->position;
                sweep.velocity = vars->velocity;
                sweep.moby = moby;
                sweep.options = options;
                sweep.mode = 5;
                sweep.radius = radius;
                sweep.f40 = 0.5f;
                sweep.f44 = 1.0f;
                sweep.f48 = 0;
                sweep.f4C = 0;
                sweep.f58 = 0;
                hidden = 0;
                if (vars->shooter->collision != 0) {
                    vars->shooter->collision = 0;
                    hidden = 1;
                }
                hook = class_vtable_get_pal(0x260A, 0, 4);
                if (hook) {
                    hook->f0(0);
                }
                hit = projectile_collide_bounce(&sweep, vars->hero->f2F10);
                vars->hit = hit;
                if (hook) {
                    hook->f0(1);
                }
                if (hidden) {
                    vars->shooter->collision = vars->shooter->class_data->collision;
                }
                if (sweep.moby != 0 && sweep.moby == vars->shooter) {
                    if (weapon_get_omega_mod(vars->hero->f26E4, 7) == 2) {
                        radius = 2.0f;
                    }
                    sweep.start = vars->start;
                    sweep.end = moby->position;
                    sweep.velocity = vars->velocity;
                    sweep.moby = 0;
                    sweep.options = options;
                    sweep.mode = 2;
                    sweep.radius = radius;
                    sweep.f40 = 0.5f;
                    sweep.f44 = 1.0f;
                    sweep.f48 = 0;
                    sweep.f4C = 0;
                    sweep.f58 = 0;
                } else if (hit) {
                    moby->state = 4;
                }
                if (weapon_get_omega_mod(vars->hero->f26E4, 7) == 2) {
                    sparks_spray_from_target(moby, 0.0f, 1.0f);
                    vars->normal = sweep.start;
                } else {
                    moby->position = sweep.end;
                    vars->velocity = sweep.velocity;
                    vars->normal = sweep.start;
                }
                if (func_L01_0040FE28(&sweep, vars->shooter)) {
                    vu0_q way;
                    vu0_q from;
                    Guber *guber = guber_of(sweep.moby);
                    s32 *shape;

                    if (guber) {
                        up_vector_on_magnetic_surface(guber, &sweep.moby->position, &way);
                    } else {
                        way = vu0_scale_xyz(unit_of(vars->up), vu0_const_x(0xBF800000));
                    }
                    from = moby->position;
                    shape = moby_get_damage_vars_pal(sweep.moby);
                    if (shape) {
                        from = vu0_add_xyz(from, vu0_scale_xyz(way, vu0_load_x(shape[5])));
                    }
                    way = vu0_add_xyz(from, vu0_scale_xyz(way, vu0_const_x(0xC0400000)));
                    if (sweep.moby != 0 && weapon_get_omega_mod(vars->hero->f26E4, 7) == 2) {
                        Motion *motion = moby_get_motion_vars_pal(sweep.moby);

                        if (motion == 0 && sweep.moby->parent != 0) {
                            motion = moby_get_motion_vars_pal(sweep.moby->parent);
                            if (motion == 0 || motion->f5C != sweep.moby) {
                                motion = 0;
                            }
                        }
                        if (motion != 0 && (motion->f0 & 0x8000)) {
                            motion = 0;
                        }
                        if (motion || sweep.moby->class_data->kind == 0xD) {
                            if (motion == 0) {
                                vars->target = sweep.moby;
                                vars->part = 0;
                            } else if (motion->f5C == sweep.moby) {
                                vars->target = sweep.moby->parent;
                                vars->part = sweep.moby;
                            } else {
                                vars->target = sweep.moby;
                                vars->part = motion->f5C;
                            }
                            vars->f20 = vars->velocity;
                            vars->normal = vu0_scale_xyz(unit_of(way), vu0_const_x(0xBF800000));
                            func_00474368(moby, 2, -1);
                            break;
                        } else {
                            func_00474368(moby, 4, -1);
                        }
                    } else {
                        func_00474368(moby, 4, -1);
                    }
                    hook = class_vtable_get_pal(0x260A, 0, 4);
                    if (hook) {
                        hook->f0(0);
                    }
                    trace(&from, &way, 6, sweep.moby, 0, vars->hero->f2F10);
                    if (hook) {
                        hook->f0(1);
                    }
                    moby->position = collision_hit_point[0];
                    vars->normal = unit_at(&collision_hit_point[2]);
                }
                up_vector_at(&moby->position, &ahead, 0);
                ahead = vu0_resize_at(&ahead, -1.0f);
                ahead = vu0_add_xyz(moby->position, ahead);
                timer_tick_pal(&vars->life);
                if (vars->life < 0x85 && coll_test_line(&moby->position, &ahead, 0, moby, 0)) {
                    vars->normal = unit_at(&collision_hit_point[2]);
                    func_00474368(moby, 4, -1);
                }
                {
                    f32 a = angle_add_pal(moby->fF0, vars->f50);
                    f32 b = angle_add_pal(moby->pitch, vars->f54);

                    moby->fF0 = a;
                    moby->pitch = b;
                }
            }
            break;
        }
    case 2:
        if (vars->target == 0 || vars->target->state == 0xFE || vars->target->state == 0xFD || moby_get_motion_vars_pal(vars->target) == 0
            || (moby_get_motion_vars_pal(vars->target)->f4 & 0x100)) {
            func_00474368(moby, 4, -1);
        } else {
            Entry entry = *func_L00_00705200(2);

            charge_attached_update(moby, vars, (entry.volley_damage_base * 5 + 2) / 6, 1, 3, 4, 1);
        }
        vars->count++;
        {
            f32 a = angle_add_pal(moby->fF0, vars->f50 * 0.5f);
            f32 b = angle_add_pal(moby->pitch, vars->f54 * 0.5f);

            moby->fF0 = a;
            moby->pitch = b;
        }
        break;
    case 3:
        if (vars->target == 0 || vars->target->state == 0xFE || vars->target->state == 0xFD || moby_get_motion_vars_pal(vars->target) == 0
            || (moby_get_motion_vars_pal(vars->target)->f4 & 0x100) || (vars->target->mode_flags & 1)) {
            func_00474368(moby, 4, -1);
        } else {
            Entry entry = *func_L00_00705200(2);

            moby_timed_attachment_update(moby, vars, (entry.volley_damage_base * 5 + 2) / 6, 4, 1);
            vars->count++;
            if (vars->count % 25 == 0) {
                moby_damage_queue_hit_pal(vars->target, moby, entry.f28 * 30.0f / entry.volley_damage_base, 0x20800, moby->position, 0);
            }
        }
        break;
    case 4: {
        s32 single = 1;
        s32 burst;

        sound_play_moby_pal(0, 0, moby);
        if (weapon_get_omega_mod(vars->hero->f26E4, 7) == 4) {
            Entry entry = *func_L00_00705200(4);
            s32 level = weapon_get_level_pal(vars->hero->f26E4, 7);
            f32 range;

            if (level < 10) {
                range = entry.speed * (level + 1);
            } else {
                range = entry.speed * 10.0f + (level - 9) * entry.speed * 0.11111100018f;
            }
            volley_fire(moby, 0.20000002f, range * vars->hero->f2FB0, entry.f28, 0, 0x800,
                          entry.volley_damage_base - (entry.volley_damage_base >> 2), entry.volley_damage_base + (entry.volley_damage_base >> 2), 7);
        }
        burst = 1;
        if (weapon_get_omega_mod(vars->hero->f26E4, 7) == 2) {
            single = vars->count < 6;
            moby_timed_attachment_update(moby, vars, -1, 4, 0);
            func_00429F80(moby, vars->hero, vars, 7, single ^ 1);
        }
        if (weapon_get_omega_mod(vars->hero->f26E4, 7) == burst) {
            s32 level = weapon_get_level_pal(vars->hero->f26E4, 7);
            f32 time;

            if (level < 10) {
                time = (level + 1) * 3.0f;
            } else {
                time = (level - 9) * 0.333333f + 30.0f;
            }
            if (multiplayer_match_mode == 1) {
                time = 10.0f;
            }
            effect_ricochet_spawn(moby->position, vars->velocity, vars->normal, vars->hero, vars->fA8, time, 7);
            single = 0;
        }
        if (vars->fB0 == 0) {
            vu0_q way = unit_of(vars->normal);
            s32 hit = 1;

            if (vars->hit == 0) {
                vu0_q xy = vu0_pair_const_q(0, 0);

                way = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0x3F800000));
                hit = 0;
            }
            explosive_shot_spawn(&moby->position, &way, vars->fA4, vars->hero, &vars->up, single, hit, 1, 0);
        } else {
            vu0_q way = unit_of(vars->normal);
            s32 hit = 1;

            if (vars->hit == 0) {
                vu0_q xy = vu0_pair_const_q(0, 0);

                way = vu0_join(xy, vu0_pair_const_q(0x3F800000, 0x3F800000));
                hit = 0;
            }
            explosive_shot_launch(&moby->position, &way, vars->fA4, vars->hero, &vars->up, single, hit, 1, vars->fB0);
            explosive_shot_spawn(&moby->position, &way, vars->fA4, vars->hero, &vars->up, 1, 1, 1, vars->fB0);
        }
        projectile_remove(moby);
        return;
    }
    }
    shadow_blob_add(moby, 0.75f, 0.0f);
    if (moby->state_frames < 0xFFFF) {
        moby->state_frames++;
    }
    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && is_outside(moby->position)) {
        projectile_remove(moby);
    }
}
