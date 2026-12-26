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
    u8 kind;
} MobyClass;

/* wrench vars (moby 0xAC) */
typedef struct {
    u8 pad0[0x40];
    vu0_q throw_velocity;
    u8 pad50[0x10];
    f32 f60;
    f32 f64;
    u8 pad68[4];
    s32 return_timer;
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
    vu0_q position;
    u8 state;
    u8 pad21[3];
    MobyClass *class_data;
    u8 pad28[0xC];
    u16 mode_flags;
    u8 pad36[0xE];
    f32 anim_frame;
    f32 anim_speed;
    u8 pad4C[8];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0xA];
    u32 tint_color;
    u8 pad64[0x2C];
    s32 owner;
    u8 pad94[0x18];
    void *pvars;
    u8 padB0[8];
    Moby *parent;
    u16 class_id;
};

typedef struct Hero Hero;
typedef struct {
    u8 pad0[0x4C];
    s32 (*f4C)(Hero *);
} HeroVtbl;

struct Hero {
    u8 pad0[0x14];
    HeroVtbl *methods;
    u8 pad18[8];
    vu0_q f20;
    u8 pad30[0x70];
    vu0_q position;
    u8 padB0[8];
    f32 yaw;
    u8 padBC[0xD4];
    vu0_q f190;
    u8 pad1A0[0x1D0];
    s32 state_frames;
    u8 pad374[0x2CC];
    f32 anim_speed;
    u8 pad644[8];
    s32 f64C;
    u8 pad650[8];
    f32 anim_frame;
    u8 pad65C[0x1154];
    vu0_q melee_hilt_position;
    vu0_q melee_tip_position;
    vu0_q previous_melee_hilt_position;
    vu0_q previous_melee_tip_position;
    u8 pad17F0[0x5C];
    s16 attack_index;
    s16 swing_blocked;
    u8 pad1850[0xC];
    u16 f185C;
    u8 pad185E[0x922];
    u8 wrench_afterimages[0x150];
    vu0_q wrench_catch_position;
    u8 pad22E0[0x2A];
    u8 weapon_busy;
    u8 pad230B;
    u8 f230C;
    u8 pad230D[7];
    s32 weapon_equip_state;
    s32 weapon_id;
    u8 pad231C[0x2B0];
    s32 state;
    u8 pad25D0[4];
    s32 state_type;
    u8 pad25D8[0x10C];
    s32 inventory;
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
} WrenchAttackRow;

/* the hit description passed to the damage calls */
typedef struct {
    vu0_q v;
    s32 f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    s32 pad1C[5];
} WrenchHitRecord;

/* collision query result */
typedef struct {
    u8 pad0[0x18];
    Moby *x18;
    s32 x1C;
    vu0_q x20;
} TraceResult;

typedef struct {
    u8 type;
    u8 flags;
    u8 texture;
    u8 blend_mode;
    u8 pad4[6];
    s16 life;
} Particle;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[8];
    s16 f24;
} DamageRecord;

extern s32 game_state;
extern s32 multiplayer_match_mode;
extern u8 D_0021DE35;
extern u8 D_0021DE38[8];
extern u8 *match_rules;
extern u8 draw_callbacks;
extern u8 *particle_texture_table[];
extern TraceResult trace_result;
extern Moby *sphere_hit_mobys[];
extern WrenchAttackRow wrench_attack_table[];
extern s16 D_L01_00398738[];

extern Hero *guber_find_by_id(s32);
extern void moby_delete(Moby *);
extern Moby *moby_spawn(s32, s32);
extern void moby_copy_placement(Moby *, Moby *);
extern void wrench_trails_init(Moby *);
extern void target_marker_add(s32, void *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 weapon_get_level(s32, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern vu0_q vector_random_in_box(f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern Particle *particle_spawn_drifting_smoke(vu0_q *, s32, vu0_q *, u32, s32, f32, f32, f32, f32);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void wrench_draw_swing_trail(Moby *);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_set_anim_frame(Moby *, s32, f32);
extern void wrench_update_animation(Moby *);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_distance(f32, f32);
extern void shorten_vector_off_heading(Hero *, vu0_q *);
extern void hero_apply_gravity(f32, Hero *, vu0_q *, const vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 collision_hit_material(void);
extern s32 wrench_can_hit_moby(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void wrench_spawn_hit_sparks(Moby *, Hero *);
extern void moby_damage_queue_hit(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern s32 hero_anim_passed_frame(Hero *, f32);
extern f32 weapon_get_level_value(s32, s32, s32, s32);
extern void damage_record_init(WrenchHitRecord *, Moby *, s32, f32, vu0_q);
extern void moby_local_offset_point(Moby *, vu0_q, f32, f32, f32);
extern s32 coll_test_swept_line(vu0_q, vu0_q, vu0_q, vu0_q, Moby *, WrenchHitRecord *, s32);
extern s32 wrench_hit_blocked(void);
extern s32 wrench_hit_sound(void);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, WrenchHitRecord *);
extern void afterimage_update(void *, s32);
extern void sound_keep_playing_on_moby(void *, Moby *, s32);
extern void object_add_rotation(Moby *, f32, f32, f32);
extern s32 timer_tick(void *);
extern f32 collision_ground_height(vu0_q, f32, f32, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void func_L01_00460400(Moby *);
extern void hero_play_sound(Hero *, s32, s32);
extern u8 *sound_from_handle(s16);
extern void sound_stop_handle(s32);
extern void afterimage_clear(void *);
extern s32 moby_is_crate(Moby *);
extern DamageRecord *moby_get_damage_vars(Moby *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern void wrench_spawn_spark_rings(vu0_q *, s32);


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
    *out = vector_random_in_box(range);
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
    *vars = wrench->pvars;
}

/* the row of the hero's current swing */
static __inline__ void find_row(WrenchAttackRow **row, Hero *hero) {
    *row = &wrench_attack_table[hero->attack_index];
}

/* the wrench's level, and its blast radius for a damage */
static __inline__ void read_level(s32 *level, Hero *hero) {
    *level = weapon_get_level(hero->inventory, 1);
}

static __inline__ void read_radius(f32 *radius, Hero *hero, s32 kind, s32 damage) {
    *radius = weapon_get_level_value(hero->inventory, 1, kind, damage);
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
    hero_apply_gravity(height, hero, point, point);
}

/* true when something stands between two points */
static __inline__ s32 is_blocked(vu0_q *from, vu0_q *to) {
    s32 r = coll_test_line(from, to, 2, 0, 0) != 0;
    return (u8)r;
}

static __inline__ s32 is_solid(void) {
    s32 r = collision_hit_material() != 0;
    return (u8)r;
}

static __inline__ s32 is_shielded(void) {
    s32 r = wrench_hit_blocked() != 0;
    return (u8)r;
}

/* Updates the wrench moby: the melee swing sparks and hits, and the thrown wrench flight and
   return. */
void wrench_update(Moby *wrench)
{
    Hero *hero = guber_find_by_id(wrench->owner);
    WrenchVars *pv;
    s32 vf15;

    if (hero == 0) {
        moby_delete(wrench);
        return;
    }
    find_vars(&pv, wrench);
    hero->f230C = 0;
    if (multiplayer_match_mode != 1 && D_0021DE38[4] != 0 && HERO_MOBY(0x2FCC) == 0 && HERO_U8(0x2664) == 0) {
        if (game_state != 2 && HERO_S32(0x2318) != 0xF) {
            Moby *o = moby_spawn(0x272E, 0x10);
            HERO_MOBY(0x2FCC) = o;
            if (o != 0) {
                moby_copy_placement(o, wrench);
                *(Hero **)HERO_MOBY(0x2FCC)->pvars = hero;
            }
        }
    }
    if (HERO_S32(0x2314) == 3) {
        return;
    }
    if (D_L01_00398738[0] == 0) {
        wrench_trails_init(wrench);
    }
    switch (wrench->state) {
    case 0: {
        s32 can_hit;
        s32 hit;
        f32 yaw;
        f32 d;
        f32 len;
        s32 st;
        vu0_q *hilt;
        WrenchAttackRow *row;
        s32 level;
        Vector line;
        vu0_q reach;

        wrench->parent = HERO_HELD;
        st = hero->state;
        if (st == 1 || st == 0x1D) {
            if ((HERO_HELD->mode_flags & 1) && HERO_U8(0x266D) != 0) {
                target_marker_add(hero->methods->f4C(hero), wrench, 0xFF917267, 0, 0x5B, -1, 4, 1.0f, 0.0f, 90.0f,
                                  0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
        read_level(&level, hero);
        if ((HERO_HELD == 0 || ((u8)HERO_HELD->mode_flags ^ 1) & 1) && game_state == 0) {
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
                            r[2] = *particle_texture_table[0x16C / 4];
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
                        Particle *p = particle_spawn_drifting_smoke(&pos, n, &dir, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f,
                                                    0.99f, 0.995f, s);
                        if (p != 0) {
                            p->blend_mode = rand_below(2) != 0 ? 0x44 : 0x48;
                            p->life = 3;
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
                            r[2] = *particle_texture_table[0x16C / 4];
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
                        Particle *p = particle_spawn_drifting_smoke(&pos, n, &dir, rand_int(0x40, 0x50) | 0x404000, 0, 0.0f,
                                                    0.99f, 0.995f, s);
                        if (p != 0) {
                            p->blend_mode = rand_below(2) != 0 ? 0x44 : 0x48;
                            p->life = 3;
                        }
                    }
                }
            }
        }
        if (hero->state == 0x37) {
            pv->f70 = 0.0f;
        }
        if (pv != 0 && pv->f70 != 0.0f) {
            callback_list_append(&draw_callbacks, wrench_draw_swing_trail, wrench);
        } else {
            wrench->tint_color = 0x80909090;
            wrench->mode_flags |= 0x10;
        }
        {
            if (wrench->anim_id != 0) {
                if (wrench->anim_id == 0xE) {
                    if (wrench->anim_flags & 2) {
                        moby_set_anim(wrench, 1, 5, 0.0f);
                    }
                    return;
                }
                if (HERO_U8(0x2668) != 0) {
                    if ((u8)(wrench->anim_id - 0xF) >= 2) {
                        moby_set_anim(wrench, 0xF, 4, 0.0f);
                        return;
                    }
                    if (wrench->anim_id == 0xF && (wrench->anim_flags & 2)) {
                        moby_set_anim(wrench, 0x10, 5, 0.0f);
                    }
                    return;
                }
                if ((u8)(wrench->anim_id - 0xF) < 2) {
                    moby_set_anim(wrench, 0xE, 2, 0.0f);
                    return;
                }
            }
        }
        if ((wrench->anim_flags & 2) && hero->state != 0x37 && hero->state_type != 0x22 && wrench->anim_id != 1) {
            moby_set_anim(wrench, 1, 5, 0.0f);
        }
        if (wrench->anim_id == 6) {
            moby_set_anim_frame(wrench, 1, 0.0f);
        }
        wrench_update_animation(wrench);
        {
            s32 st = hero->state;
            if (st != 0x13 && st != 0x20 && st != 0x2A && st != 0x6F && st != 0x14) {
                if (wrench->anim_id >= 3) {
                    if (wrench->anim_id < 6) {
                        moby_set_anim(wrench, 1, 4, 0.0f);
                    }
                }
            }
        }
        wrench->anim_speed = hero->anim_speed;
        if (hero->state_type != 6) {
            pv->f7C = -1;
        }
        find_row(&row, hero);
        if (hero->state_type != 6 && hero->state != 0x2A) {
            return;
        }
        can_hit = 1;
        if (hero->f64C != 0 || hero->anim_frame < (f32)row->f1C || (f32)row->f20 < hero->anim_frame) {
            can_hit = 0;
        }
        hit = 0;
        {
            if (pv->f7C != HERO_HELD->anim_id || (HERO_HELD->anim_id == 0x2B && 24.0f <= hero->anim_frame && hero->anim_frame < 25.0f)) {
                if (HERO_HELD->anim_id == 0x28) {
                    s32 x = 0.0f <= hero->anim_frame;
                    hit = x;
                } else if (HERO_HELD->anim_id == 0x29) {
                    s32 x = 0.0f <= hero->anim_frame;
                    hit = x;
                } else if (HERO_HELD->anim_id == 0x2A && 12.0f < HERO_HELD->anim_frame) {
                    s32 x = 12.0f <= hero->anim_frame;
                    hit = x;
                } else if (HERO_HELD->anim_id == 0x2B && 24.0f <= hero->anim_frame && hero->state_frames >= 0x1A) {
                    s32 x = 24.0f <= hero->anim_frame;
                    hit = x;
                }
            }
        }
        {
            Moby *held = HERO_HELD;
            if (held->anim_id == 0x2A && 12.0f <= held->anim_frame && held->anim_frame < 13.0f) {
                hit = 1;
            }
        }
        if (hit) {
            pv->f70 = 1.0f;
            pv->f7C = pv->f74;
            pv->f7F = 0;
        }
        pv->f7C = HERO_HELD->anim_id;
        yaw = hero->yaw;
        d = 0.0f;
        hilt = &hero->melee_hilt_position;
        hero->previous_melee_tip_position = hero->melee_tip_position;
        hero->previous_melee_hilt_position = hero->melee_hilt_position;
        moby_joint_world_position(wrench, 1, &hero->melee_tip_position);
        moby_joint_world_position(HERO_HELD, 0, hilt);
        if (hero->state == 0x13 || hero->state == 0x6F || hero->state == 0x2A) {
            yaw_to(&yaw, &hero->position, &hero->melee_tip_position);
            if (wrench_attack_table[hero->attack_index].f4 == 1) {
                turn_by(&yaw, -1.5707964f);
            } else {
                turn_by(&yaw, 1.5707964f);
            }
        }
        line.q = between(hero->melee_hilt_position, hero->melee_tip_position);
        len = length_of(&line.q) + 0.17f;
        reach = line.q;
        line.q = resized(reach, len);
        {
            s32 st;
            if (hero->state_type != 0xF && (st = hero->state) != 0x6F && st != 0x14) {
                {
                    f32 way;

                    yaw_to(&way, &hero->position, &hero->melee_tip_position);
                    d = angle_distance(hero->yaw, way);
                }
                if (1.5707964f < d) {
                    can_hit = 0;
                }
                shorten_vector_off_heading(hero, &line.q);
            }
        }
        hero->melee_tip_position = vu0_add_xyz(hero->melee_hilt_position, line.q);
        if (hero->state != 0x2A && hero->state != 0x6F && d < 1.2217305f && hero->state_frames >= 0xB) {
            vu0_q start, end, offset;
            f32 ang;

            start = hero->position;
            move_up(hero, &start, -0.5f);
            yaw_to(&ang, &hero->position, &hero->melee_tip_position);
            end = hero->position;
            move_up(hero, &end, -0.5f);
            aim_to(&offset, ang, 1.4f);
            shorten_vector_off_heading(hero, &offset);
            end = vu0_add_xyz(end, offset);
            if (hero->swing_blocked == 0 && is_blocked(&start, &end) && is_solid()) {
                if (trace_result.x18 == 0 || wrench_can_hit_moby(trace_result.x18) != 0) {
                    hero->swing_blocked = 1;
                    sound_play_moby(2, 0, wrench);
                    wrench_spawn_hit_sparks(wrench, hero);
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
        if (hero->state == 0x14 && hero_anim_passed_frame(hero, 28.0f) != 0) {
            vu0_q a, b;
            sound_play_moby(2, 0, wrench);
            set_vec(&a, &hero->melee_tip_position);
            set_vec(&b, &a);
            hero_apply_gravity(-0.7f, hero, &a, &a);
            hero_apply_gravity(0.9f, hero, &b, &b);
            if (is_blocked(&a, &b)) {
                wrench_spawn_hit_sparks(wrench, hero);
            }
        }
        if (!can_hit) {
            return;
        }
        {
        WrenchHitRecord info;
        {
            f32 damage = HERO_F32(0x2FB0);
            f32 radius;
            f32 k;
            s32 dmg;
            s32 lv;
            vu0_q dir;

            if (multiplayer_match_mode == 1 && match_rules[0x32] != 0 && HERO_S32(0x2F14) == multiplayer_match_mode) {
                damage += damage;
            }
            if (D_0021DE38[4] != 0) {
                damage *= 4.0f;
            }
            dmg = (s32)damage;
            k = 1.0f;
            read_radius(&radius, hero, 0, dmg);
            if (hero->state == 0x14) {
                read_radius(&radius, hero, 1, dmg);
                k = 1.55f;
            }
            dir = vu0_set_xyz(dir, aim(vu0_call_c60(yaw, vf15), 1.0f));
            read_level(&lv, hero);
            if (lv >= 3) {
                damage_record_init(&info, wrench, 0x8801, radius, dir);
            } else {
                damage_record_init(&info, wrench, 0x801, radius, dir);
            }
            grow_to(&k, lv);
            info.v = vu0_resize_xy(&info.v, k);
            info.v = vu0_set_z(info.v, vu0_const_x(0x3F800000));
            info.v = vu0_set_w(info.v, vu0_w_bits(0x45AFDF66));
            info.f18 = 0;
            if (multiplayer_match_mode == 1 && hero->state == 0x14) {
                info.f19 = 3;
            } else {
                info.f19 = 2;
            }
            info.f1A = wrench->class_id;
            if (D_0021DE35 != 0) {
                info.f14 |= 0x400;
            }
            if (HERO_U8(0x2659) != 0) {
                moby_local_offset_point(HERO_HELD, 0, 1.0f, 0.0f, 1.0f);
            }
        }
        if (coll_test_swept_line(hero->melee_hilt_position, hero->melee_tip_position, hero->previous_melee_hilt_position, hero->previous_melee_tip_position, HERO_HELD, &info, 5) != 0
            && trace_result.x18 != 0 && !is_shielded() && hero->swing_blocked == 0) {
            if (trace_result.x18 == 0 || trace_result.x18->class_data == 0 || trace_result.x18->class_data->kind != 0x14) {
                hero->swing_blocked = 1;
                sound_play_moby(wrench_hit_sound(), 0, wrench);
                wrench_spawn_hit_sparks(wrench, hero);
            }
        }
        {
            Vector tip;
            vu0_q seg;
            f32 radius;

            seg = vu0_sub_xyz(hero->melee_tip_position, hero->melee_hilt_position);
            len = length_of(&seg) - 0.085f;
            seg = vu0_resize_at(&seg, len);
            tip.q = vu0_add_xyz(seg, hero->melee_hilt_position);
            radius = 0.75f;
            if (hero->state_type == 0xF) {
                radius = 0.7f;
            }
            if (hero->state == 0x14) {
                radius = 1.75f;
            }
            if (coll_test_sphere(&tip.q, radius, 0, HERO_HELD, &info) == 0) {
                return;
            }
        }
        }
        if (sphere_hit_mobys[0] != 0 && sphere_hit_mobys[0]->class_data != 0 && sphere_hit_mobys[0]->class_data->kind == 0x12) {
            return;
        }
        if (is_shielded()) {
            return;
        }
        if (hero->swing_blocked != 0) {
            return;
        }
        hero->swing_blocked = 1;
        sound_play_moby(wrench_hit_sound(), 0, wrench);
        wrench_spawn_hit_sparks(wrench, hero);
        break;
    }
    case 10:
    case 11: {
        vu0_q saved;
        s32 hit;

        afterimage_update(hero->wrench_afterimages, 0);
        wrench->parent = HERO_HELD;
        hero->f230C = 2;
        if (wrench->state == 0xA) {
            sound_keep_playing_on_moby((u8 *)hero + 0x2D34, HERO_HELD, 0xB);
        }
        object_add_rotation(wrench, 0.0f, 0.0f, 0.4072435f);
        if (hero->swing_blocked != 0 && timer_tick(&pv->return_timer) != 0) {
            hero->swing_blocked = 0;
        }
        if (HERO_U8(0x2659) == 0) {
            f32 ground, z;
            ground_below(&ground, &wrench->position);
            height_of(&z, &wrench->position);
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
        saved = wrench->position;
        if (wrench->state == 0xA) {
            vu0_q v;
            s32 close;

            drift_of(&v, &hero->f190);
            add_to(&wrench->position, &v);
            v = vu0_resize_copy(pv->throw_velocity, pv->f60);
            wrench->position = vu0_add_xyz(wrench->position, v);
            pv->f64 += 0.000787037f;
            math_approach(&pv->f60, 0.0f, pv->f64);
            if (pv->f60 == 0.0f) {
                wrench->state = 0xB;
            }
            close = 0;
            if (hero->state == 0x31 || hero->state == 0x64 || hero->state == 0x66) {
                close = 1;
            }
            if (close) {
                wrench->state = 0xB;
            }
        } else {
            vu0_q v;
            f32 dist;
            vu0_q step, way;
            s32 reached;
            s32 close;

            drift_of(&step, &hero->f190);
            reached = 0;
            add_to(&wrench->position, &step);
            func_L01_00460400(wrench);
            diff_of(&v, &hero->wrench_catch_position, &wrench->position);
            pv->f64 += 0.00025f;
            pv->f60 += pv->f64;
            dist = length_of(&v);
            if (dist / pv->f60 < 5.0f && wrench->anim_id != 1) {
                moby_set_anim(wrench, 1, 5, 0.0f);
            }
            if (dist <= pv->f60) {
                pv->f60 = dist;
                reached = 1;
            }
            way = v;
            step = resized(way, pv->f60);
            add_to(&wrench->position, &step);
            close = 0;
            if (hero->state == 0x31 || hero->state == 0x64 || hero->state == 0x66 || 32.0f < dist) {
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
                afterimage_clear(hero->wrench_afterimages);
                hero->weapon_busy = 0;
                wrench->state = 0;
            }
        }
        hit = 0;
        if (is_blocked(&saved, &wrench->position) && is_solid()) {
            if (trace_result.x18 == 0 || moby_is_crate(trace_result.x18) == 0) {
                hit = trace_result.x1C != 0;
            }
        }
        if (hit || pv->f76 != 0) {
            pv->f76 = 0;
            if (hero->swing_blocked == 0) {
                pv->return_timer = 0x1E;
                hero->swing_blocked = 1;
                sound_play_moby(2, 0, wrench);
            }
            if (wrench->state == 0xA) {
                wrench_spawn_hit_sparks(wrench, hero);
                pv->f60 *= 0.5f;
                wrench->state = 0xB;
            }
        }
        {
        WrenchHitRecord info;
        {
            f32 damage = HERO_F32(0x2FB0);
            f32 k;
            f32 radius;
            vu0_q dir;
            s32 lv;

            if (multiplayer_match_mode == 1 && match_rules[0x32] != 0 && HERO_S32(0x2F14) == multiplayer_match_mode) {
                damage += damage;
            }
            if (D_0021DE38[4] != 0) {
                damage *= 4.0f;
            }
            k = 1.2f;
            if (wrench->state == 0xB) {
                k = -0.37f;
            }
            {
                vu0_q moved;
                moved = vu0_resize_copy(pv->throw_velocity, k);
                set_vec(&dir, &moved);
            }
            read_radius(&radius, hero, 0, (s32)damage);
            read_level(&lv, hero);
            if (lv >= 3) {
                damage_record_init(&info, wrench, 0x8801, radius, dir);
            } else {
                damage_record_init(&info, wrench, 0x801, radius, dir);
            }
            info.v = vu0_set_z(info.v, vu0_const_x(0x3F800000));
            if (HERO_U8(0x2659) != 0) {
                info.v = 0;
                moby_local_offset_point(HERO_HELD, 0, k, 0.0f, 1.0f);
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
            if (hero->swing_blocked != 0) {
                return;
            }
            if (trace_result.x18 == 0) {
                return;
            }
            if (trace_result.x18->class_data != 0 && trace_result.x18->class_data->kind == 0x14) {
                return;
            }
            rec = moby_get_damage_vars(trace_result.x18);
            if (rec != 0 && rec->f24 != 0 && rec->f18 == wrench) {
                return;
            }
            middle = vector_lerp(point, trace_result.x18->position, 0.5f);
            wrench_spawn_spark_rings(&middle, 5);
            pv->return_timer = 0x1E;
            hero->swing_blocked = 1;
            sound_play_moby(wrench_hit_sound(), 0, wrench);
        }
        }
        break;
    }
    }
}
