/* cflags: @divpad -mvu0-use-vf0-vf9 */
/* PAL near miss. BYTES 30/1068 (11 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_00478DF0 nonmatching/pal/shared/func_L01_00478DF0.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x100];
    vu0_q f100[10][15];
    Moby *fA60[10];
    s32 fA88;
    u8 padA8C[0xC];
    s32 fA98;
} Vars;

typedef struct {
    u8 pad000[0x100];
    vu0_q f100;
} PathPoint;

struct Moby {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0;
};

typedef struct {
    u8 pad00[0x14];
    f32 height;
} ObjectInfo;

extern void func_00473078(vu0_q *, f32, f32);
extern ObjectInfo *func_00476F70(Moby *);
extern vu0_q func_L01_00596328(vu0_q a, vu0_q b, vu0_q c, vu0_q d, f32 t);

/* vu0_scale_lit for the z lane. */
#define scale_z_lit(v, value) __extension__({                      \
    vu0_q v_ = (v), x_;                                            \
    __asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value)));          \
    __asm__("vmulx.z %0, %0, %1x" : "+j"(v_) : "j"(x_));            \
    v_; })

/* vu0_resize_late in steps: the vector v itself takes the product, saved[0] is the caller's slot. */
#define resize_late_into(out, v, length, saved)                                                  \
    {                                                                                            \
        vu0_q r, sum, scale;                                                                     \
        s32 bits, word, q;                                                                       \
        r = vu0_copy(v);                                                                         \
        __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));                                       \
        __asm__("vmaxw.xyzw %0, $vf0, $vf0w\n\tqmtc2.ni %2, %1" : "=j"(sum), "=j"(scale) : "r"(word)); \
        out = r;                                                                                 \
        sum = vu0_sum_xyz(vu0_mul(out, out), sum);                                                                                     \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));                          \
        saved[0] = sum;                                                                          \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));                                      \
        if (bits) {                                                                              \
            __asm__("vwaitq" : : "h"(q));                                                        \
            __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r));                                 \
        } else {                                                                                 \
            __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));                                      \
        }                                                                                        \
    }

/* vu0_lerp_into with the caller's acc, one variable for both lerps, as in vu0_lerp_acc. */
#define lerp_into_acc(r, a, b, t, acc)                                                           \
    {                                                                                            \
        vu0_q a_ = (a), b_ = (b), t_ = (t);                                                      \
        __asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc) : "j"(a_));                              \
        __asm__("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a_), "j"(t_));            \
        __asm__("vmaddx.xyz %0, %2, %3x" : "=j"(r) : "l"(acc), "j"(b_), "j"(t_), "0"(a_));       \
    }

/* Point i of a path: the points start at 0x100, 15 to a path. */
static __inline__ PathPoint *path_point(Vars *vars, s32 index, s32 i) {
    return (PathPoint *)((u8 *)vars + index * 0xF0 + i * 0x10);
}

/* The point of a path that stands i points behind another one. */
static __inline__ PathPoint *points_on(PathPoint *point, s32 i) {
    return (PathPoint *)((u8 *)point + i * 0x10);
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* vu0_w_float of the word of a float. */
static __inline__ vu0_q w_word(f32 w) {
    union { f32 f; s32 i; } word;
    u64 zw;

    word.f = w;
    __asm__("dsll32 %0, %1, 0" : "=r"(zw) : "r"(word.i));
    return vu0_upper(zw);
}

/* Bends the ten paths of a bolt from its moby to their targets, or to points in front of it. */
void func_L01_00478DF0(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q saved[2];
    vu0_q bend1, bend2, end, v;
    s32 i, j;

    for (i = 0; i < 10; i++) {
        vu0_q ahead, delta, unit, start, near, far, last, to;
        s32 acc;
        PathPoint *row, *first;
        f32 total, length;

        total = 4.0f;
        func_00473078(&bend1, total, total);
        if (vu0_lane_z(bend1) < 0.0f) {
            bend2 = scale_z_lit(bend2, -1.0f);
        }
        func_00473078(&bend2, total, total);
        if (vec_z(bend2) < 0.0f) {
            bend2 = scale_z_lit(bend2, -1.0f);
        }
        ahead = moby->fC0;
        if (i < vars->fA88 && vars->fA60[i] != 0) {
            ObjectInfo *info = func_00476F70(vars->fA60[i]);

            end = vars->fA60[i]->f10;
            if (info != 0) {
                end = vu0_add_z(end, vu0_load_x(info->height));
            }
        } else {
            func_00473078(&end, 5.0f, 10.0f);
            end = scale_z_lit(end, 0.333f);
            end = vu0_add_xyz(end, vu0_add_xyz(moby->f10, vu0_scale_lit(ahead, 15.0f)));
        }
        length = 0.3f;
        delta = vu0_sub_xyz(end, moby->f10);
        vu0_sqrt(vu0_sum_lo_xyz(vu0_square(delta), vu0_ones()), saved);
        resize_late_into(unit, delta, length, saved);
        v = end;
        start = vu0_add_xyz(moby->f10, unit);
        lerp_into_acc(near, moby->f10, v, vu0_const_x(0x3EAA7EFA), acc);
        near = vu0_add_xyz(near, bend1);
        lerp_into_acc(far, moby->f10, v, vu0_const_x(0x3F2A7EFA), acc);
        far = vu0_add_xyz(far, bend2);
        to = end;
        last = start;
        row = path_point(vars, i, 0);
        row->f100 = last;
        total = 0.0f;
        for (j = 1; j < vars->fA98; j++) {
            f32 t = (f32)j / (f32)(vars->fA98 - 1);
            vu0_q point = func_L01_00596328(start, near, far, to, t * t);

            v = point;
            total += vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(v, last)), vu0_ones()), saved));
            points_on(row, j)->f100 = point;
            points_on(row, j)->f100 = vu0_set_w(point, vu0_w_float(total));
            last = point;
        }
        first = path_point(vars, i, 0);
        first->f100 = vu0_set_w(first->f100, w_word(ratio(1.0f, ((f32 *)&points_on(first, vars->fA98)->f100)[-1])));
    }
}
