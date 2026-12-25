/* Not matching yet: BYTES 24/888 (17 words differ) (tools/try_func.py func_L01_0049BBA0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"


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

extern s32 D_00222A9C[2];
extern s32 D_002239D0[2];

extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern f32 func_00453B10(f32, f32);
extern void func_0046BDD0(Moby *);
extern f32 func_00472690(void);
extern f32 func_004757A0(f32 *, f32, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern void func_L00_006093E8(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern Moby *func_L01_0049BF18(Moby *);
extern void func_L01_0049C0F0(Moby *, Moby *);
extern void func_L01_0049C210(Moby *);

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

static __inline__ s32 min(s32 a, s32 b) {
    return a > b ? b : a;
}

/* Whether the way to a target is shorter than the step just made. */
static __inline__ s32 is_past(f32 before, f32 now) {
    return before < now;
}

static __inline__ void set(vu0_q *v, vu0_q a) {
    *v = a;
}

static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

static __inline__ vu0_q resize3(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

static __inline__ vu0_q resize2(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_copy_in(v, length, saved);
}

static __inline__ void add_to(vu0_q *v, vu0_q a) { *v = vu0_add_xyz(*v, a); }
static __inline__ vu0_q add_at(const vu0_q *v, vu0_q a) { return vu0_add_xyz(*v, a); }
static __inline__ void add_out(vu0_q *o, const vu0_q *v, vu0_q a) { *o = vu0_add_xyz(*v, a); }
static __inline__ void resize_out(vu0_q *o, const vu0_q *v, f32 l) { *o = vu0_resize_at(v, l); }
static __inline__ vu0_q resize_v(vu0_q v, f32 l) { return vu0_resize_at(&v, l); }
static __inline__ vu0_q resize_va(vu0_q v, f32 l) { s32 acc; return vu0_resize_at_acc(&v, l, &acc); }
static __inline__ vu0_q resize_in(vu0_q v, f32 l) { vu0_q saved[2]; return vu0_resize_in(v, l, saved); }
static __inline__ vu0_q resize_ci(vu0_q v, f32 l) { vu0_q saved[2]; return vu0_resize_copy_in(v, l, saved); }
static __inline__ vu0_q resize_o(vu0_q v, f32 l) { vu0_q saved[2]; return vu0_resize_open_in(v, l, saved); }
static __inline__ vu0_q resize_p(const vu0_q *p, f32 l) { vu0_q v = *p; return vu0_resize_at(&v, l); }
static __inline__ vu0_q resize_a(const vu0_q *v, f32 l) { s32 acc; return vu0_resize_at_acc(v, l, &acc); }
static __inline__ vu0_q resize_b(const vu0_q *p, f32 l) { s32 acc; vu0_q v = *p; return vu0_resize_at_acc(&v, l, &acc); }
static __inline__ vu0_q resize_c(vu0_q v, f32 l) { s32 acc; v = vu0_resize_at_acc(&v, l, &acc); return v; }
static __inline__ vu0_q resize_d(vu0_q v, f32 l) { vu0_q w = v; s32 acc; return vu0_resize_at_acc(&w, l, &acc); }
static __inline__ void clear_w(vu0_q *v, vu0_q w) { *v = vu0_zero(); *v = vu0_set_w(*v, w); }
static __inline__ vu0_q zero_w(vu0_q w) { return vu0_set_w(vu0_zero(), w); }
/* A bolt that hops from target to target: flies to the current one, hits it, picks the next and keeps a fading trail. */
void func_L01_0049BBA0(Moby *moby) {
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
        vu0_q step;
        f32 distance;
        u8 past;
        s32 count;
        s32 n;
        s32 acc;

        spark = func_004FE8D8(D_002239D0, 1.0f, func_00472690());
place = vu0_add_xyz(moby->f10, spark);
 still = zero_w(vu0_w_bits(0x3DCCCCCD));        tail = resize_va(moby->fE0, 0.083333336f);
        set_w(&tail, vu0_w_bits(0x3DCCCCCD));
        func_L00_006093E8(&place, &still, &tail, 0xFF2040FF, 0xFF2040FF, 20, 20, 20, -1);
        way = vu0_scale_xyz(vars->f0->f0, vu0_const_x(0x3A800000));
        way = vu0_sub_xyz(way, moby->f10);
        distance = length_of(way);
        vars->f10 = vu0_scale_xyz(way, vu0_float_x(0.5f / distance));
        moby->f10 = vu0_add_xyz(moby->f10, vars->f10);
        moby->fF8 = func_00453B10(moby->fF8, 0.20362174f);
        past = is_past(distance, distance_xy(moby->f10, vars->f0->f10));
        if (past) {
            func_L01_0049C0F0(moby, vars->f0);
            vars->f0 = func_L01_0049BF18(moby);
        }
        vars->f4 = (vars->f4 + 1) % 30;
        n = vars->f8 + 1;
        count = n <= 30 ? n : 30;
        vars->f8 = count > 0 ? count : 1;
        *(vu0_q *)((u8 *)vars + vars->f4 * 16 + 0x20) = moby->f10;
        set_w(&vars->f20[vars->f4].q, vu0_w_bits(0));
    } else {
        func_0046BDD0(moby);
        return;
    }
    for (i = 0; i < 30; i++) {
        f32 fade;

        if (vars->f20[i].f[3] > 0.0f) {
            fade = vars->f20[i].f[3];
            func_004757A0(&fade, 0.0f, 0.05f);
            set_w(&vars->f20[i].q, vu0_load_w(fade));
        }
    }
    func_004493E8(D_00222A9C, func_L01_0049C210, moby);
}
