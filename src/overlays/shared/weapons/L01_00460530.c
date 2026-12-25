/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* a vector held in memory */
typedef struct {
    vu0_q q;
} Vector;

typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x46];
    u8 f46;
} MobyClass;

/* wrench vars (moby 0xAC) */
typedef struct {
    u8 pad0[0x40];
    vu0_q f40;
    u8 pad50[0x10];
    f32 f60;
    f32 f64;
    u8 pad68[4];
    s32 f6C;
    f32 f70;
    u16 f74;
    s16 f76;
    u8 pad78[4];
    s16 f7C;
    u8 pad7E;
    u8 f7F;
} WrenchVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    MobyClass *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0xE];
    f32 f44;
    f32 f48;
    u8 pad4C[8];
    u8 f54;
    u8 f55;
    u8 pad56[0xA];
    u32 f60;
    u8 pad64[0x2C];
    s32 f90;
    u8 pad94[0x18];
    void *fAC;
    u8 padB0[8];
    Moby *fB8;
    u16 fBC;
};

typedef struct Hero Hero;
typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroVtbl;

struct Hero {
    u8 pad0[0x14];
    HeroVtbl *f14;
    u8 pad18[8];
    vu0_q f20;
    u8 pad30[0x70];
    vu0_q fA0;
    u8 padB0[8];
    f32 fB8;
    u8 padBC[0xD4];
    vu0_q f190;
    u8 pad1A0[0x1D0];
    s32 f370;
    u8 pad374[0x2CC];
    f32 f640;
    u8 pad644[8];
    s32 f64C;
    u8 pad650[8];
    f32 f658;
    u8 pad65C[0x1154];
    vu0_q f17B0;
    vu0_q f17C0;
    vu0_q f17D0;
    vu0_q f17E0;
    u8 pad17F0[0x5C];
    s16 f184C;
    s16 f184E;
    u8 pad1850[0xC];
    u16 f185C;
    u8 pad185E[0x922];
    u8 f2180[0x150];
    vu0_q f22D0;
    u8 pad22E0[0x2A];
    u8 f230A;
    u8 pad230B;
    u8 f230C;
    u8 pad230D[7];
    s32 f2314;
    s32 f2318;
    u8 pad231C[0x2B0];
    s32 f25CC;
    u8 pad25D0[4];
    s32 f25D4;
    u8 pad25D8[0x10C];
    s32 f26E4;
};

/* hero fields past the arrays above */
#define HERO_U8(off) (((u8 *)hero)[off])
#define HERO_S32(off) (*(s32 *)((u8 *)hero + (off)))
#define HERO_F32(off) (*(f32 *)((u8 *)hero + (off)))
#define HERO_MOBY(off) (*(Moby **)((u8 *)hero + (off)))
#define HERO_HELD HERO_MOBY(0x2EF0)

/* melee attack table row */
typedef struct {
    s32 w0;
    s32 f4;
    u8 pad8[0x14];
    s32 f1C;
    s32 f20;
    u8 pad24[8];
} AttackRow;

/* the hit description passed to the damage calls */
typedef struct {
    vu0_q v;
    s32 f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    s32 pad1C[5];
} HitInfo;

/* collision query result */
typedef struct {
    u8 pad0[0x18];
    Moby *x18;
    s32 x1C;
    vu0_q x20;
} CollResult;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[6];
    s16 fA;
} Particle;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[8];
    s16 f24;
} DamageRecord;

extern s32 game_state;
extern s32 D_0021E824;
extern u8 D_0021DE35;
extern u8 D_0021DE38[8];
extern u8 *match_rules;
extern u8 draw_callbacks;
extern u8 *D_00298958[];
extern CollResult trace_result;
extern Moby *sphere_hit_mobys[];
extern AttackRow wrench_attack_table[];
extern s16 D_L01_00398738[];

extern Hero *guber_find_by_id(s32);
extern void moby_delete(Moby *);
extern Moby *moby_spawn(s32, s32);
extern void func_0047B9B8(Moby *, Moby *);
extern void func_L01_004622C0(Moby *);
extern void func_L01_00539B70(s32, void *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 weapon_get_level(s32, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern vu0_q func_00477B90(f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern Particle *func_00492368(vu0_q *, s32, vu0_q *, u32, s32, f32, f32, f32, f32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void func_L01_0045F968(Moby *);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_set_anim_frame(Moby *, s32, f32);
extern void func_L01_0045FE18(Moby *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern void shorten_vector_off_heading(Hero *, vu0_q *);
extern void func_005241C0(f32, Hero *, vu0_q *, const vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 func_00445488(void);
extern s32 func_L01_00596DE8(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void func_L01_00460138(Moby *, Hero *);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern s32 func_0051B130(Hero *, f32);
extern f32 func_00548478(s32, s32, s32, s32);
extern void func_004742B0(HitInfo *, Moby *, s32, f32, vu0_q);
extern void func_L01_0059EFC8(Moby *, vu0_q, f32, f32, f32);
extern s32 func_L01_00593360(vu0_q, vu0_q, vu0_q, vu0_q, Moby *, HitInfo *, s32);
extern s32 func_L01_0045FF38(void);
extern s32 func_L01_0045FEE8(void);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, HitInfo *);
extern void func_00479280(void *, s32);
extern void func_004DFF28(void *, Moby *, s32);
extern void func_L01_0059A898(Moby *, f32, f32, f32);
extern s32 timer_tick(void *);
extern f32 collision_ground_height(vu0_q, f32, f32, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void func_L01_00460400(Moby *);
extern void hero_play_sound(Hero *, s32, s32);
extern u8 *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern void func_004794F0(void *);
extern s32 func_004776D8(Moby *);
extern DamageRecord *func_00476690(Moby *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void func_L01_0045FF78(vu0_q *, s32);


/* copies a vector */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* the up axis, (0, 0, 1, 0) */
static __inline__ vu0_q up_axis(void) {
    vu0_q axis[1];
    axis[0] = vu0_rotated_axis();
    return axis[0];
}

/* v += w, xyz */
static __inline__ void add_to(vu0_q *v, const vu0_q *w) {
    *v = vu0_add_xyz(*v, *w);
}

/* out = a - b, xyz */
static __inline__ void diff_of(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* the vector from one point to another */
static __inline__ vu0_q between(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* the steps of a length: a vector of ones, the squares and their sum */
static __inline__ void ones_to(vu0_q *out) {
    *out = vu0_ones();
}

static __inline__ void square_to(vu0_q *out, const vu0_q *v) {
    *out = vu0_square(*v);
}

static __inline__ void sum_to(vu0_q *out, const vu0_q *squares, const vu0_q *ones) {
    s32 acc;
    *out = vu0_sum_acc(*squares, *ones, acc);
}

/* the length of v */
static __inline__ f32 length_of(const vu0_q *v) {
    vu0_q ones, squares, sum;
    vu0_q saved[2];

    ones_to(&ones);
    square_to(&squares, v);
    sum_to(&sum, &squares, &ones);
    saved[1] = vu0_sqrt_slot_x(sum, &saved[0]);
    return vu0_read_x(saved[1]);
}

/* v made as long as length */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];
    return vu0_resize_line_in(v, length, &saved[0]);
}

/* a random number between two limits */
static __inline__ void random_to(f32 *out, f32 low, f32 high) {
    *out = rand_range(low, high);
}

/* true once in n calls */
static __inline__ s32 one_in(s32 n) {
    s32 r = rand_below(n) != 0;
    return (u8)r;
}

/* a random offset within a range */
static __inline__ void scatter(vu0_q *out, f32 range) {
    *out = func_00477B90(range);
}

/* a spark's colour: mostly blue, one in four red */
static __inline__ void spark_color(u32 *color) {
    if (one_in(4)) {
        *color = rand_int(0x40, 0x64) | 0x5F404000;
    } else {
        *color = (rand_int(0x96, 0x64) << 16) | 0x5F002C2C;
    }
}

/* the cosine and sine of an angle */
static __inline__ void turn_to(vu0_q *lanes, f32 angle) {
    s32 vf15;
    *lanes = vu0_call_c60(angle, vf15);
}

/* the point of a length at an angle, z = 0 */
static __inline__ vu0_q aim(vu0_q lanes, f32 length) {
    vu0_q zw = vu0_pair_const_q(0, 0);
    f32 xy[2];

    xy[0] = vec_x(lanes);
    xy[1] = vec_x(__builtin_prot3w(lanes));
    return pcpyld_asm(zw, vu0_quad_floats(xy[1] * length, xy[0] * length));
}

static __inline__ void flat_point(vu0_q *out, const vu0_q *lanes, f32 length) {
    *out = aim(*lanes, length);
}

static __inline__ void set_xyz(vu0_q *out, const vu0_q *v) {
    *out = vu0_set_xyz(*out, *v);
}

/* puts the point of a length at an angle into the xyz of out */
static __inline__ void aim_to(vu0_q *out, f32 angle, f32 length) {
    vu0_q lanes, flat;

    turn_to(&lanes, angle);
    flat_point(&flat, &lanes, length);
    set_xyz(out, &flat);
}

/* the angle from one point to another, seen from above */
static __inline__ void yaw_to(f32 *yaw, const vu0_q *from, const vu0_q *to) {
    *yaw = math_atan2(vec_x(*to) - vec_x(*from), vec_y(*to) - vec_y(*from));
}

static __inline__ void turn_by(f32 *yaw, f32 step) {
    *yaw = angle_add(*yaw, step);
}

/* the part of the hero's speed that a thrown wrench keeps in a frame */
static __inline__ void drift_of(vu0_q *out, const vu0_q *speed) {
    *out = vu0_scale_xyz(*speed, vu0_const_x(0x3F7AE148));
}

/* a point's height, and the ground's below it */
static __inline__ void height_of(f32 *out, const vu0_q *point) {
    *out = vu0_lane_z(*point);
}

static __inline__ void ground_below(f32 *out, const vu0_q *point) {
    *out = collision_ground_height(*point, 0.5f, 32.0f, 0, 0);
}

static __inline__ void find_vars(WrenchVars **vars, Moby *wrench) {
    *vars = wrench->fAC;
}

/* the row of the hero's current swing */
static __inline__ void find_row(AttackRow **row, Hero *hero) {
    *row = &wrench_attack_table[hero->f184C];
}

/* the wrench's level, and its blast radius for a damage */
static __inline__ void read_level(s32 *level, Hero *hero) {
    *level = weapon_get_level(hero->f26E4, 1);
}

static __inline__ void read_radius(f32 *radius, Hero *hero, s32 kind, s32 damage) {
    *radius = func_00548478(hero->f26E4, 1, kind, damage);
}

/* a reach that grows by a fifth with each level */
static __inline__ f32 grown(f32 reach, s32 level) {
    return (f32)level / 5.0f * reach + reach;
}

static __inline__ void grow_to(f32 *reach, s32 level) {
    *reach = grown(*reach, level);
}

/* moves a point along the hero's up axis */
static __inline__ void move_up(Hero *hero, vu0_q *point, f32 height) {
    func_005241C0(height, hero, point, point);
}

/* true when something stands between two points */
static __inline__ s32 is_blocked(vu0_q *from, vu0_q *to) {
    s32 r = coll_test_line(from, to, 2, 0, 0) != 0;
    return (u8)r;
}

static __inline__ s32 is_solid(void) {
    s32 r = func_00445488() != 0;
    return (u8)r;
}

static __inline__ s32 is_shielded(void) {
    s32 r = func_L01_0045FF38() != 0;
    return (u8)r;
}

/* Updates the wrench moby: the melee swing sparks and hits, and the thrown wrench flight and
   return. */
void func_L01_00460530(Moby *wrench)
{
    Hero *hero = guber_find_by_id(wrench->f90);
    WrenchVars *pv;
    s32 vf15;

    if (hero == 0) {
        moby_delete(wrench);
        return;
    }
    find_vars(&pv, wrench);
    hero->f230C = 0;
    if (D_0021E824 != 1 && D_0021DE38[4] != 0 && HERO_MOBY(0x2FCC) == 0 && HERO_U8(0x2664) == 0) {
        if (game_state != 2 && HERO_S32(0x2318) != 0xF) {
            Moby *o = moby_spawn(0x272E, 0x10);
            HERO_MOBY(0x2FCC) = o;
            if (o != 0) {
                func_0047B9B8(o, wrench);
                *(Hero **)HERO_MOBY(0x2FCC)->fAC = hero;
            }
        }
    }
    if (HERO_S32(0x2314) == 3) {
        return;
    }
    if (D_L01_00398738[0] == 0) {
        func_L01_004622C0(wrench);
    }
    switch (wrench->f20) {
    case 0: {
        s32 can_hit;
        s32 hit;
        f32 yaw;
        f32 d;
        f32 len;
        s32 st;
        vu0_q *hilt;
        AttackRow *row;
        s32 level;
        Vector line;
        vu0_q reach;

        wrench->fB8 = HERO_HELD;
        st = hero->f25CC;
        if (st == 1 || st == 0x1D) {
            if ((HERO_HELD->f34 & 1) && HERO_U8(0x266D) != 0) {
                func_L01_00539B70(hero->f14->f4C(hero), wrench, 0xFF917267, 0, 0x5B, -1, 4, 1.0f, 0.0f, 90.0f,
                                  0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
        read_level(&level, hero);
        if ((HERO_HELD == 0 || ((u8)HERO_HELD->f34 ^ 1) & 1) && game_state == 0) {
            if (HERO_MOBY(0x2FCC) != 0) {
                if (level >= 3 && HERO_S32(0x2EF4) == 0) {
                    vu0_q pos, vel, dir, offset;
                    f32 random;
                    s32 i;
                    for (i = 0; i < 9; i++) {
                        vu0_q axis;
                        u32 color;
                        u8 *r;
                        moby_joint_world_position(HERO_MOBY(0x2FCC), 0, &pos);
                        scatter(&offset, 0.02f);
                        add_to(&pos, &offset);
                        vel = up_axis();
                        {
                            vu0_q mtx[4];
                            moby_joint_world_matrix(HERO_MOBY(0x2FCC), 0, mtx);
                            axis = mtx[2];
                            random_to(&random, 0.0f, 1.0f);
                            axis = vu0_resize_at(&axis, random);
                            pos = vu0_add_xyz(pos, axis);
                        }
                        random_to(&random, 0.4f, 1.0f);
                        vel = vu0_scale_xyz(vel, vu0_float_x(random * 0.016666668f));
                        spark_color(&color);
                        r = particle_type_61_spawn(&pos, &vel, rand_int(0xA, 0xF), color, 1, 0x4F, 0, 0, 58800.0f,
                                              27299.998f, 0.0f);
                        if (r != 0) {
                            r[2] = *D_00298958[0x16C / 4];
                        }
                    }
                    dir = up_axis();
                    random = rand_range(0.4f, 1.0f);
                    dir = vu0_scale_xyz(dir, vu0_float_x(random * 0.016666668f));
                    scatter(&offset, 0.02f);
                    add_to(&pos, &offset);
                    {
                        s32 n = rand_below(5) + 1;
                        f32 s = rand_range(0.25f, 0.4f) * 210000.0f;
                        Particle *p = func_00492368(&pos, n, &dir, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f,
                                                    0.99f, 0.995f, s);
                        if (p != 0) {
                            p->f3 = rand_below(2) != 0 ? 0x44 : 0x48;
                            p->fA = 3;
                        }
                    }
                }
            } else {
                if (level >= 3 && HERO_S32(0x2EF4) == 0) {
                    vu0_q pos, vel, dir, offset;
                    f32 random;
                    s32 i;
                    for (i = 0; i < 9; i++) {
                        u32 color;
                        u8 *r;
                        moby_joint_world_position(wrench, rand_int(2, 0xA), &pos);
                        scatter(&offset, 0.02f);
                        add_to(&pos, &offset);
                        vel = up_axis();
                        random_to(&random, 0.4f, 1.0f);
                        vel = vu0_scale_xyz(vel, vu0_float_x(random * 0.016666668f));
                        spark_color(&color);
                        r = particle_type_61_spawn(&pos, &vel, rand_int(0xA, 0xF), color, 1, 0x4F, 0, 0, 58800.0f,
                                              27299.998f, 0.0f);
                        if (r != 0) {
                            r[2] = *D_00298958[0x16C / 4];
                        }
                    }
                    dir = up_axis();
                    random = rand_range(0.4f, 1.0f);
                    dir = vu0_scale_xyz(dir, vu0_float_x(random * 0.016666668f));
                    scatter(&offset, 0.02f);
                    add_to(&pos, &offset);
                    {
                        s32 n = rand_below(5) + 1;
                        f32 s = rand_range(0.25f, 0.4f) * 210000.0f;
                        Particle *p = func_00492368(&pos, n, &dir, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f,
                                                    0.99f, 0.995f, s);
                        if (p != 0) {
                            p->f3 = rand_below(2) != 0 ? 0x44 : 0x48;
                            p->fA = 3;
                        }
                    }
                }
            }
        }
        if (hero->f25CC == 0x37) {
            pv->f70 = 0.0f;
        }
        if (pv != 0 && pv->f70 != 0.0f) {
            callback_list_append(&draw_callbacks, func_L01_0045F968, wrench);
        } else {
            wrench->f60 = 0x80909090;
            wrench->f34 |= 0x10;
        }
        {
            if (wrench->f54 != 0) {
                if (wrench->f54 == 0xE) {
                    if (wrench->f55 & 2) {
                        moby_set_anim(wrench, 1, 5, 0.0f);
                    }
                    return;
                }
                if (HERO_U8(0x2668) != 0) {
                    if ((u8)(wrench->f54 - 0xF) >= 2) {
                        moby_set_anim(wrench, 0xF, 4, 0.0f);
                        return;
                    }
                    if (wrench->f54 == 0xF && (wrench->f55 & 2)) {
                        moby_set_anim(wrench, 0x10, 5, 0.0f);
                    }
                    return;
                }
                if ((u8)(wrench->f54 - 0xF) < 2) {
                    moby_set_anim(wrench, 0xE, 2, 0.0f);
                    return;
                }
            }
        }
        if ((wrench->f55 & 2) && hero->f25CC != 0x37 && hero->f25D4 != 0x22 && wrench->f54 != 1) {
            moby_set_anim(wrench, 1, 5, 0.0f);
        }
        if (wrench->f54 == 6) {
            moby_set_anim_frame(wrench, 1, 0.0f);
        }
        func_L01_0045FE18(wrench);
        {
            s32 st = hero->f25CC;
            if (st != 0x13 && st != 0x20 && st != 0x2A && st != 0x6F && st != 0x14) {
                if (wrench->f54 >= 3) {
                    if (wrench->f54 < 6) {
                        moby_set_anim(wrench, 1, 4, 0.0f);
                    }
                }
            }
        }
        wrench->f48 = hero->f640;
        if (hero->f25D4 != 6) {
            pv->f7C = -1;
        }
        find_row(&row, hero);
        if (hero->f25D4 != 6 && hero->f25CC != 0x2A) {
            return;
        }
        can_hit = 1;
        if (hero->f64C != 0 || hero->f658 < (f32)row->f1C || (f32)row->f20 < hero->f658) {
            can_hit = 0;
        }
        hit = 0;
        {
            if (pv->f7C != HERO_HELD->f54 || (HERO_HELD->f54 == 0x2B && 24.0f <= hero->f658 && hero->f658 < 25.0f)) {
                if (HERO_HELD->f54 == 0x28) {
                    s32 x = 0.0f <= hero->f658;
                    hit = x;
                } else if (HERO_HELD->f54 == 0x29) {
                    s32 x = 0.0f <= hero->f658;
                    hit = x;
                } else if (HERO_HELD->f54 == 0x2A && 12.0f < HERO_HELD->f44) {
                    s32 x = 12.0f <= hero->f658;
                    hit = x;
                } else if (HERO_HELD->f54 == 0x2B && 24.0f <= hero->f658 && hero->f370 >= 0x1A) {
                    s32 x = 24.0f <= hero->f658;
                    hit = x;
                }
            }
        }
        {
            Moby *held = HERO_HELD;
            if (held->f54 == 0x2A && 12.0f <= held->f44 && held->f44 < 13.0f) {
                hit = 1;
            }
        }
        if (hit) {
            pv->f70 = 1.0f;
            pv->f7C = pv->f74;
            pv->f7F = 0;
        }
        pv->f7C = HERO_HELD->f54;
        yaw = hero->fB8;
        d = 0.0f;
        hilt = &hero->f17B0;
        hero->f17E0 = hero->f17C0;
        hero->f17D0 = hero->f17B0;
        moby_joint_world_position(wrench, 1, &hero->f17C0);
        moby_joint_world_position(HERO_HELD, 0, hilt);
        if (hero->f25CC == 0x13 || hero->f25CC == 0x6F || hero->f25CC == 0x2A) {
            yaw_to(&yaw, &hero->fA0, &hero->f17C0);
            if (wrench_attack_table[hero->f184C].f4 == 1) {
                turn_by(&yaw, -1.5707964f);
            } else {
                turn_by(&yaw, 1.5707964f);
            }
        }
        line.q = between(hero->f17B0, hero->f17C0);
        len = length_of(&line.q) + 0.17f;
        reach = line.q;
        line.q = resized(reach, len);
        {
            s32 st;
            if (hero->f25D4 != 0xF && (st = hero->f25CC) != 0x6F && st != 0x14) {
                {
                    f32 way;

                    yaw_to(&way, &hero->fA0, &hero->f17C0);
                    d = angle_distance(hero->fB8, way);
                }
                if (1.5707964f < d) {
                    can_hit = 0;
                }
                shorten_vector_off_heading(hero, &line.q);
            }
        }
        hero->f17C0 = vu0_add_xyz(hero->f17B0, line.q);
        if (hero->f25CC != 0x2A && hero->f25CC != 0x6F && d < 1.2217305f && hero->f370 >= 0xB) {
            vu0_q start, end, offset;
            f32 ang;

            start = hero->fA0;
            move_up(hero, &start, -0.5f);
            yaw_to(&ang, &hero->fA0, &hero->f17C0);
            end = hero->fA0;
            move_up(hero, &end, -0.5f);
            aim_to(&offset, ang, 1.4f);
            shorten_vector_off_heading(hero, &offset);
            end = vu0_add_xyz(end, offset);
            if (hero->f184E == 0 && is_blocked(&start, &end) && is_solid()) {
                if (trace_result.x18 == 0 || func_L01_00596DE8(trace_result.x18) != 0) {
                    hero->f184E = 1;
                    sound_play_moby(2, 0, wrench);
                    func_L01_00460138(wrench, hero);
                    if (trace_result.x18 != 0) {
                        vu0_q dir;
                        if (HERO_U8(0x2659) == 0) {
                            aim_to(&dir, yaw, 1.0f);
                        } else {
                            set_vec(&dir, &hero->f20);
                        }
                        read_level(&level, hero); if (level >= 3) {
                            moby_damage_queue_hit(trace_result.x18, wrench, 0x8801, trace_result.x20, dir, 0.0f);
                        } else {
                            moby_damage_queue_hit(trace_result.x18, wrench, 0x801, trace_result.x20, dir, 0.0f);
                        }
                    }
                }
            }
        }
        if (hero->f25CC == 0x14 && func_0051B130(hero, 28.0f) != 0) {
            vu0_q a, b;
            sound_play_moby(2, 0, wrench);
            set_vec(&a, &hero->f17C0);
            set_vec(&b, &a);
            func_005241C0(-0.7f, hero, &a, &a);
            func_005241C0(0.9f, hero, &b, &b);
            if (is_blocked(&a, &b)) {
                func_L01_00460138(wrench, hero);
            }
        }
        if (!can_hit) {
            return;
        }
        {
        HitInfo info;
        {
            f32 damage = HERO_F32(0x2FB0);
            f32 radius;
            f32 k;
            s32 dmg;
            s32 lv;
            vu0_q dir;

            if (D_0021E824 == 1 && match_rules[0x32] != 0 && HERO_S32(0x2F14) == D_0021E824) {
                damage += damage;
            }
            if (D_0021DE38[4] != 0) {
                damage *= 4.0f;
            }
            dmg = (s32)damage;
            k = 1.0f;
            read_radius(&radius, hero, 0, dmg);
            if (hero->f25CC == 0x14) {
                read_radius(&radius, hero, 1, dmg);
                k = 1.55f;
            }
            dir = vu0_set_xyz(dir, aim(vu0_call_c60(yaw, vf15), 1.0f));
            read_level(&lv, hero);
            if (lv >= 3) {
                func_004742B0(&info, wrench, 0x8801, radius, dir);
            } else {
                func_004742B0(&info, wrench, 0x801, radius, dir);
            }
            grow_to(&k, lv);
            info.v = vu0_resize_xy(&info.v, k);
            info.v = vu0_set_z(info.v, vu0_const_x(0x3F800000));
            info.v = vu0_set_w(info.v, vu0_w_bits(0x45AFDF66));
            info.f18 = 0;
            if (D_0021E824 == 1 && hero->f25CC == 0x14) {
                info.f19 = 3;
            } else {
                info.f19 = 2;
            }
            info.f1A = wrench->fBC;
            if (D_0021DE35 != 0) {
                info.f14 |= 0x400;
            }
            if (HERO_U8(0x2659) != 0) {
                func_L01_0059EFC8(HERO_HELD, 0, 1.0f, 0.0f, 1.0f);
            }
        }
        if (func_L01_00593360(hero->f17B0, hero->f17C0, hero->f17D0, hero->f17E0, HERO_HELD, &info, 5) != 0
            && trace_result.x18 != 0 && !is_shielded() && hero->f184E == 0) {
            if (trace_result.x18 == 0 || trace_result.x18->f24 == 0 || trace_result.x18->f24->f46 != 0x14) {
                hero->f184E = 1;
                sound_play_moby(func_L01_0045FEE8(), 0, wrench);
                func_L01_00460138(wrench, hero);
            }
        }
        {
            Vector tip;
            vu0_q seg;
            f32 radius;

            seg = vu0_sub_xyz(hero->f17C0, hero->f17B0);
            len = length_of(&seg) - 0.085f;
            seg = vu0_resize_at(&seg, len);
            tip.q = vu0_add_xyz(seg, hero->f17B0);
            radius = 0.75f;
            if (hero->f25D4 == 0xF) {
                radius = 0.7f;
            }
            if (hero->f25CC == 0x14) {
                radius = 1.75f;
            }
            if (coll_test_sphere(&tip.q, radius, 0, HERO_HELD, &info) == 0) {
                return;
            }
        }
        }
        if (sphere_hit_mobys[0] != 0 && sphere_hit_mobys[0]->f24 != 0 && sphere_hit_mobys[0]->f24->f46 == 0x12) {
            return;
        }
        if (is_shielded()) {
            return;
        }
        if (hero->f184E != 0) {
            return;
        }
        hero->f184E = 1;
        sound_play_moby(func_L01_0045FEE8(), 0, wrench);
        func_L01_00460138(wrench, hero);
        break;
    }
    case 10:
    case 11: {
        vu0_q saved;
        s32 hit;

        func_00479280(hero->f2180, 0);
        wrench->fB8 = HERO_HELD;
        hero->f230C = 2;
        if (wrench->f20 == 0xA) {
            func_004DFF28((u8 *)hero + 0x2D34, HERO_HELD, 0xB);
        }
        func_L01_0059A898(wrench, 0.0f, 0.0f, 0.4072435f);
        if (hero->f184E != 0 && timer_tick(&pv->f6C) != 0) {
            hero->f184E = 0;
        }
        if (HERO_U8(0x2659) == 0) {
            f32 ground, z;
            ground_below(&ground, &wrench->f10);
            height_of(&z, &wrench->f10);
            if (z - ground < 0.8f) {
                s32 below;
                ground += 0.55f;
                if ((u8)(below = z < ground)) {
                    math_approach((f32 *)((u8 *)wrench + 0x18), ground, 0.06666667f);
                } else {
                    math_approach((f32 *)((u8 *)wrench + 0x18), ground, 0.016666668f);
                }
            }
        }
        saved = wrench->f10;
        if (wrench->f20 == 0xA) {
            vu0_q v;
            s32 close;

            drift_of(&v, &hero->f190);
            add_to(&wrench->f10, &v);
            v = vu0_resize_copy(pv->f40, pv->f60);
            wrench->f10 = vu0_add_xyz(wrench->f10, v);
            pv->f64 += 0.000787037f;
            math_approach(&pv->f60, 0.0f, pv->f64);
            if (pv->f60 == 0.0f) {
                wrench->f20 = 0xB;
            }
            close = 0;
            if (hero->f25CC == 0x31 || hero->f25CC == 0x64 || hero->f25CC == 0x66) {
                close = 1;
            }
            if (close) {
                wrench->f20 = 0xB;
            }
        } else {
            vu0_q v;
            f32 dist;
            vu0_q step, way;
            s32 reached;
            s32 close;

            drift_of(&step, &hero->f190);
            reached = 0;
            add_to(&wrench->f10, &step);
            func_L01_00460400(wrench);
            diff_of(&v, &hero->f22D0, &wrench->f10);
            pv->f64 += 0.00025f;
            pv->f60 += pv->f64;
            dist = length_of(&v);
            if (dist / pv->f60 < 5.0f && wrench->f54 != 1) {
                moby_set_anim(wrench, 1, 5, 0.0f);
            }
            if (dist <= pv->f60) {
                pv->f60 = dist;
                reached = 1;
            }
            way = v;
            step = resized(way, pv->f60);
            add_to(&wrench->f10, &step);
            close = 0;
            if (hero->f25CC == 0x31 || hero->f25CC == 0x64 || hero->f25CC == 0x66 || 32.0f < dist) {
                close = 1;
            }
            if (reached || close) {
                Moby *held;
                u8 *e;

                if (!close) {
                    hero_play_sound(hero, 5, 0);
                }
                held = HERO_HELD;
                e = sound_from_handle(*(s16 *)((u8 *)hero + 0x2D34));
                if (e != 0 && held == *(Moby **)(e + 0x1C) && e[0x10] != 0) {
                    sound_stop_handle(HERO_S32(0x2D34));
                    HERO_S32(0x2D34) = -1;
                }
                func_004794F0(hero->f2180);
                hero->f230A = 0;
                wrench->f20 = 0;
            }
        }
        hit = 0;
        if (is_blocked(&saved, &wrench->f10) && is_solid()) {
            if (trace_result.x18 == 0 || func_004776D8(trace_result.x18) == 0) {
                hit = trace_result.x1C != 0;
            }
        }
        if (hit || pv->f76 != 0) {
            pv->f76 = 0;
            if (hero->f184E == 0) {
                pv->f6C = 0x1E;
                hero->f184E = 1;
                sound_play_moby(2, 0, wrench);
            }
            if (wrench->f20 == 0xA) {
                func_L01_00460138(wrench, hero);
                pv->f60 *= 0.5f;
                wrench->f20 = 0xB;
            }
        }
        {
        HitInfo info;
        {
            f32 damage = HERO_F32(0x2FB0);
            f32 k;
            f32 radius;
            vu0_q dir;
            s32 lv;

            if (D_0021E824 == 1 && match_rules[0x32] != 0 && HERO_S32(0x2F14) == D_0021E824) {
                damage += damage;
            }
            if (D_0021DE38[4] != 0) {
                damage *= 4.0f;
            }
            k = 1.2f;
            if (wrench->f20 == 0xB) {
                k = -0.37f;
            }
            {
                vu0_q moved;
                moved = vu0_resize_copy(pv->f40, k);
                set_vec(&dir, &moved);
            }
            read_radius(&radius, hero, 0, (s32)damage);
            read_level(&lv, hero);
            if (lv >= 3) {
                func_004742B0(&info, wrench, 0x8801, radius, dir);
            } else {
                func_004742B0(&info, wrench, 0x801, radius, dir);
            }
            info.v = vu0_set_z(info.v, vu0_const_x(0x3F800000));
            if (HERO_U8(0x2659) != 0) {
                info.v = 0;
                func_L01_0059EFC8(HERO_HELD, 0, k, 0.0f, 1.0f);
            }
            info.v = vu0_set_w(info.v, vu0_w_bits(0x45AFDF66));
            info.f19 = 2;
            info.f18 = 0;
            if (D_0021DE35 != 0) {
                info.f14 |= 0x800000;
            }
            info.f1A = hero->f185C + 1;
        }
        {
            vu0_q point, middle;
            DamageRecord *rec;

            moby_joint_world_position(wrench, 1, &point);
            if (coll_test_sphere(&point, 0.75f, 0, HERO_HELD, &info) == 0) {
                moby_joint_world_position(wrench, 0, &point);
                if (coll_test_sphere(&point, 0.75f, 0, HERO_HELD, &info) == 0) {
                    return;
                }
            }
            if (hero->f184E != 0) {
                return;
            }
            if (trace_result.x18 == 0) {
                return;
            }
            if (trace_result.x18->f24 != 0 && trace_result.x18->f24->f46 == 0x14) {
                return;
            }
            rec = func_00476690(trace_result.x18);
            if (rec != 0 && rec->f24 != 0 && rec->f18 == wrench) {
                return;
            }
            middle = vector_lerp(point, trace_result.x18->f10, 0.5f);
            func_L01_0045FF78(&middle, 5);
            pv->f6C = 0x1E;
            hero->f184E = 1;
            sound_play_moby(func_L01_0045FEE8(), 0, wrench);
        }
        }
        break;
    }
    }
}
