/* cflags: @divpad -mvu0-use-vf0-vf7 -fno-gcse */
/* PAL near miss. BYTES 27/1060 (12 words differ).
 * Check: python3 tools/check_func.py --version pal func_0048FAC0 nonmatching/pal/game/func_0048FAC0.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
} Moby;

typedef struct {
    u8 f0;
    u8 pad01[3];
    f32 radius;
    s32 flags;
} Info;

extern Info *func_0048FEF8(Moby *);

/* (1, 1, 1, 1), made at the place that uses it. */
#define fresh_ones() __extension__({                              \
        vu0_q ones_;                                              \
        __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones_));      \
        ones_;                                                    \
    })

/* vu0_resize_into with the ones of the caller. */
#define resize_into_by(r, v, length, weight)                                    \
    {                                                                           \
        vu0_q sum_;                                                             \
        vu0_q saved_[2];                                                        \
        s32 bits_, state_;                                                      \
                                                                                \
        vu0_resize_start(v, length , weight, r, sum_, state_);                  \
        saved_[0] = sum_;                                                       \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum_));                   \
        if (bits_) {                                                            \
            __asm__("vwaitq" : : "h"(state_));                                  \
            __asm__("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(v) );                 \
        } else {                                                                \
            __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(r));                       \
        }                                                                       \
    }

/* The sum of three products, kept in the stack as the retail code does. */
#define sum_saved(out, v, weight)                                                               \
    {                                                                                           \
        vu0_q saved_[1];                                                                        \
                                                                                                \
        __asm__("vadday.x ACC, %1, %1y" : "=m"(saved_[0]) : "j"(v));                            \
        __asm__("vmaddz.x %0, %1, %2z" : "=j"(out) : "j"(weight), "j"(v), "m"(saved_[0]));      \
        saved_[0] = out;                                                                        \
    }

static __inline__ f32 read_saved(vu0_q v)
{
    vu0_q saved[1];

    saved[0] = v;
    return vu0_read_x(v);
}

static __inline__ f32 dot_by(vu0_q a, vu0_q b, vu0_q weight)
{
    vu0_q saved[1];

    a = vu0_sum_lo_xyz(vu0_mul(a, b), weight);
    saved[0] = a;
    return vu0_read_x(a);
}

static __inline__ f32 length_squared(vu0_q v)
{
    vu0_q saved[1];

    v = vu0_sum_lo_xyz(vu0_mul(v, v), fresh_ones());
    saved[0] = v;
    return vu0_read_x(v);
}

static __inline__ s32 is_less(f32 a, f32 b)
{
    s32 r = 1;

    if (!(a < b)) {
        r = 0;
    }
    return (u8)r;
}

/* Adds up a step to a goal and the pushes of the objects near the way; returns 1 once the goal is within reach. */
s32 func_0048FAC0(vu0_q *step, vu0_q *goal, vu0_q *pos, Moby **list, s32 count, Moby *skip, s32 use_z, f32 reach, f32 speed)
{
    vu0_q way;
    vu0_q dir;
    vu0_q ones;
    f32 limit;
    s32 i;

    *step = vu0_zero_q();
    way = vu0_sub_xyz(*goal, *pos);
    if (!use_z) {
        way = vu0_set_z(way, vu0_const_x(0));
    }
    limit = reach * reach;
    for (i = 0; i < count; i++) {
        Moby *moby = list[i];

        dir = way;
        if (moby != 0 && moby != skip) {
            Info *info = func_0048FEF8(moby);

            if (info != 0) {
                vu0_q away = vu0_sub_xyz(*pos, moby->pos);
                f32 dist;
                f32 push;
                vu0_q part;

                ones = vu0_ones();
                dist = length_squared(away);

                if (info->radius * 32.0f < dist || dist <= 0.0f) {
                    continue;
                }
                push = info->radius / dist;
                if (info->flags & 1) {
                    if (info->flags & 0x10) {
                        push = -push;
                    }
                }
                part = vu0_resize_by(&away, push, ones);
                *step = vu0_add_xyz(*step, part);
                if ((info->flags & 1) && info->f0 == 0 && is_less(dot_by(away, away, ones), info->radius * info->radius)) {
                    vu0_q side;
                    vu0_q around;
                    f32 size;
                    f32 amount;

                    vu0_cross_to(side, away, dir);
                    vu0_cross_to(around, side, away);
                    size = __builtin_fabsf(push);
                    if (dot_by(around, way, ones) < 0.0f) {
                        amount = -size * 0.15f;
                    } else {
                        amount = size * 0.15f;
                    }
                    away = around;
                    resize_into_by(around, away, amount, ones);
                    *step = vu0_add_xyz(*step, around);
                }
            }
        }
    }
    if (use_z) {
        vu0_q square = vu0_mul(way, way);
        vu0_q sum = ones = vu0_ones();

        sum_saved(sum, square, sum);
        if (is_less(vu0_read_x(sum), limit)) {
            return 1;
        }
        dir = vu0_resize_by(&way, speed, ones);
        sum = vu0_add_xyz(*step, dir);
        *step = sum;
    } else {
        if (is_less(read_saved(vu0_sum_xy(vu0_square(way))), limit)) {
            return 1;
        }
        dir = vu0_resize_copy_xy(way, speed);
        *step = vu0_add_xyz(*step, dir);
        *step = vu0_set_z(*step, vu0_const_x(0));
    }
    return 0;
}
