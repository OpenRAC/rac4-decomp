/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* The state of the bomb: velocity, spin, fuses and its sound. */
typedef struct {
    vu0_q velocity;
    vu0_q f10;
    s16 spin_degrees;
    s16 f22;
    s32 f24;
    s32 path_slot;
} BouncingBombVars;

/* The class of an object; f46 is 5 for enemies. */
typedef struct {
    u8 pad0[0x46];
    u8 kind;
} Class;

/* An object in the level. */
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x24 - 0x21];
    Class *class_data;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    BouncingBombVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    vu0_q basis[3];
} Moby;

/* Health and size of a living object. */
typedef struct {
    f32 f0;
    u8 pad4[0x14 - 0x4];
    f32 f14;
    u8 pad18[0x2A - 0x18];
    s16 f2A;
} Body;

/* The player who threw the bomb. */
typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Player;

/* Options of the collision test. */
typedef struct {
    s32 f0[3];
} Options;

/* A moving sphere tested against the level, with what it hit. */
typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    Moby *f30;
    s32 *f34;
    s32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    f32 f5C;
} ProjectileSweep;

/* The damage the blast hands out. */
typedef struct {
    vu0_q f0;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    s16 f1A;
    f32 f1C;
    s32 f20;
} DamageRecord;

/* The weapon entry with the damage. */
typedef struct {
    u8 pad0[0x10];
    s16 f10;
} Weapon;

/* Settings: friction and bounce of the bomb, and the sizes of its shadow. */
f32 D_L01_00221328 = 0.89f;
f32 D_L01_00221334 = 0.0075f;
f32 thrown_bomb_shadow_scale = 0.15f;
f32 thrown_bomb_large_shadow_size = 0.5f;
/* Tables and counters of the engine. */
extern Options D_L01_00221350;
extern Player *current_hero;
extern s32 D_0021EEA8;
extern Moby *sphere_hit_mobys[];
extern Weapon player_progress;
extern s32 D_002202CC;
extern s32 D_L00_00222390[2];
extern u8 *particle_texture_table[];

/* Ground and collision tests. */
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void projectile_path_follow_ground(s32, vu0_q *, s32, s32);
extern void projectile_offset_down(vu0_q *, vu0_q *, f32);
extern s32 projectile_collide_bounce(ProjectileSweep *, s32);
extern s32 surface_bounce_group(s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern s32 moby_is_crate(void *);
extern Body *moby_get_damage_vars_pal(Moby *);
/* Random numbers. */
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
/* Sounds, damage and effects. */
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 timer_tick_short(s16 *);
extern void moby_damage_queue(Moby *, DamageRecord *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void projectile_path_release(s32);
extern void moby_delete_pal(Moby *);
extern void shadow_blob_add(Moby *, f32, f32);
extern vu0_q vector_random_in_box(f32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *particle_spawn_drifting_smoke(vu0_q *, s32, vu0_q *, s32, s32, f32, f32, f32, f32);

/* A vector times a number. */
static __inline__ vu0_q times(vu0_q v, f32 factor) {
    vu0_q x = vu0_float_x(factor);

    return vu0_scale_xyz(v, x);
}

/* The sum of two vectors. */
static __inline__ vu0_q sum_of(vu0_q a, vu0_q b) {
    return vu0_add_xyz(a, b);
}

/* The difference of two vectors. */
static __inline__ vu0_q difference(vu0_q a, vu0_q b) {
    return vu0_sub_xyz(a, b);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q offset = difference(a, b);

    return length(offset);
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn around an axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);
    vu0_q quat = vu0_axis_xyz(axis, lanes);

    return vu0_sub_y_w(quat, vu0_clear(), lanes);
}

/* A vector turned by a quaternion. */
static __inline__ vu0_q turned(vu0_q v, vu0_q quat) {
    vu0_q scaled = vu0_scale(quat, vu0_root2_x());

    return vu0_spin(v, scaled);
}

/* Turns the three rows of a matrix by a quaternion. */
static __inline__ void turn_rows(vu0_q *m, const vu0_q *quat) {
    m[0] = turned(m[0], *quat);
    m[1] = turned(m[1], *quat);
    m[2] = turned(m[2], *quat);
}

/* Moves a point by up to range on each axis. */
static __inline__ void jitter(vu0_q *point, f32 range) {
    vu0_q offset = vector_random_in_box(range);

    *point = sum_of(*point, offset);
}

/* Multiplies a vector by a factor in place. */
static __inline__ void scale_by(vu0_q *v, f32 factor) {
    *v = times(*v, factor);
}

/* The part of a vector at right angles to an axis. */
static __inline__ vu0_q part_across(vu0_q v, vu0_q axis) {
    return difference(v, times(axis, dot(v, axis)));
}

/* The part of a vector along an axis. */
static __inline__ vu0_q part_along(vu0_q axis, vu0_q v) {
    f32 length = dot(axis, v);

    return times(axis, length);
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The radius of the blast. */
static __inline__ f32 blast_radius(BouncingBombVars *vars) {
    f32 radius = 5.0f;

    if (vars->f24) {
        radius = 8.0f;
    }
    return radius;
}

/* The size of the shadow. */
static __inline__ f32 shadow_size(BouncingBombVars *vars) {
    f32 scale = thrown_bomb_shadow_scale;

    if (vars->f24) {
        scale = thrown_bomb_large_shadow_size;
    }
    return scale;
}

/* The color of a spark: gray, or one in four red. */
static __inline__ s32 spark_color(void) {
    return rand_below_pal(4) ? rand_int_pal(0x40, 0x64) | 0x5F404000 : (rand_int_pal(0x96, 0x64) << 16) | 0x5F002C2C;
}

/* Whether a surface sets the bomb off. */
static __inline__ s32 is_deadly(s32 surface) {
    if ((u32)(surface - 1) < 2) {
        return 1;
    }
    return 0;
}

/* A random number. */
static __inline__ f32 random_about(f32 x) {
    return rand_range_pal(x, x);
}

/* Moves a point by an offset. */
static __inline__ void move_by(vu0_q *out, vu0_q point, vu0_q offset) {
    *out = sum_of(point, offset);
}

/* Turns a vector about an axis. */
static __inline__ void turn_about(vu0_q *v, vu0_q axis, f32 angle) {
    if (fabs_asm(angle) < 1e-05f) {
        *v = turned(*v, axis_quat(axis, angle));
    }
}

/* The speed of the spin: faster with a longer fuse. */
static __inline__ f32 spin_speed(BouncingBombVars *vars) {
    return ((f32)vars->spin_degrees + 1.0f) * 0.017453292f * 0.020000001f;
}

/* Takes one from a timer that stops at 0. */
static __inline__ void count_down(s16 *timer) {
    if (--*timer < 0) {
        *timer = 0;
    }
}

/* Gives a particle its texture. */
static __inline__ void set_texture(u8 *particle, s32 index) {
    particle[2] = *particle_texture_table[index];
}

/* The distance between two objects. */
static __inline__ f32 distance_to(const Moby *a, const Moby *b) {
    vu0_q from = a->position;
    vu0_q to = b->position;

    return distance(from, to);
}

/* The blend mode and age of a puff of smoke. */
static __inline__ void set_smoke(u8 *smoke) {
    smoke[3] = rand_below_pal(2) ? 0x44 : 0x48;
    *(s16 *)(smoke + 0xA) = 2;
}

/* Keeps a number at or above a limit. */
static __inline__ void keep_above(f32 *x, f32 limit) {
    if (*x < limit) {
        *x = limit;
    }
}

/* The part of a vector along an axis, written to out. */
static __inline__ void set_along(vu0_q *out, vu0_q axis, vu0_q v) {
    *out = part_along(axis, v);
}

/* Sets the Z of a vector to zero: the bomb spins about a level axis,
 * whatever slope it bounced on. */
static __inline__ void flatten(vu0_q *v) {
    *v = vu0_set_z(*v, vu0_const_x(0));
}

/* Per-frame update of a thrown bomb: flies, spins and bounces, steers to the nearest enemy at each bounce, and
 * blows up on its timer or near an enemy; leaves smoke behind it. */
void thrown_bomb_bouncing_update(Moby *moby) {
    BouncingBombVars *vars = moby->pvars;
    vu0_q up;
    vu0_q pos;
    vu0_q rise;
    vu0_q drift;
    f32 scale;
    u8 *smoke;

    up = gravity_get_direction(moby->position, 1);
    if (moby->state == 0) {
        vu0_q previous;

        previous = moby->position;
        move_by(&moby->position, previous, vars->velocity);
        projectile_path_follow_ground(vars->path_slot, &vars->velocity, 0, 0);
        vars->velocity = vu0_resize_at(&vars->velocity, length(vars->velocity) * 0.995f);
        projectile_offset_down(&moby->position, &vars->velocity, 0.00584f);
        {
            Options options;
            ProjectileSweep move;
            s32 hits, surface, explode;

            options = D_L01_00221350;
            move.f0 = previous;
            move.f10 = moby->position;
            move.f20 = vars->velocity;
            move.f34 = options.f0;
            move.f38 = 3;
            move.f3C = D_L01_00221334;
            move.f40 = (D_L01_00221328 - 1.0f) * 1.2f + 1.0f;
            move.f44 = 1.5f;
            move.f5C = 0.09f;
            move.f30 = moby;
            move.f48 = 0;
            move.f4C = 0;
            move.f58 = 1;
            move.f50 = 1;
            hits = projectile_collide_bounce(&move, 0);
            surface = surface_bounce_group(move.f54);
            moby->position = move.f10;
            vars->velocity = move.f20;
            turn_rows(moby->basis, &vars->f10);
            if (hits > 0) {
                s32 n = coll_test_sphere(&moby->position, 1, current_hero->moby, 0, 7.0f);
                vu0_q way;
                f32 angle, speed;

                if (n != 0) {
                    f32 nearest = 10000.0f;
                    s32 best = -1;
                    s32 i;

                    for (i = 0; i < n; i++) {
                        Moby *t = sphere_hit_mobys[i];
                        Body *body;

                        if (t->f31 != 0 && !moby_is_crate(t) && (body = moby_get_damage_vars_pal(t)) != 0 && !(body->f0 <= 0.0f) &&
                        t != 0 && t->class_data != 0 && t->class_data->kind == 5) {
                            f32 d = distance_to(t, moby);

                            if (d < nearest) {
                                nearest = d;
                                best = i;
                            }
                        }
                    }
                    if (best >= 0) {
                        Moby *t = sphere_hit_mobys[best];
                        Body *body = moby_get_damage_vars_pal(t);
                        vu0_q target = t->position;
                        vu0_q along, side;
                        f32 len;

                        if (D_0021EEA8) {
                            target = sum_of(target, vu0_scale_xyz(t->basis[2], vu0_load_x(body->f14)));
                        } else {
                            target = vu0_add_z(target, vu0_load_x(body->f14));
                        }
                        set_along(&along, up, vars->velocity);
                        side = difference(vars->velocity, along);
                        len = length(side);
                        if (len != 0.0f) {
                            target = difference(target, moby->position);
                            target = part_across(target, up);
                            keep_above(&len, 0.080000006f);
                            target = vu0_resize_at(&target, len);
                            vars->velocity = sum_of(target, along);
                        }
                    }
                }
                way = vars->velocity;
                flatten(&way);
                way = cross(up, way);
                way = unit_of(way);
                angle = rand_range_signed_pal(0.0f, 0.5235988f);
                turn_about(&way, up, angle);
                speed = spin_speed(vars);
                vars->f10 = axis_quat(way, random_about(speed));
                sound_play_moby_pal(0, 0, moby);
                if (length(vars->velocity) <= 0.010000001f) {
                    vars->spin_degrees = 0;
                }
            }
            {
                DamageRecord hit;
                f32 radius;

                hit.f10 = moby;
                hit.f14 = 0x89800;
                hit.f20 = 1;
                hit.f1C = (f32)player_progress.f10 / 5.0f;
                hit.f0 = vars->velocity;
                hit.f0 = unit_of(hit.f0);
                explode = 0;
                hit.f0 = vu0_set_w(hit.f0, vu0_w_bits(0x45AFDF66));
                hit.f18 = 3;
                hit.f19 = 1;
                hit.f1A = moby->class_id;
                radius = blast_radius(vars);
                if (timer_tick_short(&vars->spin_degrees) || (hits > 0 && is_deadly(surface))) {
                    explode = 1;
                } else if (vars->f22 == 0) {
                    s32 n = coll_test_sphere(&moby->position, 1, current_hero->moby, 0, radius);
                    s32 i;

                    for (i = 0; i < n; i++) {
                        Moby *t = sphere_hit_mobys[i];
                        Body *body = moby_get_damage_vars_pal(t);

                        if (moby_is_crate(t) || (body != 0 && 0.0f < body->f0 && body->f2A == 0)) {
                            if (t->class_id != 0x189B && t->class_id != 0x1BC3) {
                                moby_damage_queue(t, &hit);
                                explode = 1;
                                break;
                            }
                        }
                    }
                } else {
                    count_down(&vars->f22);
                }
                if (explode) {
                    sound_play_moby_pal(1, 0, moby);
                    explosion_spawn(moby->position, 0, 5, 5, 5, 10, 0, 3, 0.3f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0x800,
                          D_002202CC, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                          0x3064FF, 0, 0, 0, *(vu0_q *)D_L00_00222390);
                    projectile_path_release(vars->path_slot);
                    moby_delete_pal(moby);
                    return;
                }
            }
        }
    }
    scale = shadow_size(vars);
    shadow_blob_add(moby, scale, 0.0f);
    {
        s32 i;

        for (i = 0; i < 1; i++) {
            s32 color;
            u8 *spark;
            s32 life;

            pos = moby->position;
            jitter(&pos, 0.02f);
            up_vector_at(&moby->position, &rise, 0);
            scale_by(&rise, rand_range_pal(0.4f, 1.0f) * 0.020000001f);
            color = spark_color();
            life = rand_int_pal(10, 15);
            life = (life * 5 + 2) / 6;
            spark = func_L00_0061AB40(&pos, &rise, life, color, 1, 0x4F, 0, 0, 58800.0f, 27299.998f, 0.0f);
            if (spark != 0) {
                set_texture(spark, 0x5B);
            }
        }
    }
    up_vector_at(&moby->position, &drift, 0);
    scale_by(&drift, rand_range_pal(0.4f, 1.0f) * 0.020000001f);
    jitter(&pos, 0.02f);
    {
        s32 count = rand_below_pal(5) + 1;
        f32 size = rand_range_pal(0.25f, 0.4f) * 210000.0f;

        smoke = particle_spawn_drifting_smoke(&pos, count, &drift, rand_int_pal(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, size);
    }
    if (smoke != 0) {
        set_smoke(smoke);
    }
}

/* The order of the spill slots (0x1EC to 0x230) follows the compiler's hash table of expressions. Its size comes
 * from the number of instructions, and an asm is hashed with its file and line, so an edit here can move the slots. */
