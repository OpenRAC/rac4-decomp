/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_zero.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct Moby {
    vu0_q f0;
    vu0_q f10;
    u8 f20;
    u8 pad21[0x8B];
    struct Vars *fAC;
    u8 padB0[0x30];
    vu0_q fE0;
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Moby;

typedef struct Vars {
    Moby *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    vu0_q f10;
    Vector f20[30];
} Vars;

extern s32 D_00222B9C__pal[2];
extern s32 D_00223AD0[2];

extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern f32 func_00454328(f32, f32);
extern void func_0046C6B0(Moby *);
extern f32 func_00472F70(void);
extern f32 func_00476080(f32 *, f32, f32);
extern vu0_q func_004FF948(void *, f32, f32);
extern void func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern Moby *func_L01_0049D770(Moby *);
extern void func_L01_0049D948(Moby *, Moby *);
extern void func_L01_0049DA68(Moby *);

/* Distance between two points on the ground. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    way = vu0_mul(way, way);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(way), saved));
}

/* Length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(squares, vu0_ones(), acc), saved));
}

/* Whether the way to a target is shorter than the step just made. */
static __inline__ s32 is_past(f32 before, f32 now) {
    return before < now;
}

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* A vector at another length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_copy_apart_in(v, length, saved);
}

/* A bolt that hops from target to target: flies to the current one, hits it, picks the next and keeps a fading trail. */
void func_L01_0049D3F0(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 i;

    if (vars->f0 == NULL) {
        moby->f20 = 1;
    }
    if (moby->f20 == 0) {
        vu0_q tail;
        vu0_q place;
        vu0_q still;
        vu0_q way;
        vu0_q spark;
        vu0_q zero;
        f32 distance;
        u8 past;
        s32 count;
        s32 n;

        spark = func_004FF948(D_00223AD0, 1.0f, func_00472F70());
        place = vu0_add_xyz(moby->f10, spark);
        zero = vu0_zero_kept();
        still = zero;
        still = vu0_set_w(zero, vu0_w_bits(0x3DCCCCCD));
        tail = resize(moby->fE0, 0.10000001f);
        set_w(&tail, vu0_w_bits(0x3DCCCCCD));
        func_L00_0060C1A0(&place, &still, &tail, 0xFF2040FF, 0xFF2040FF, 17, 17, 17, -1);
        way = vu0_scale_xyz(vars->f0->f0, vu0_const_x(0x3A800000));
        way = vu0_sub_xyz(way, moby->f10);
        distance = length_of(way);
        vars->f10 = vu0_scale_xyz(way, vu0_float_x(0.6f / distance));
        moby->f10 = vu0_add_xyz(moby->f10, vars->f10);
        moby->fF8 = func_00454328(moby->fF8, 0.24434610f);
        past = is_past(distance, distance_xy(moby->f10, vars->f0->f10));
        if (past) {
            func_L01_0049D948(moby, vars->f0);
            vars->f0 = func_L01_0049D770(moby);
        }
        vars->f4 = (vars->f4 + 1) % 30;
        n = vars->f8 + 1;
        count = n <= 30 ? n : 30;
        vars->f8 = count > 0 ? count : 1;
        *(vu0_q *)((u8 *)vars + vars->f4 * 16 + 0x20) = moby->f10;
        set_w(&vars->f20[vars->f4].q, vu0_w_bits(0));
    } else {
        func_0046C6B0(moby);
        return;
    }
    for (i = 0; i < 30; i++) {
        f32 fade;

        if (vars->f20[i].f[3] > 0.0f) {
            fade = vars->f20[i].f[3];
            func_00476080(&fade, 0.0f, 0.05882353f);
            set_w(&vars->f20[i].q, vu0_load_w(fade));
        }
    }
    func_00449A28(D_00222B9C__pal, func_L01_0049DA68, moby);
}
