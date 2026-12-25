/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 24/2388 (7 words differ).
 * Check: python3 tools/check_func.py --version pal func_L15_004EAA00 nonmatching/pal/l15_control_level/func_L15_004EAA00.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    vu0_q way;
    Moby *target;
    s32 *mode;
    f32 *share;
    f32 phase;
    s32 timer;
    f32 damage;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x6A - 0x21];
    u16 time;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
};

typedef struct {
    u8 pad00[0x18];
    Moby *moby;
} Hit;

extern Hit D_00239840;
extern s32 D_00222518;

extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, void *);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern s32 func_00453CE8(s32 *);
extern f32 func_00454158(f32);
extern void func_0046C6B0(Moby *);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 func_004E3078(s32, s32, void *, void *, s32);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern void func_L15_004E55D0(Moby *, vu0_q *, f32, f32);
extern void func_L15_004EB358(Moby *);
extern f32 func_L15_004EC0F8(Moby *);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The same as a vector: the product is in x. */
static __inline__ vu0_q dot_x(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xyz(vu0_mul(a, b), vu0_ones());
    return saved[0];
}

/* The vector v at length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q unit = v;

    vu0_normalize(&unit);
    return unit;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The same, read out of the vector by an instruction of its own. */
static __inline__ f32 length_x(vu0_q v) {
    vu0_q saved[2];

    return vec_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The length as a vector. */
static __inline__ vu0_q length_q(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved);
}

static __inline__ vu0_q dot_acc(vu0_q a, vu0_q b, s32 *acc) {
    vu0_q saved[1];

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), *acc);
    return saved[0];
}

static __inline__ vu0_q length_acc(vu0_q v, s32 *acc) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), *acc), saved);
}

/* A sum that the program also keeps on the stack. */
static __inline__ vu0_q kept(vu0_q sum) {
    vu0_q saved[1];

    saved[0] = sum;
    return saved[0];
}

/* The root of a sum. */
static __inline__ vu0_q root_of(vu0_q sum) {
    vu0_q saved[2];

    return vu0_sqrt_into(sum, saved, sum);
}

/* The cross product written straight to out; the program never sets out's w. */
#define cross_to(out, a, b, acc)                                                 \
    {                                                                            \
        __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));         \
        __asm__("vopmsub.xyz %0, %2, %3" : "=j"(out) : "l"(acc), "j"(b), "j"(a)); \
    }

/* The vector v at a length, written straight to out; a zero vector stays zero. */
#define resize_to(out, v, length)                                                       \
    {                                                                                   \
        vu0_q r_, sum_, scale_;                                                         \
        s32 bits_, q_, word_;                                                           \
        r_ = (v); __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(length)); __asm__("qmtc2.ni %1, %0" : "=j"(scale_) : "r"(word_)); out = r_; sum_ = vu0_sum_lo_xyz(vu0_mul(out, out), vu0_ones()); __asm__("vrsqrt Q, %1x, %2x" : "=h"(q_) : "j"(scale_), "j"(sum_));\
        sum_ = kept(sum_);                                                              \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum_));                           \
        if (bits_) {                                                                    \
            __asm__("vwaitq" : : "h"(q_));                                              \
            __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q_) : "0"(r_));             \
        } else {                                                                        \
            __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));                             \
        }                                                                               \
    }

static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) { *out = vu0_sub_xyz(*a, *b); }

#define cross_by(out, a, b, acc)                                                 \
    {                                                                            \
        vu0_q a_ = *(a), b_ = *(b), r_;                                          \
        __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a_), "j"(b_));       \
        __asm__("vopmsub.xyz %0, %2, %3" : "=j"(r_) : "l"(acc), "j"(b_), "j"(a_)); \
        *(out) = r_;                                                             \
    }

static __inline__ void cross_fn(vu0_q *out, const vu0_q *a, const vu0_q *b, s32 *acc) {
    __asm__("vopmula.xyz ACC, %1, %2" : "=l"(*acc) : "j"(*a), "j"(*b));
    __asm__("vopmsub.xyz %0, %2, %3" : "=j"(*out) : "l"(*acc), "j"(*b), "j"(*a));
}

/* A vector scaled to a length. */
static __inline__ vu0_q to_length(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* Whether a state has just begun; marks it as begun. */
static __inline__ s32 begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Whether the last hit was a live object of one of the two shielded classes. */
static __inline__ s32 hit_shield(Hit *hit) {
    Moby *moby = hit->moby;
    s32 valid = 0;

    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD && (moby->class_id == 0x186D || moby->class_id == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for a hit between two points; a shield that is up is told. */
static __inline__ s32 find_hit(vu0_q *from, vu0_q *to, s32 flags, void *skip, void *damage) {
    s32 hit;

    func_004EF038(-1);
    hit = func_004416B0(from, to, flags, skip, damage);
    if (hit) {
        if (hit_shield(&D_00239840)) {
            Moby *shield = D_00239840.moby;

            if ((u8)(shield->state ^ 3) == 0) {
                func_00474368(shield, 4, -1);
            }
        }
    }
    func_004EF188();
    return hit;
}

/* Whether the shot is over its owner. */
static __inline__ s32 is_above(Moby *moby) {
    s32 above = vec_z(moby->parent->pos) - 2.0f < vec_z(moby->pos);

    return (u8)above;
}

/* Whether the shot has flown past its target, or is told to give up. */
static __inline__ s32 has_passed(Moby *moby, Vars *vars, const vu0_q *to) {
    s32 passed = 0;

    if ((moby->time >= 51 && dot(*to, vars->way) < 0.0f) || *vars->mode == 2) {
        passed = 1;
    }
    return (u8)passed;
}

/* Runs a shot that circles its owner, flies after its target and then straight on until it hits something. */
void func_L15_004EAA00(Moby *moby) {
    Vars *vars = moby->vars;

    switch (moby->state) {
    case 0: {
        vu0_q center = vu0_add_z(moby->parent->pos, vu0_const_x(0xBF800000));
        vu0_q away, along, flat, side, next, move, step;
        f32 radial, speed, gap, wanted;
        f32 sway;
        s32 acc;

        away = unit_of(vu0_sub_xyz(moby->pos, center));
        along = vu0_scale_xyz(away, kept(vu0_sum_acc(vu0_mul(away, vars->way), vu0_ones(), acc)));
        flat = vars->way;
        flat = vu0_sub_xyz(flat, along);
        cross_fn(&side, &away, &flat, &acc);
        gap = vu0_read_x(root_of(vu0_sum_acc(vu0_square(vu0_sub_xyz(center, moby->pos)), vu0_ones(), acc))) - 6.0f;
        vu0_store_x(&radial, root_of(vu0_sum_acc(vu0_square(along), vu0_ones(), acc)));
        if (gap < 0.0f) {
            wanted = sqrt_asm(gap * -2.0f * 30.0f);
        } else {
            wanted = -sqrt_asm(gap * 2.0f * 30.0f);
        }
        func_00476080(&radial, wanted * 0.020000001f, 0.012f);
        resize_to(step, away, radial);
        {
            vu0_q push = step;

            sway = func_00454158(vars->phase / 50.0f) * 0.3f;
            step = vu0_resize_at(&side, sway);
            move = vu0_add_xyz(flat, step);
            vu0_store_x(&speed, root_of(vu0_sum_acc(vu0_square(move), vu0_ones(), acc)));
            func_00476080(&speed, 0.3f, 0.004f);
            move = vu0_resize_at(&move, speed);
            vars->way = vu0_add_xyz(move, push);
            moby->pos = vu0_add_xyz(moby->pos, vars->way);
        }
        switch (*vars->mode) {
        case 1:
            if (!func_00472E40(4) && !(*vars->share > 1.5f)) {
                f32 least = *vars->share + 1.0f;

                if (!(func_L15_004EC0F8(moby) < least) && !is_above(moby) &&
                    !(dot(vu0_sub_xyz(moby->pos, moby->parent->pos), moby->parent->basis[0]) < 0.0f)) {
                    f32 share = func_L15_004EC0F8(moby);

                    *vars->share = fmax_asm(*vars->share, share);
                    func_00474368(moby, 1, -1);
                }
            }
            break;
        case 2:
            func_00474368(moby, 2, -1);
            break;
        }
        break;
    }
    case 1: {
        vu0_q step, dir;
        vu0_q to = vu0_sub_xyz(vars->target->pos, moby->pos);
        dir = to;

        if (has_passed(moby, vars, &to)) {
            func_00474368(moby, 2, -1);
        } else {
            vu0_q next, turn;

            dir = vu0_add_z(dir, vu0_const_x(0x3ECCCCCD));
            if (vec_z(dir) < -1.0f) {
                dir = vu0_add_z(dir, vu0_float_x(vec_z(dir) * 0.5f));
            }
            dir = to_length(dir, 0.6f);
            step = vu0_sub_xyz(dir, vars->way);
            step = vu0_resize_at(&step, 0.012f);
            vars->way = vu0_add_xyz(vars->way, step);
            next = vu0_add_xyz(moby->pos, vars->way);
            if (find_hit(&moby->pos, &next, 0, moby, 0)) {
                func_L15_004E55D0(moby, &moby->pos, 1.5f, vars->damage);
                func_004E3078(0x1E, 0, moby, 0, 0x260B);
                func_0046C6B0(moby);
                return;
            } else {
                f32 share;

                moby->pos = next;
                share = func_L15_004EC0F8(moby);
                *vars->share = fmax_asm(*vars->share, share);
            }
        }
        break;
    }
    case 2: {
        vu0_q next;

        if (begins(moby)) {
            vars->timer = func_00472E70(90, 90);
        }
        next = vu0_add_xyz(moby->pos, vars->way);
        if (find_hit(&moby->pos, &next, 0, moby, 0)) {
            func_L15_004E55D0(moby, &moby->pos, 0.0f, 0.0f);
            func_004E3078(0x1E, 0, moby, 0, 0x260B);
            func_0046C6B0(moby);
            return;
        }
        if (func_00453CE8(&vars->timer)) {
            func_0046C6B0(moby);
            return;
        }
        moby->pos = next;
        break;
    }
    }
    func_00449A28(&D_00222518, func_L15_004EB358, moby);
    moby->time++;
}
