/* Not matching yet: SIZE ours 5000 / disc 5024 (tools/try_func.py func_L01_004F3818 --diff). Not part of the build. */
/* cflags: -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

/* Move the two feet between the four contact points and settle the legs on the ground. */

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    vu0_q r[3];
} Matrix;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 f20;
    u8 pad21[0xB8 - 0x21];
    struct MobyType *fB8;
    u8 padBC[0xC0 - 0xBC];
    Matrix mtx;
} Moby;

struct MobyType {
    u8 pad0[0xBC];
    s16 fBC;
};

typedef struct { vu0_q q; } Quad;

typedef struct Vars Vars;

typedef struct {
    u8 pad0[0x40];
    vu0_q *(*get)(struct MobyType *);
} Vt;

struct Vars {
    u8 pad0[0x14];
    f32 f14;
    f32 f18;
    u8 pad1C[0x30 - 0x1C];
    f32 f30;
    u8 pad34[0x3A - 0x34];
    u8 f3A;
    u8 pad3B;
    f32 f3C;
    u8 pad40[0x4C - 0x40];
    Vt *vt;
    s32 foot[2];       /* 0x50 */
    s32 timer[2];      /* 0x58 */
    f32 f60[2];        /* 0x60 */
    f32 f68[2];        /* 0x68 */
    f32 f70[2];        /* 0x70 */
    s32 f78[2];        /* 0x78 */
    Vec f80[2];      /* 0x80 */
    Vec fA0[2];      /* 0xA0 */
    u8 padC0[0xC8 - 0xC0];
    s16 surface[4];    /* 0xC8 */
    u8 padD0[0x230 - 0xD0];
    Vec f230[4];     /* 0x230 */
    Vec f270[4];     /* 0x270 */
    u8 grounded[4];    /* 0x2B0 */
    f32 ground[4];     /* 0x2B4 */
    s8 owner[4];       /* 0x2C4 */
    u8 pad2C8[0x2D8 - 0x2C8];
    f32 f2D8[4];       /* 0x2D8 */
    u8 pad2E8[0x3F8 - 0x2E8];
    f32 f3F8;
};

extern s32 D_0021DDB8;
extern u8 *D_00222D14;
extern s32 D_003ABA90[][2];
extern s32 func_00453568(void *);
extern s32 func_004534D0(void *);
extern s32 func_00472590(s32, s32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_00475AD0(f32 *, f32 *, f32, f32, f32, f32);
extern void func_00476158(f32 *, f32, f32, f32, f32);
extern s32 func_004E1F90(s32, s32, void *);
extern vu0_q func_004FE080(vu0_q, f32);
extern void func_004FE1F0(Matrix *, f32);
extern f32 func_L01_004EE5D8(void *, void *);
extern f32 func_L01_004F3028(vu0_q, s32 *, f32);
extern s32 func_L01_004F3128(void *, s32, s32 *);
extern void func_L01_004F32D0(Moby *, Vars *, vu0_q *);
extern void func_L01_004F5B18(Moby *, Vars *, s32, s32);
extern void func_L01_004F6448(Moby *, Vars *, s32);

static __inline__ f32 getW(Vec *v) {
    return v->w;
}

static __inline__ vu0_q *at(Vec *v) {
    return (vu0_q *)v;
}

/* The point turned by the rows of the matrix and moved to its origin. */
static __inline__ vu0_q turnPoint(vu0_q v, const vu0_q *m, vu0_q origin) {
    vu0_q r;
    f32 acc;

    __asm__("vmulax.xyzw ACC, %1, %2x" : "=f"(acc) : "j"(m[0]), "j"(v));
    __asm__("vmadday.xyzw ACC, %2, %3y" : "=f"(acc) : "0"(acc), "j"(m[1]), "j"(v));
    __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=f"(acc) : "0"(acc), "j"(m[2]), "j"(v));
    __asm__("vmaddw.xyzw %0, %2, $vf0w" : "=j"(r) : "f"(acc), "j"(origin));
    return r;
}

static __inline__ vu0_q nil(void) {
    return vu0_const_x(0);
}

static __inline__ vu0_q flat(vu0_q v) {
    return vu0_set_z(v, nil());
}

static __inline__ vu0_q addXY(vu0_q a, vu0_q b) {
    __asm__("vadd.xy %0, %0, %1" : "+j"(a) : "j"(b));
    return a;
}

/* The length of the vector on the ground plane. */
static __inline__ f32 lengthXY(vu0_q v) {
    vu0_q root;
    vu0_q saved[2];

    root = vu0_sqrt_slot_x(vu0_sum_xy(vu0_square(v)), &saved[0]);
    saved[1] = root;
    return vu0_read_x(root);
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 lengthSquaredXY(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

static __inline__ f32 dotXYZ(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &sum[0]);
    return vu0_read_x(sum[0]);
}

static __inline__ f32 dotXYZ1(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    vu0_q one;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(one));
    one = vu0_sum_xyz(vu0_mul(a, b), one);
    sum[0] = one;
    return vu0_read_x(sum[0]);
}

/* Scales the vector to the length on the ground plane. */
static __inline__ vu0_q resizeXY(vu0_q v, f32 length) {
    vu0_q r, sum, scale;
    vu0_q saved[2];
    s32 bits;

    scale = vu0_move_x(length);
    r = v;
    sum = vu0_sum_xy(vu0_square(r));
    __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2" : "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xy %0, %0, Q" : "=j"(r) : "0"(v));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "+j"(r));
    }
    return r;
}

static __inline__ s32 isLess(f32 a, f32 b) {
    s32 less = a < b;

    return (u8)less;
}

static __inline__ s32 isLessEq(f32 a, f32 b) {
    s32 less = a <= b;

    return (u8)less;
}

#define Q(v) (*(vu0_q *)&(v))

/* Whether the side may step in this frame: two sides take turns over four frames. */
static __inline__ s32 isTurn(Moby *moby, s32 side) {
    s32 id = ((u8 *)moby - D_00222D14) >> 8;
    s32 turn = 1;

    if ((D_0021DDB8 + id) % 4 != side * 2) {
        turn = 0;
    }
    return turn;
}

void func_L01_004F3818(Moby *moby, Vars *vars) {
    f32 weight[4];
    Matrix turn;
    s32 surf;
    s32 j;
    s32 best;
    Quad target;
    Quad foot;
    Quad step;
    Quad delta;
    Quad side;
    Quad other;
    vu0_q *up;
    Quad drag;
    s32 i;
    s32 k;
    s32 s;
    s32 any;
    s32 hit;
    s32 count;
    s32 played;
    f32 r1;
    f32 r2;
    f32 r3;
    f32 speed;
    f32 lag;
    f32 near_;
    f32 far_;
    f32 total;
    f32 most;
    f32 stride;
    f32 rise;
    f32 d;
    f32 h;

    up = vars->vt->get(moby->fB8);
    func_00453568(&vars->f3A);
    r1 = func_004756D0(150.0f, 1.0f, vars->f3C);
    r2 = func_004756D0(350.0f, 15.0f, vars->f3C);
    r3 = func_004756D0(300.0f, 0.1f, vars->f3C);
    speed = ratio(lengthXY(*up), 0.10000001f);
    best = -1;
    speed = speed / vars->f30;
    speed = speed < 1.0f ? speed : 1.0f;
    lag = 1.0f - speed * 0.8f;
    far_ = lag * 2.1f;
    drag.q = func_004FE080(flat(vu0_scale_xyz(*up, vu0_const_x(0x41700000))), (1.0f - lag) * 2.1f);
    any = 0;
    foot.q = drag.q;
    total = 0.0f;
    most = 0.0f;
    d = func_004756D0(70.0f, 50.0f, vars->f3C);
    func_004FE1F0(&turn, d * vars->f3F8);
    near_ = lag * 0.6f;

    for (i = 0; i < 4; i++) {
        if (vars->owner[i] >= 0) {
            any = 1;
        } else {

            target.q = Q(vars->f230[i]);
            target.q = vu0_sub_z(target.q, vu0_load_x(vars->f18));
            target.q = vu0_turn(target.q, moby->mtx.r);
            side.q = target.q;
            target.q = vu0_add_xyz(target.q, vu0_add_xyz(moby->pos, drag.q));
            d = lengthXY(vu0_sub_xyz(target.q, Q(vars->f270[i])));
            if (d < near_) {
                weight[i] = 0.0f;
            } else {
                weight[i] = (d - near_) / (far_ - near_) * 100.0f;
                other.q = vu0_add_xyz(vu0_turn(side.q, turn.r), vu0_add_xyz(moby->pos, drag.q));
                d = lengthXY(vu0_sub_xyz(other.q, Q(vars->f270[i])));
                if (d < near_) {
                    target.q = other.q;
                    weight[i] = 0.0f;
                } else {
                    d = (d - near_) / (far_ - near_) * 100.0f;
                    if (weight[i] < d) {
                        weight[i] = d;
                        target.q = other.q;
                    }
                }
            }
            if (0.0f < weight[i]) {
                Quad point; point.q = target.q;

                func_L01_004F32D0(moby, vars, &point.q);
                if (0.01f < lengthSquaredXY(vu0_sub_xyz(target.q, point.q))) {
                    delta.q = vu0_sub_xyz(point.q, Q(vars->f270[i]));

                    d = lengthXY(delta.q);
                    if (d < near_) {
                        weight[i] = 0.0f;
                    } else {
                        weight[i] = (d - near_) / (far_ - near_) * 100.0f;
                    }
if (isLess(0.0f, dotXYZ1(delta.q, *up))) d = -d;
                }
            }
            total += weight[i];
            if (most < weight[i]) {
                best = i;
                most = weight[i];
            }
        }
    }

    d = total * most * 0.0001f;
    stride = d * 0.25f + 1.0f;
    rise = d * 0.5f + 1.0f;
    stride = stride < 2.0f ? stride : 2.0f;
    rise = rise < 2.0f ? rise : 2.0f;
    rise += func_004756D0(1.0f, 5.0f, vars->f3C);
    stride += func_004756D0(1.0f, 4.0f, vars->f3C);
    if (any) {
        target.q = drag.q;
        foot.q = vu0_add_xyz(func_004FE080(flat(vu0_scale_xyz(*up, vu0_const_x(0x41A00000))), (1.0f - lag) * 2.1f), target.q);
    }

    for (j = 0; j < 2; j++) {
        s = vars->foot[j];
        if (s != -1) {
            Quad point;
            f32 low;
            f32 mid;
            f32 high;
            s32 done;

            vars->timer[j]++;
            hit = 1;
            if (getW(&vars->fA0[j]) < 0.0f) {
                hit = 1;
            } else if (moby->fB8->fBC == 0x2722) {
                hit = isTurn(moby, j);
            } else {
                if (D_0021DDB8 % 2 != j) {
                    hit = 0;
                }
            }
            if (r2 < most && vars->timer[j] >= 16) {
                vars->f60[j] = 0.0f;
            }
            low = stride * 0.0055555557f;
            mid = stride * 0.008333334f;
            high = stride * 0.6666667f;
            if (hit) {
                point.q = vu0_sub_xyz(Q(vars->f80[j]), moby->pos);
                point.q = vu0_turn(point.q, turn.r);
                point.q = vu0_add_xyz(point.q, vu0_add_xyz(moby->pos, foot.q));
                func_L01_004F32D0(moby, vars, &point.q);
                *at(&vars->fA0[j]) = point.q;
            } else {
                point.q = *at(&vars->fA0[j]);
            }
            delta.q = vu0_sub_xyz(point.q, Q(vars->f270[s]));
            __asm__("vaddx.z %0, $vf0, %1x" : "+j"(delta.q) : "j"(nil()));
            func_00476158(&vars->f70[j], lengthXY(delta.q), low, mid, high);
            step.q = resizeXY(delta.q, vars->f70[j]);
            Q(vars->f270[s]) = addXY(Q(vars->f270[s]), step.q);
            done = vars->f60[j] <= vec_z(Q(vars->f270[s])) &&
                   lengthSquaredXY(vu0_sub_xyz(Q(vars->f270[s]), target.q)) < 0.15f / lag &&
                   (s32)(lag * 15.0f) < vars->timer[j];
            if ((u8)done) {
                vars->f60[j] = 0.0f;
            }
            if (isLess(vars->f270[s].z, vars->f60[j])) {
                func_00475AD0(&vars->f270[s].z, &vars->f68[j], vars->f60[j], rise * 0.0027777778f, rise * 0.0069444445f, rise * 0.25f);
            } else {
                f32 bottom;

                vars->f60[j] = 0.0f;
                h = vars->f68[j] - rise * 0.0069444445f;
                bottom = -(rise * 0.6666667f);
                vars->f68[j] = h > bottom ? h : bottom;
                Q(vars->f270[s]) = vu0_add_z(Q(vars->f270[s]), vu0_float_x(vars->f68[j]));
            }
            if (hit) {
                f32 ground = func_L01_004F3028(Q(vars->f270[s]), &surf, vars->f18 + 1.5f);

                vars->ground[s] = ground;
                *at(&vars->fA0[j]) = vu0_set_w(*at(&vars->fA0[j]), vu0_w_float(ground));
                vars->f78[j] = surf;
            } else {
                vars->ground[s] = getW(&vars->fA0[j]);
                surf = vars->f78[j];
            }
            if (isLessEq(vars->f270[s].z, vars->ground[s] + 0.001f)) {
                vars->grounded[s] = 1;
                vars->surface[s] = surf;
                Q(vars->f270[s]) = vu0_set_z(Q(vars->f270[s]), vu0_load_x(vars->ground[s]));
                if (vars->f68[j] < 0.0f) {
                    vars->f2D8[s] = vars->f68[j] * -0.3f;
                }
                if (isLessEq(vars->f60[j], vars->f270[s].z)) {
                    if (vars->f68[j] < 0.0f) {
                        func_L01_004F5B18(moby, vars, s, surf);
                        if (!vars->f3A) {
                            func_004E1F90(0, 0, moby);
                            vars->f3A = 10;
                        }
                    }
                    vars->foot[j] = -1;
                }
            } else {
                vars->grounded[s] = 0;
                if (func_L01_004F3128(vars, s, &surf)) {
                    vars->surface[s] = surf;
                } else if (!func_L01_004F3128(vars, s, 0)) {
                    vars->surface[s] = -1;
                }
                if (surf == 14) {
                    if (isLessEq(vars->f270[s].z, vars->ground[s] + 0.2f)) {
                        func_L01_004F6448(moby, vars, s);
                    }
                }
            }
            h = vars->f270[s].z;
            if (isLess(func_L01_004EE5D8(moby, vars), vars->f14 - h)) {
                h = vars->f14 - func_L01_004EE5D8(moby, vars);
                Q(vars->f270[s]) = vu0_set_z(Q(vars->f270[s]), vu0_float_x(h));
                vars->grounded[s] = 0;
                if (!func_L01_004F3128(vars, s, 0)) {
                    vars->surface[s] = -1;
                }
                vars->foot[j] = -1;
            }
            if (vars->foot[j] == -1) {
                vars->owner[s] = -1;
                vars->timer[j] = func_00472590(12, 30);
            }
        }
    }

    if (moby->f20 != 3) {
        for (i = 0; i < 4; i++) {
            if (vars->owner[i] == -1 && !vars->grounded[i]) {
                h = func_L01_004F3028(Q(vars->f270[i]), &surf, 0.6f);
                vars->ground[i] = h;
                if (__builtin_fabsf(h - vec_z(Q(vars->f270[i]))) < 0.5f) {
                    Q(vars->f270[i]) = vu0_set_z(Q(vars->f270[i]), vu0_float_x(h));
                    vars->grounded[i] = 1;
                    vars->surface[i] = surf;
                } else {
                    if (func_L01_004F3128(vars, i, &surf)) {
                        vars->surface[i] = surf;
                    } else if (!func_L01_004F3128(vars, i, 0)) {
                        vars->surface[i] = -1;
                    }
                    if (isLess(vars->ground[i], vec_z(Q(vars->f270[i])))) {
                        step.q = vu0_const_x(0x3E088889);
                        Q(vars->f270[i]) = vu0_sub_z(Q(vars->f270[i]), step.q);
                        h = vec_z(Q(vars->f270[i]));
                        if (isLess(func_L01_004EE5D8(moby, vars), vars->f14 - h)) {
                            h = vars->f14 - func_L01_004EE5D8(moby, vars);
                            Q(vars->f270[i]) = vu0_set_z(Q(vars->f270[i]), vu0_float_x(h));
                        }
                    }
                }
            }
        }
    }

    if (0.0f < most) {
        count = 1;
        for (j = 0; j < 2; j++) {
            if (vars->foot[j] >= 0) {
                for (k = 0; k < 2; k++) {
                    if (k != j && D_003ABA90[vars->foot[j]][k] == best) {
                        j = 2;
                        break;
                    }
                }
                break;
            }
            func_004534D0(&vars->timer[j]);
            count = count < vars->timer[j] ? vars->timer[j] : count;
        }
        if (j == 2 && (r1 < total || count == 0)) {
            played = 0;
            for (j = 0; j < 2; j++) {
                s = D_003ABA90[best][j];
                if ((vars->foot[j] < 0 || vars->foot[j] == s) && !(s != best && weight[s] < r3)) {
                    if (!played) {
                        played = 1;
                        func_004E1F90(2, 0, moby);
                    }
                    vars->timer[j] = 0;
                    vars->foot[j] = s;
                    vars->f68[j] = 0.0f;
                    vars->f70[j] = 0.0f;
                    vars->owner[s] = j;
                    if (vars->grounded[s]) {
                        d = dotXYZ(vu0_sub_xyz(Q(vars->f270[s]), moby->pos), *up);
                        vars->f60[j] = vars->f270[s].z;
                        h = vars->f270[s].z - vars->f14;
                        if (h < 0.0f) {
                            h = -h;
                            if (0.0f < d) {
                                h = h * 0.5f + 1.0f;
                            } else if (d <= 0.0f) {
                                h = 1.0f - h * 1.5f;
                            }
                        } else if (d <= 0.0f) {
                            h = h + h + 1.0f;
                        } else if (0.0f < d) {
                            h = 1.0f - h * 3.0f;
                        }
                    } else {
                        vars->f60[j] = vars->f14;
                        h = 0.0f;
                    }
                    h = speed * -0.25f * h + 1.0f;
                    h = h < 1.5f ? h : 1.5f;
                    h = h > 0.375f ? h : 0.375f;
                    vars->f60[j] += h;
                    Q(vars->f80[j]) = turnPoint(Q(vars->f230[s]), moby->mtx.r, moby->pos);
                    Q(vars->f80[j]) = vu0_set_z(Q(vars->f80[j]), vu0_load_x(vars->f60[j]));
                    func_L01_004F32D0(moby, vars, &Q(vars->f80[j]));
                    Q(vars->fA0[j]) = Q(vars->f80[j]);
                    Q(vars->fA0[j]) = vu0_set_w(Q(vars->fA0[j]), vu0_w_const(0xBF80));
                    vars->f78[j] = -1;
                }
            }
        }
    }
}
