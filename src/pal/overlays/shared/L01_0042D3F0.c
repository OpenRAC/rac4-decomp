/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* The state of the bomb: velocity, spin, fuses and its sound. */
typedef struct {
    vu0_q f0;
    vu0_q f10;
    s16 f20;
    s16 f22;
    s32 f24;
    s32 f28;
} Vars;

/* The class of an object; f46 is 5 for enemies. */
typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Class;

/* An object in the level. */
typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x24 - 0x21];
    Class *f24;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    vu0_q fC0[3];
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
    Moby *f2EF0;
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
} Sweep;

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
} Hit;

/* The weapon entry with the damage. */
typedef struct {
    u8 pad0[0x10];
    s16 f10;
} Weapon;

/* Settings: friction and bounce of the bomb, and the sizes of its shadow. */
f32 D_L01_00221328 = 0.89f;
f32 D_L01_00221334 = 0.0075f;
f32 D_L01_00221338 = 0.15f;
f32 D_L01_00221348 = 0.5f;
/* Tables and counters of the engine. */
extern Options D_L01_00221350;
extern Player *current_hero;
extern s32 D_0021EEA8;
extern Moby *sphere_hit_mobys[];
extern Weapon D_00171BC0;
extern s32 D_002202CC;
extern s32 D_L00_00222390[2];
extern u8 *D_00298A58[];

/* Ground and collision tests. */
extern vu0_q func_0047B5F8(vu0_q, s32);
extern void func_004EB800(s32, vu0_q *, s32, s32);
extern void func_004EB098(vu0_q *, vu0_q *, f32);
extern s32 func_L01_0063B9D8(Sweep *, s32);
extern s32 func_L01_00640468(s32);
extern s32 coll_test_sphere(vu0_q *, s32, Moby *, vu0_q *, f32);
extern s32 func_00478000(void *);
extern Body *func_00476F70(Moby *);
/* Random numbers. */
extern f32 func_00472F10(f32, f32);
extern f32 func_00472EB8(f32, f32);
/* Sounds, damage and effects. */
extern s32 func_004E2EF0(s32, s32, Moby *);
extern s32 timer_tick_short(s16 *);
extern void moby_damage_queue(Moby *, Hit *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_004EB7E0(s32);
extern void func_0046C6B0(Moby *);
extern void shadow_blob_add(Moby *, f32, f32);
extern vu0_q func_004784B8(f32);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *func_00492E68(vu0_q *, s32, vu0_q *, s32, s32, f32, f32, f32, f32);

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
    vu0_q offset = func_004784B8(range);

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
static __inline__ f32 blast_radius(Vars *vars) {
    f32 radius = 5.0f;

    if (vars->f24) {
        radius = 8.0f;
    }
    return radius;
}

/* The size of the shadow. */
static __inline__ f32 shadow_size(Vars *vars) {
    f32 scale = D_L01_00221338;

    if (vars->f24) {
        scale = D_L01_00221348;
    }
    return scale;
}

/* The color of a spark: gray, or one in four red. */
static __inline__ s32 spark_color(void) {
    return func_00472E40(4) ? func_00472E70(0x40, 0x64) | 0x5F404000 : (func_00472E70(0x96, 0x64) << 16) | 0x5F002C2C;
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
    return func_00472EB8(x, x);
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
static __inline__ f32 spin_speed(Vars *vars) {
    return ((f32)vars->f20 + 1.0f) * 0.017453292f * 0.020000001f;
}

/* Takes one from a timer that stops at 0. */
static __inline__ void count_down(s16 *timer) {
    if (--*timer < 0) {
        *timer = 0;
    }
}

/* Gives a particle its texture. */
static __inline__ void set_texture(u8 *particle, s32 index) {
    particle[2] = *D_00298A58[index];
}

/* The distance between two objects. */
static __inline__ f32 distance_to(const Moby *a, const Moby *b) {
    vu0_q from = a->f10;
    vu0_q to = b->f10;

    return distance(from, to);
}

/* The blend mode and age of a puff of smoke. */
static __inline__ void set_smoke(u8 *smoke) {
    smoke[3] = func_00472E40(2) ? 0x44 : 0x48;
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
void func_L01_0042D3F0(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q up;
    vu0_q pos;
    vu0_q rise;
    vu0_q drift;
    f32 scale;
    u8 *smoke;

    up = func_0047B5F8(moby->f10, 1);
    if (moby->f20 == 0) {
        vu0_q previous;

        previous = moby->f10;
        move_by(&moby->f10, previous, vars->f0);
        func_004EB800(vars->f28, &vars->f0, 0, 0);
        vars->f0 = vu0_resize_at(&vars->f0, length(vars->f0) * 0.995f);
        func_004EB098(&moby->f10, &vars->f0, 0.00584f);
        {
            Options options;
            Sweep move;
            s32 hits, surface, explode;

            options = D_L01_00221350;
            move.f0 = previous;
            move.f10 = moby->f10;
            move.f20 = vars->f0;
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
            hits = func_L01_0063B9D8(&move, 0);
            surface = func_L01_00640468(move.f54);
            moby->f10 = move.f10;
            vars->f0 = move.f20;
            turn_rows(moby->fC0, &vars->f10);
            if (hits > 0) {
                s32 n = coll_test_sphere(&moby->f10, 1, current_hero->f2EF0, 0, 7.0f);
                vu0_q way;
                f32 angle, speed;

                if (n != 0) {
                    f32 nearest = 10000.0f;
                    s32 best = -1;
                    s32 i;

                    for (i = 0; i < n; i++) {
                        Moby *t = sphere_hit_mobys[i];
                        Body *body;

                        if (t->f31 != 0 && !func_00478000(t) && (body = func_00476F70(t)) != 0 && !(body->f0 <= 0.0f) &&
                        t != 0 && t->f24 != 0 && t->f24->f46 == 5) {
                            f32 d = distance_to(t, moby);

                            if (d < nearest) {
                                nearest = d;
                                best = i;
                            }
                        }
                    }
                    if (best >= 0) {
                        Moby *t = sphere_hit_mobys[best];
                        Body *body = func_00476F70(t);
                        vu0_q target = t->f10;
                        vu0_q along, side;
                        f32 len;

                        if (D_0021EEA8) {
                            target = sum_of(target, vu0_scale_xyz(t->fC0[2], vu0_load_x(body->f14)));
                        } else {
                            target = vu0_add_z(target, vu0_load_x(body->f14));
                        }
                        set_along(&along, up, vars->f0);
                        side = difference(vars->f0, along);
                        len = length(side);
                        if (len != 0.0f) {
                            target = difference(target, moby->f10);
                            target = part_across(target, up);
                            keep_above(&len, 0.080000006f);
                            target = vu0_resize_at(&target, len);
                            vars->f0 = sum_of(target, along);
                        }
                    }
                }
                way = vars->f0;
                flatten(&way);
                way = cross(up, way);
                way = unit_of(way);
                angle = func_00472F10(0.0f, 0.5235988f);
                turn_about(&way, up, angle);
                speed = spin_speed(vars);
                vars->f10 = axis_quat(way, random_about(speed));
                func_004E2EF0(0, 0, moby);
                if (length(vars->f0) <= 0.010000001f) {
                    vars->f20 = 0;
                }
            }
            {
                Hit hit;
                f32 radius;

                hit.f10 = moby;
                hit.f14 = 0x89800;
                hit.f20 = 1;
                hit.f1C = (f32)D_00171BC0.f10 / 5.0f;
                hit.f0 = vars->f0;
                hit.f0 = unit_of(hit.f0);
                explode = 0;
                hit.f0 = vu0_set_w(hit.f0, vu0_w_bits(0x45AFDF66));
                hit.f18 = 3;
                hit.f19 = 1;
                hit.f1A = moby->fBC;
                radius = blast_radius(vars);
                if (timer_tick_short(&vars->f20) || (hits > 0 && is_deadly(surface))) {
                    explode = 1;
                } else if (vars->f22 == 0) {
                    s32 n = coll_test_sphere(&moby->f10, 1, current_hero->f2EF0, 0, radius);
                    s32 i;

                    for (i = 0; i < n; i++) {
                        Moby *t = sphere_hit_mobys[i];
                        Body *body = func_00476F70(t);

                        if (func_00478000(t) || (body != 0 && 0.0f < body->f0 && body->f2A == 0)) {
                            if (t->fBC != 0x189B && t->fBC != 0x1BC3) {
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
                    func_004E2EF0(1, 0, moby);
                    explosion_spawn(moby->f10, 0, 5, 5, 5, 10, 0, 3, 0.3f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0x800,
                          D_002202CC, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                          0x3064FF, 0, 0, 0, *(vu0_q *)D_L00_00222390);
                    func_004EB7E0(vars->f28);
                    func_0046C6B0(moby);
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

            pos = moby->f10;
            jitter(&pos, 0.02f);
            func_004EB0F8(&moby->f10, &rise, 0);
            scale_by(&rise, func_00472EB8(0.4f, 1.0f) * 0.020000001f);
            color = spark_color();
            life = func_00472E70(10, 15);
            life = (life * 5 + 2) / 6;
            spark = func_L00_0061AB40(&pos, &rise, life, color, 1, 0x4F, 0, 0, 58800.0f, 27299.998f, 0.0f);
            if (spark != 0) {
                set_texture(spark, 0x5B);
            }
        }
    }
    func_004EB0F8(&moby->f10, &drift, 0);
    scale_by(&drift, func_00472EB8(0.4f, 1.0f) * 0.020000001f);
    jitter(&pos, 0.02f);
    {
        s32 count = func_00472E40(5) + 1;
        f32 size = func_00472EB8(0.25f, 0.4f) * 210000.0f;

        smoke = func_00492E68(&pos, count, &drift, func_00472E70(0x40, 0x50) | 0x404000, 0, 0.0f, 0.99f, 0.995f, size);
    }
    if (smoke != 0) {
        set_smoke(smoke);
    }
}

/* The order of the spill slots (0x1EC to 0x230) follows the compiler's hash table of expressions. Its size comes
 * from the number of instructions, and an asm is hashed with its file and line, so an edit here can move the slots. */
