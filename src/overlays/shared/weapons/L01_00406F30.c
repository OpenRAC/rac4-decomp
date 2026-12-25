/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x26E4];
    s32 f26E4;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Moby *f2EF0;
    u8 pad2EF4[0x2F10 - 0x2EF4];
    s32 f2F10;
    s32 f2F14;
} Player;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    Player *f40;
    u8 f44;
    u8 pad45[3];
    Moby *f48;
    Moby *f4C;
} Vars;

/* The points that the shots of a target went through. */
typedef struct {
    vu0_q f0[15];
    u8 padF0[5];
    u8 fF5;
} Pending;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *fAC;
    u8 padB0[8];
    Moby *fB8;
    s16 fBC;
    u8 padBE[0xF8 - 0xBE];
    f32 fF8;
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
    vu0_q f0;
    Moby *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
} Damage;

/* What the last trace hit: the moby, the place and the normal there. */
typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    s32 f1C;
    vu0_q f20[3];
} Hit;

typedef struct {
    u8 pad0[0x20];
    struct {
        Moby *f0;
        u8 pad4[0x2C];
    } f20[1];
} Hits;

typedef struct {
    u8 pad0[0x104];
    s32 hits[20];
    s32 misses[83];
} Stats;

typedef struct {
    void (*f0)(s32);
} Hook;

extern Stats hero_stats[];
extern s32 D_0021E824;
extern f32 damage_bonus_per_mod;
extern Hit trace_result;
extern Hits D_00243800;
extern Player *hero_pointers[];

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, Damage *);
extern s32 func_00442EC0(vu0_q *, vu0_q *, s32, Moby *, s32, Hits *);
extern f32 math_atan2(f32, f32);
extern f32 angle_distance(f32, f32);
extern Hook *class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);
extern void moby_set_state(Moby *, s32, s32);
extern void moby_damage_queue(Moby *, Damage *);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void func_L01_00406810(Moby *, vu0_q, vu0_q, Moby *);
extern f32 func_L01_0063AEE8(Player *, s32, f32, f32, f32);
extern void func_L01_006517F8(vu0_q *);

/* Reads the parent of a moby. */
static __inline__ void read_parent(Moby **parent, const Moby *m) {
    *parent = m->fB8;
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

    return ((p1 = m->fB8) != 0) ?
           (((p2 = p1->fB8) != 0) ?
            (((p3 = p2->fB8) != 0) ?
             (((p4 = p3->fB8) != 0) ?
              (((p5 = p4->fB8) != 0) ?
               (((p6 = p5->fB8) != 0) ?
                (((p7 = p6->fB8) != 0) ?
                 (((p8 = p7->fB8) != 0) ? &p8->f10 : &p7->f10)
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
    func_00453BF8(root_of(moby)->fF8, func_004539F0(x_of(&(target)->f10) - x_of(root_place(moby)), \
                                                    y_of(&(target)->f10) - y_of(root_place(moby))))

/* Whether a moby is there and in use. */
#define is_live(m) ((m) != 0 && (m)->f20 != 0xFE && (m)->f20 != 0xFD)

/* Whether a moby is alive and of one of two kinds. */
static __inline__ s32 is_target(Moby *moby) {
    s32 valid = 0;

    if (moby != 0 && moby->f20 != 0xFE && moby->f20 != 0xFD && (moby->fBC == 0x186D || moby->fBC == 0x10A9)) {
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
        index = hero_pointers[index]->f2F14;
    } else {
        index = -1;
    }
    return index;
}

/* What lies between two points, for the shot of a player. */
static __inline__ s32 trace(s32 index, vu0_q *from, vu0_q *to, s32 mode, Moby *skip, Damage *damage) {
    s32 hit;

    func_004EE000(owner_of(index));
    hit = coll_test_line(from, to, mode, skip, damage);
    if (hit != 0) {
        if (is_target(trace_result.f18) && in_state(trace_result.f18, 3)) {
            moby_set_state(trace_result.f18, 4, -1);
        }
    }
    func_004EE150();
    return hit;
}

/* Points a push along a direction, one up. */
static __inline__ void set_push(Damage *damage, vu0_q push) {
    damage->f0 = push;
    damage->f0 = vu0_set_z(damage->f0, vu0_const_x(0x3F800000));
    damage->f0 = vu0_set_w(damage->f0, vu0_w_bits(0x45AFDF66));
}

/* Notes a point that a shot went through for the moby it was meant for. */
static __inline__ void add_pending(Moby *moby, vu0_q point) {
    Moby *target = moby->fAC->f48;

    if (is_live(target)) {
        Pending *pending = (Pending *)target->fAC;

        if (pending->fF5 < 15) {
            ((vu0_q *)pending)[pending->fF5] = point;
            pending->fF5++;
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
void func_L01_00406F30(Moby *moby, Reach *reach, Damage *damage) __attribute__((register_precision(s6, 128)));

void func_L01_00406F30(Moby *moby, Reach *reach, Damage *damage) {
    Vars *vars = moby->fAC;
    Player *player = vars->f40;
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
        func_L01_006517F8(m);
        power = alpha_mod_installed_count(vars->f40->f26E4, 3, 4) * damage_bonus_per_mod * 0.5f + 0.5f;
        quat = vu0_scale(turn_quat(vars->f20, spread, vf15), vu0_root2_x());
        front = vu0_spin(vars->f0, quat);
        from.q = vars->f30;
        target = vars->f4C;
        if (vars->f44 == 0 && is_live(target)) {
            s32 found = 0;

            if (D_0021E824 == 1) {
                Hits *hits;
                s32 k, n;
                f32 angle = angle_to(moby, target);
                f32 far = length(between(&moby->f10, &target->f10));

                range = smaller(far + 0.1f, range);
                damage->f1C = func_L01_0063AEE8(player, 3, range, far, angle);
                hits = &D_00243800;
                n = func_00442EC0(&from.q, &target->f10, 0, moby, 0, hits);
                for (k = 0; k < n; k++) {
                    if (hits->f20[k].f0 != 0 && hits->f20[k].f0->fBC == 0x10A9) {
                        found = 1;
                    }
                }
            }
            set_push(damage, vu0_resize_copy(between(&target->f10, &moby->f10), power));
            if (!found && 0.0f < damage->f1C) {
                moby_damage_queue(target, damage);
            }
            vars->f4C = 0;
        }
        middle = 2;
        for (i = 0; i < 5; i++) {
            if (abs_asm(middle - i) == vars->f44) {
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

                        set_ends(&from.q, &to.q, &vars->f30, dir, range);
                        set_push(damage, vu0_scale_xyz(dir, vu0_load_x_spilled(power)));
                        hit = trace(player->f2F10, &from.q, &to.q, 0, vars->f40->f2EF0, 0);
                        if (hit != 0) {
                            vu0_q normal, spot;

                            if (is_live(trace_result.f18) && trace_result.f18 != moby) {
                                if (D_0021E824 == 1) {
                                    f32 angle = angle_to(moby, trace_result.f18);

                                    damage->f1C = func_L01_0063AEE8(player, 3, range,
                                                                    length(between(&moby->f10, &trace_result.f18->f10)), angle);
                                }
                                if (damage->f1C != 0.0f) {
                                    moby_damage_queue(trace_result.f18, damage);
                                    struck = 1;
                                }
                            }
                            take_hit(&spot, &normal, trace_result.f20);
                            vu0_normalize(&normal);
                            func_L01_00406810(moby, spot, normal, trace_result.f18);
                        } else if (rand_below(2) == 0) {
                            add_pending(moby, to.q);
                        }
                        if (D_0021E824 != 1) {
                            if (struck) {
                                count_hit(vars->f40->f2F10, 3);
                            } else {
                                count_miss(vars->f40->f2F10, 3);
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
        qzero(&damage->f0);
        vars->f44++;
        if (middle < vars->f44) {
            moby_set_state(moby, 1, -1);
        }
    }
}
