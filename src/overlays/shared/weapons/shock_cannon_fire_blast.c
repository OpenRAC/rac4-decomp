/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *moby;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 player_index;
    s32 team;
} Player;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    vu0_q origin;
    Player *player;
    u8 sweep_step;
    u8 pad45[3];
    Moby *f48;
    Moby *f4C;
} BlastVars;

/* The points that the shots of a target went through. */
typedef struct {
    vu0_q points[15];
    u8 padF0[5];
    u8 point_count;
} PassedPoints;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    BlastVars *pvars;
    u8 padB0[8];
    Moby *parent;
    s16 class_id;
    u8 padBE[0xF8 - 0xBE];
    f32 yaw;
};

/* A vector on its own in memory. */
typedef struct {
    vu0_q q;
} Vector;

/* How wide a shot spreads. */
typedef struct {
    f32 spread;
    f32 tilt;
    f32 range;
    s32 shots_per_side;
} Reach;

typedef struct {
    vu0_q push;
    Moby *f10;
    s32 flags;
    u8 f18;
    u8 f19;
    u16 source_class;
    f32 amount;
} DamageRecord;

/* What the last trace hit: the moby, the place and the normal there. */
typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    s32 f1C;
    vu0_q f20[3];
} TraceResult;

typedef struct {
    u8 pad0[0x20];
    struct {
        Moby *f0;
        u8 pad4[0x2C];
    } f20[1];
} LineHitList;

typedef struct {
    u8 pad0[0x104];
    s32 hits[20];
    s32 misses[83];
} Stats;

typedef struct {
    void (*f0)(s32);
} Hook;

extern Stats hero_stats[];
extern s32 multiplayer_match_mode;
extern f32 damage_bonus_per_mod;
extern TraceResult trace_result;
extern LineHitList shot_line_hit_list;
extern Player *hero_pointers[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, DamageRecord *);
extern s32 coll_test_line_mobys(vu0_q *, vu0_q *, s32, Moby *, s32, LineHitList *);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_damage_queue(Moby *, DamageRecord *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void shock_cannon_queue_impact(Moby *, vu0_q, vu0_q, Moby *);
extern f32 weapon_get_distance_damage(Player *, s32, f32, f32, f32);
extern void matrix_normalize_rows_weapons(vu0_q *);

/* Reads the parent of a moby. */
static __inline__ void read_parent(Moby **parent, const Moby *m) {
    *parent = m->parent;
}

/* The last moby up the chain of parents, eight steps at most. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return (read_parent(&p1, m), p1) == 0 ? m
         : (read_parent(&p2, p1), p2) == 0 ? p1
         : (read_parent(&p3, p2), p3) == 0 ? p2
         : (read_parent(&p4, p3), p4) == 0 ? p3
         : (read_parent(&p5, p4), p5) == 0 ? p4
         : (read_parent(&p6, p5), p6) == 0 ? p5
         : (read_parent(&p7, p6), p7) == 0 ? p6
         : (read_parent(&p8, p7), p8) == 0 ? p7 : p8;
}

/* The place of the last moby up the chain of parents. */
static __inline__ vu0_q *root_place(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return ((p1 = m->parent) != 0) ?
           (((p2 = p1->parent) != 0) ?
            (((p3 = p2->parent) != 0) ?
             (((p4 = p3->parent) != 0) ?
              (((p5 = p4->parent) != 0) ?
               (((p6 = p5->parent) != 0) ?
                (((p7 = p6->parent) != 0) ?
                 (((p8 = p7->parent) != 0) ? &p8->f10 : &p7->f10)
                 : &p6->f10)
                : &p5->f10)
               : &p4->f10)
              : &p3->f10)
             : &p2->f10)
            : &p1->f10)
           : &m->f10;
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* x and y of a place in memory. */
static __inline__ void read_x(f32 *x, const vu0_q *v) {
    *x = vu0_lane_x(*v);
}

/* Stores the y of a vector. */
static __inline__ void read_y(f32 *y, const vu0_q *v) {
    *y = vu0_lane_y(*v);
}

/* Returns the x of a vector in memory. */
static __inline__ f32 x_of(const vu0_q *v) {
    f32 x;

    read_x(&x, v);
    return x;
}

/* Returns the y of a vector in memory. */
static __inline__ f32 y_of(const vu0_q *v) {
    f32 y;

    read_y(&y, v);
    return y;
}

/* The difference of two places. */
static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* Returns one point minus another. */
static __inline__ vu0_q between(const vu0_q *a, const vu0_q *b) {
    vu0_q out;

    sub_to(&out, a, b);
    return out;
}

/* The angle between where a moby's holder looks and the way to a target. */
#define angle_to(moby, target)                                                                        \
    func_00453BF8(root_of(moby)->yaw, func_004539F0(x_of(&(target)->f10) - x_of(root_place(moby)), \
                                                    y_of(&(target)->f10) - y_of(root_place(moby))))

/* Whether a moby is there and in use. */
#define is_live(m) ((m) != 0 && (m)->f20 != 0xFE && (m)->f20 != 0xFD)

/* Whether a moby is alive and of one of two kinds. */
static __inline__ s32 is_target(Moby *moby) {
    s32 valid = 0;

    if (moby != 0 && moby->f20 != 0xFE && moby->f20 != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Whether a moby is in a state. */
static __inline__ s32 in_state(Moby *moby, s32 state) {
    return (u8)(moby->f20 ^ state) == 0;
}

/* The number of the moby that a player's shots belong to, -1 for none. */
static __inline__ s32 owner_of(s32 index) {
    if (index >= 0 && hero_pointers[index] != 0) {
        index = hero_pointers[index]->team;
    } else {
        index = -1;
    }
    return index;
}

/* What lies between two points, for the shot of a player. */
static __inline__ s32 trace(s32 index, vu0_q *from, vu0_q *to, s32 mode, Moby *skip, DamageRecord *damage) {
    s32 hit;

    player_mobys_restore_collision_except(owner_of(index));
    hit = coll_test_line(from, to, mode, skip, damage);
    if (hit != 0) {
        if (is_target(trace_result.moby) && in_state(trace_result.moby, 3)) {
            moby_set_state(trace_result.moby, 4, -1);
        }
    }
    player_mobys_clear_collision();
    return hit;
}

/* Points a push along a direction, one up. */
static __inline__ void set_push(DamageRecord *damage, vu0_q push) {
    damage->push = push;
    damage->push = vu0_set_z(damage->push, vu0_const_x(0x3F800000));
    damage->push = vu0_set_w(damage->push, vu0_w_bits(0x45AFDF66));
}

/* Notes a point that a shot went through for the moby it was meant for. */
static __inline__ void add_pending(Moby *moby, vu0_q point) {
    Moby *target = moby->pvars->f48;

    if (is_live(target)) {
        PassedPoints *pending = (PassedPoints *)target->pvars;

        if (pending->point_count < 15) {
            ((vu0_q *)pending)[pending->point_count] = point;
            pending->point_count++;
        }
    }
}

/* Counts a shot that hit. */
static __inline__ void count_hit(s32 player, s32 weapon) {
    if (player < 2) {
        hero_stats[player].hits[weapon]++;
    }
}

/* Counts a shot that missed. */
static __inline__ void count_miss(s32 player, s32 weapon) {
    if (player < 2) {
        hero_stats[player].misses[weapon]++;
    }
}

/* The quaternion of a turn about a unit axis, from the sine and the cosine of half the angle. */
static __inline__ void set_axis_quat(vu0_q *out, const vu0_q *axis, vu0_q lanes) {
    vu0_q quat = vu0_axis_xyz(*axis, lanes);

    *out = vu0_sub_y_w(quat, vu0_clear(), lanes);
}

/* Returns the quaternion of a turn about a unit axis, from the lanes of half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, vu0_q lanes) {
    vu0_q out;

    set_axis_quat(&out, &axis, lanes);
    return out;
}

/* An angle in degrees as radians, and half of an angle. */
static __inline__ void to_radians(f32 *angle, f32 degrees) {
    *angle = degrees * 0.017453292f;
}

/* Stores half of an angle. */
static __inline__ void halve(f32 *half, f32 angle) {
    *half = angle * 0.5f;
}

/* Half of an angle given in degrees, in radians. */
static __inline__ f32 half_radians(f32 degrees) {
    f32 angle, half;

    to_radians(&angle, degrees);
    halve(&half, angle);
    return half;
}

/* The smaller of two numbers. */
static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

/* A vector turned by a unit quaternion. */
static __inline__ vu0_q spun(const vu0_q *v, vu0_q quat) {
    vu0_q r = *v;
    s32 acc;

    return vu0_spin_acc(r, quat, acc);
}

/* A vector turned by a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q out[1];

    out[0] = vu0_turn4(v, m);
    return out[0];
}

/* The place that a trace hit and the normal there. */
static __inline__ void take_hit(vu0_q *place, vu0_q *normal, const vu0_q *hit) {
    *normal = hit[2];
    *place = hit[0];
}

/* The two ends of a shot. */
static __inline__ void set_ends(vu0_q *from, vu0_q *to, const vu0_q *at, vu0_q dir, f32 range) {
    *to = vu0_add_xyz(*at, vu0_scale_xyz(dir, vu0_float_x(range)));
    *from = vu0_add_xyz(*at, vu0_scale_xyz(vu0_scale_xyz(dir, vu0_const_x(0x40000000)), vu0_const_x(0x3F000000)));
}

/* The quaternion of a turn of so many degrees about a unit axis. */
#define turn_quat(axis, degrees, vf15) axis_quat(axis, vu0_c60_apart_out(half_radians(degrees), vf15))

/* Fires a fan of shots: first at the moby that the weapon is locked on, then along each direction of the fans that are due,
 * and hands damage to what they meet. */
/* FAKEMATCH: the disc saves $s6, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its
 * place in the register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void shock_cannon_fire_blast(Moby *moby, Reach *reach, DamageRecord *damage) __attribute__((register_precision(s6, 128)));

void shock_cannon_fire_blast(Moby *moby, Reach *reach, DamageRecord *damage) {
    BlastVars *vars = moby->pvars;
    Player *player = vars->player;
    vu0_q m[4];

    if (reach != 0) {
        s32 count = reach->shots_per_side * 2 + 1;
        f32 spread = reach->spread;
        f32 step = spread / reach->shots_per_side;
        f32 range = reach->range;
        f32 tilt = reach->tilt;
        f32 half = tilt * 0.5f;
        s32 vf15, acc;
        /* FAKEMATCH: register pin: the word of the second half angle. Local-alloc gives it $v0, the first free register, since the
         * lanes of the first call are a VF variable that needs its general register only in reload; the disc has them the
         * other way round. */
        register s32 word __asm__("$3");
        vu0_q quat = axis_quat(vars->f20, vu0_c60_apart_out(half_radians(step), vf15));
        vu0_q back = axis_quat(vars->f20, vu0_c60_by_word(half_radians(step * 0.5f), word, vf15));

        f32 power;
        vu0_q dir;
        vu0_q front;
        Vector from, to;
        Moby *target;
        s32 i, j, middle;

        vu0_store_unit(&m[3]);
        vu0_quat_rows_by(m, quat, vf15, acc);
        matrix_normalize_rows_weapons(m);
        power = alpha_mod_installed_count(vars->player->inventory, 3, 4) * damage_bonus_per_mod * 0.5f + 0.5f;
        quat = vu0_scale(turn_quat(vars->f20, spread, vf15), vu0_root2_x());
        front = vu0_spin(vars->f0, quat);
        from.q = vars->origin;
        target = vars->f4C;
        if (vars->sweep_step == 0 && is_live(target)) {
            s32 found = 0;

            if (multiplayer_match_mode == 1) {
                LineHitList *hits;
                s32 k, n;
                f32 angle = angle_to(moby, target);
                f32 far = length(between(&moby->f10, &target->f10));

                range = smaller(far + 0.1f, range);
                damage->amount = weapon_get_distance_damage(player, 3, range, far, angle);
                hits = &shot_line_hit_list;
                n = coll_test_line_mobys(&from.q, &target->f10, 0, moby, 0, hits);
                for (k = 0; k < n; k++) {
                    if (hits->f20[k].f0 != 0 && hits->f20[k].f0->class_id == 0x10A9) {
                        found = 1;
                    }
                }
            }
            set_push(damage, vu0_resize_copy(between(&target->f10, &moby->f10), power));
            if (!found && 0.0f < damage->amount) {
                moby_damage_queue(target, damage);
            }
            vars->f4C = 0;
        }
        middle = 2;
        for (i = 0; i < 5; i++) {
            if (abs_asm(middle - i) == vars->sweep_step) {
                f32 pitch;
                s32 shots;
                Hook *hook;
                vu0_q aim = front;

                if (i == 0) {
                    pitch = half * -0.25f + 10.0f;
                } else {
                    pitch = tilt + 10.0f - i * half;
                }
                dir = spun(&aim, vu0_scale(turn_quat(vars->f10, pitch, vf15), vu0_root2_x()));
                shots = count;
                if ((i & 1) || i == 0) {
                    dir = vu0_spin_back(dir, vu0_scale_root2_apart(back));
                    shots--;
                }
                hook = class_vtable_get(0x260A, 0, 4);
                if (hook != 0) {
                    hook->f0(0);
                }
                {
                    s32 struck = 0;

                    for (j = 0; j < shots; j++) {
                        s32 hit;

                        set_ends(&from.q, &to.q, &vars->origin, dir, range);
                        set_push(damage, vu0_scale_xyz(dir, vu0_load_x_spilled(power)));
                        hit = trace(player->player_index, &from.q, &to.q, 0, vars->player->moby, 0);
                        if (hit != 0) {
                            vu0_q normal, spot;

                            if (is_live(trace_result.moby) && trace_result.moby != moby) {
                                if (multiplayer_match_mode == 1) {
                                    f32 angle = angle_to(moby, trace_result.moby);

                                    damage->amount = weapon_get_distance_damage(player, 3, range,
                                                                    length(between(&moby->f10, &trace_result.moby->f10)), angle);
                                }
                                if (damage->amount != 0.0f) {
                                    moby_damage_queue(trace_result.moby, damage);
                                    struck = 1;
                                }
                            }
                            take_hit(&spot, &normal, trace_result.f20);
                            vu0_normalize(&normal);
                            shock_cannon_queue_impact(moby, spot, normal, trace_result.moby);
                        } else if (rand_below(2) == 0) {
                            add_pending(moby, to.q);
                        }
                        if (multiplayer_match_mode != 1) {
                            if (struck) {
                                count_hit(vars->player->player_index, 3);
                            } else {
                                count_miss(vars->player->player_index, 3);
                            }
                        }
                        dir = turned(dir, m);
                    }
                }
                if (hook != 0) {
                    hook->f0(1);
                }
            }
        }
        qzero(&damage->push);
        vars->sweep_step++;
        if (middle < vars->sweep_step) {
            moby_set_state(moby, 1, -1);
        }
    }
}
