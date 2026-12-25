/* cflags: -ffast-math -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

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
typedef struct { u8 b; } Flag;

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

/* A vector of an array as a quadword, by address. */
static __inline__ vu0_q *at(Vec *v) {
    return (vu0_q *)v;
}

static __inline__ vu0_q nil(void) {
    return vu0_const_x(0);
}

/* The vector without its height. */
static __inline__ vu0_q flat(vu0_q v) {
    return vu0_set_z(v, nil());
}

/* The length of the vector on the ground plane. */
static __inline__ f32 lengthXY(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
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

/* The same with the ones made inside the sum. */
static __inline__ f32 dotXYZ1(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_own_ones(vu0_mul(a, b));
    return vu0_read_x(saved[0]);
}

static __inline__ s32 isLessInt(s32 a, s32 b) {
    return a < b;
}

static __inline__ s32 isMore(f32 a, f32 b) {
    s32 more = b < a;

    return (u8)more;
}

static __inline__ s32 isLess(f32 a, f32 b) {
    s32 less = a < b;

    return (u8)less;
}

static __inline__ s32 isLessEq(f32 a, f32 b) {
    s32 less = a <= b;

    return (u8)less;
}

/* The kind of ground of a foot that stands on none. */
static __inline__ s16 noSurface(void) {
    return -1;
}

#define Q(v) (*(vu0_q *)&(v))

static __inline__ vu0_q get(const Vec *v) {
    return *(const vu0_q *)v;
}

/* The number of the moby in the table. */
static __inline__ s32 indexOf(Moby *moby) {
    return ((u8 *)moby - D_00222D14) >> 8;
}

/* Whether the side may step in this frame: the sides take turns. */
static __inline__ s32 isParity(s32 side) {
    s32 turn;

    if (D_0021DDB8 % 2 == side) {
        turn = 1;
    } else {
        turn = 0;
    }
    return turn;
}

/* The same over four frames, each moby shifted by its number. */
static __inline__ s32 isTurn(Moby *moby, s32 side) {
    s32 turn;

    if ((D_0021DDB8 + indexOf(moby)) % 4 == side * 2) {
        turn = 1;
    } else {
        turn = 0;
    }
    return turn;
}

/*
 * The steps of the vector arithmetic, each by value over a worker that takes addresses.
 */
static __inline__ void addTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q added(vu0_q a, vu0_q b) {
    vu0_q r;

    addTo(&r, &a, &b);
    return r;
}

static __inline__ void subTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_sub_xyz(*a, *b);
}

static __inline__ vu0_q apart(vu0_q a, vu0_q b) {
    vu0_q r;

    subTo(&r, &a, &b);
    return r;
}

static __inline__ void setZTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_set_z(*a, *b);
}

static __inline__ vu0_q withZ(vu0_q a, vu0_q b) {
    vu0_q r;

    setZTo(&r, &a, &b);
    return r;
}

static __inline__ void setWTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_set_w(*a, *b);
}

static __inline__ vu0_q withW(vu0_q a, vu0_q b) {
    vu0_q r;

    setWTo(&r, &a, &b);
    return r;
}

static __inline__ void addXYTo(vu0_q *r, const vu0_q *a, const vu0_q *b) {
    *r = vu0_add_xy(*a, *b);
}

static __inline__ vu0_q addedXY(vu0_q a, vu0_q b) {
    vu0_q r;

    addXYTo(&r, &a, &b);
    return r;
}

static __inline__ void turnTo(vu0_q *r, const vu0_q *a, const vu0_q *m) {
    *r = vu0_turn(*a, m);
}

static __inline__ vu0_q turned(vu0_q a, const vu0_q *m) {
    vu0_q r;

    turnTo(&r, &a, m);
    return r;
}

static __inline__ void squaredTo(f32 *r, const vu0_q *a) {
    *r = lengthSquaredXY(*a);
}

static __inline__ f32 squaredOf(vu0_q a) {
    f32 r;

    squaredTo(&r, &a);
    return r;
}

static __inline__ void flatTo(vu0_q *r, const vu0_q *a) {
    *r = flat(*a);
}

static __inline__ vu0_q flattened(vu0_q a) {
    vu0_q r;

    flatTo(&r, &a);
    return r;
}

/*
 * Moves the two feet of a walker between its four contact points and settles the legs on the ground: weighs how far each
 * point is from where it should stand, steps the feet that are under way, drops the points that carry no foot, and picks
 * the pair of points to lift next.
 */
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
    vu0_q *m;
    Quad drag;
    s32 i;
    s32 k;
    s32 s;
    s32 any;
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
    drag.q = func_004FE080(flattened(vu0_scale_xyz(*up, vu0_const_x(0x41700000))), (1.0f - lag) * 2.1f);
    any = 0;
    m = moby->mtx.r;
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
            f32 far;
            s32 acc;

            target.q = Q(vars->f230[i]);
            target.q = vu0_sub_z(target.q, vu0_load_x(vars->f18));
            target.q = vu0_turn4_row(target.q, moby->mtx.r[0], m[1], m[2], vu0_unit_r(), acc);
            side.q = target.q;
            target.q = added(target.q, added(moby->pos, drag.q));
            far = lengthXY(apart(target.q, Q(vars->f270[i])));
            if (far < near_) {
                weight[i] = 0.0f;
            } else {
                weight[i] = (far - near_) / (far_ - near_) * 100.0f;
                other.q = added(turned(side.q, turn.r), added(moby->pos, drag.q));
                far = lengthXY(apart(other.q, Q(vars->f270[i])));
                if (far < near_) {
                    target.q = other.q;
                    weight[i] = 0.0f;
                } else {
                    far = (far - near_) / (far_ - near_) * 100.0f;
                    if (weight[i] < far) {
                        weight[i] = far;
                        target.q = other.q;
                    }
                }
            }
            if (0.0f < weight[i]) {
                Quad point;
                vu0_q reach;

                point.q = target.q;
                func_L01_004F32D0(moby, vars, &point.q);
                reach = point.q;
                if (0.01f < squaredOf(apart(target.q, reach))) {
                    reach = apart(reach, Q(vars->f270[i]));
                    far = lengthXY(reach);
                    if (far < near_) {
                        weight[i] = 0.0f;
                    } else {
                        weight[i] = (far - near_) / (far_ - near_) * 100.0f;
                    }
                    /*
                     * FAKEMATCH: the disc compares the product with 0 and uses neither the result nor the length
                     * (nothing reads far from here on). flow deletes the arm and jump2 the branch; without the test
                     * the compare goes too.
                     */
                    if (isLess(0.0f, dotXYZ1(reach, *up))) {
                        far = -far;
                    }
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
    rise = d * 0.5f + 1.0f;
    stride = d * 0.25f + 1.0f;
    stride = stride < 2.0f ? stride : 2.0f;
    rise = rise < 2.0f ? rise : 2.0f;
    rise += func_004756D0(1.0f, 5.0f, vars->f3C);
    stride += func_004756D0(1.0f, 4.0f, vars->f3C);
    if (any) {
        target.q = drag.q;
        foot.q = added(func_004FE080(flattened(vu0_scale_xyz(*up, vu0_const_x(0x41A00000))), (1.0f - lag) * 2.1f), target.q);
    }

    for (j = 0; j < 2; j++) {
        s = vars->foot[j];
        if (s != -1) {
            Quad point;
            f32 low;
            f32 mid;
            f32 high;
            Flag done;
            s32 hit;
            s32 down;
            f32 height;

            vars->timer[j]++;
            if (vu0_lane_w(Q(vars->fA0[j])) < 0.0f) {
                hit = 1;
            } else if (moby->fB8->fBC == 0x2722) {
                hit = isTurn(moby, j);
            } else {
                hit = isParity(j);
            }
            if (r2 < most && vars->timer[j] >= 16) {
                vars->f60[j] = 0.0f;
            }
            low = stride * 0.0055555557f;
            mid = stride * 0.008333334f;
            high = stride * 0.6666667f;
            if (hit) {
                point.q = apart(Q(vars->f80[j]), moby->pos);
                point.q = turned(point.q, turn.r);
                point.q = added(point.q, added(moby->pos, foot.q));
                func_L01_004F32D0(moby, vars, &point.q);
                *at(&vars->fA0[j]) = point.q;
            } else {
                point.q = *at(&vars->fA0[j]);
            }
            delta.q = apart(point.q, Q(vars->f270[s]));
            delta.q = vu0_set_z(delta.q, nil());
            func_00476158(&vars->f70[j], lengthXY(delta.q), low, mid, high);
            step.q = vu0_resize_xy(&delta.q, vars->f70[j]);
            Q(vars->f270[s]) = addedXY(Q(vars->f270[s]), step.q);
            done.b = 0;
            if (vars->f60[j] <= vec_z(Q(vars->f270[s])) && squaredOf(apart(Q(vars->f270[s]), target.q)) < 0.15f / lag) {
                done.b = isLessInt((s32)(lag * 15.0f), vars->timer[j]);
            }
            if (done.b) {
                vars->f60[j] = 0.0f;
            }
            if (isMore(vars->f60[j], vu0_lane_z(Q(vars->f270[s])))) {
                func_00475AD0(&vars->f270[s].z, &vars->f68[j], vars->f60[j], rise * 0.0027777778f, rise * 0.0069444445f, rise * 0.25f);
            } else {
                f32 fall;

                vars->f60[j] = 0.0f;
                low = rise * 0.0069444445f;
                high = -(rise * 0.6666667f);
                fall = vars->f68[j] - low;
                vars->f68[j] = fall < high ? high : fall;
                Q(vars->f270[s]) = vu0_add_z(Q(vars->f270[s]), vu0_float_x(vars->f68[j]));
            }
            if (hit) {
                f32 ground = func_L01_004F3028(Q(vars->f270[s]), &surf, vars->f18 + 1.5f);

                vars->ground[s] = ground;
                *at(&vars->fA0[j]) = withW(*at(&vars->fA0[j]), vu0_w_float(ground));
                vars->f78[j] = surf;
            } else {
                vars->ground[s] = vu0_lane_w(Q(vars->fA0[j]));
                surf = vars->f78[j];
            }
            if (isLessEq(vu0_lane_z(Q(vars->f270[s])), vars->ground[s] + 0.001f)) {
                /*
                 * FAKEMATCH: nothing reads down. It is set in both arms, so loop.c neither hoists its 1 nor joins it with
                 * the 1 of hit, and the disc makes the 1 here, behind the address.
                 */
                vars->grounded[s] = down = 1;
                vars->surface[s] = surf;
                Q(vars->f270[s]) = withZ(Q(vars->f270[s]), vu0_load_x(vars->ground[s]));
                if (vars->f68[j] < 0.0f) {
                    vars->f2D8[s] = vars->f68[j] * -0.3f;
                }
                if (isLessEq(vars->f60[j], vu0_lane_z(Q(vars->f270[s])))) {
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
                vars->grounded[s] = down = 0;
                if (func_L01_004F3128(vars, s, &surf)) {
                    vars->surface[s] = surf;
                } else if (!func_L01_004F3128(vars, s, 0)) {
                    vars->surface[s] = noSurface();
                }
                if (surf == 14) {
                    if (isLessEq(vu0_lane_z(Q(vars->f270[s])), vars->ground[s] + 0.2f)) {
                        func_L01_004F6448(moby, vars, s);
                    }
                }
            }
            height = vu0_lane_z(Q(vars->f270[s]));
            if (isLess(func_L01_004EE5D8(moby, vars), vars->f14 - height)) {
                f32 top = vars->f14 - func_L01_004EE5D8(moby, vars);

                Q(vars->f270[s]) = withZ(Q(vars->f270[s]), vu0_float_x(top));
                vars->grounded[s] = 0;
                if (!func_L01_004F3128(vars, s, 0)) {
                    vars->surface[s] = noSurface();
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
                f32 ground = func_L01_004F3028(Q(vars->f270[i]), &surf, 0.6f);
                vars->ground[i] = ground;
                if (__builtin_fabsf(ground - vec_z(Q(vars->f270[i]))) < 0.5f) {
                    Q(vars->f270[i]) = withZ(Q(vars->f270[i]), vu0_float_x(ground));
                    vars->grounded[i] = 1;
                    vars->surface[i] = surf;
                } else {
                    if (func_L01_004F3128(vars, i, &surf)) {
                        vars->surface[i] = surf;
                    } else if (!func_L01_004F3128(vars, i, 0)) {
                        vars->surface[i] = -1;
                    }
                    if (isLess(vars->ground[i], vec_z(Q(vars->f270[i])))) {
                        f32 h;

                        step.q = vu0_const_x(0x3E088889);
                        Q(vars->f270[i]) = vu0_sub_z(Q(vars->f270[i]), step.q);
                        h = vec_z(Q(vars->f270[i]));
                        if (isLess(func_L01_004EE5D8(moby, vars), vars->f14 - h)) {
                            f32 top = vars->f14 - func_L01_004EE5D8(moby, vars);
                            Q(vars->f270[i]) = withZ(Q(vars->f270[i]), vu0_float_x(top));
                        }
                    }
                }
            }
        }
    }

    if (0.0f < most) {
        s32 count = 1;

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
            s32 played = 0;

            for (j = 0; j < 2; j++) {
                f32 height;
                f32 along;

                i = D_003ABA90[best][j];
                if ((vars->foot[j] < 0 || vars->foot[j] == i) && (i != best && weight[i] < r3) == 0) {
                    if (!played) {
                        func_004E1F90(2, 0, moby);
                        played = 1;
                    }
                    vars->timer[j] = 0;
                    vars->foot[j] = i;
                    vars->f68[j] = 0.0f;
                    vars->f70[j] = 0.0f;
                    vars->owner[i] = j;
                    if (vars->grounded[i]) {
                        along = dotXYZ(apart(get(&vars->f270[i]), moby->pos), *up);
                        vars->f60[j] = vu0_lane_z(Q(vars->f270[i]));
                        height = vu0_lane_z(Q(vars->f270[i])) - vars->f14;
                        if (height < 0.0f) {
                            height = -height;
                            if (0.0f < along) {
                                height = height * 0.5f + 1.0f;
                            } else if (along <= 0.0f) {
                                height = 1.0f - height * 1.5f;
                            }
                        } else if (along <= 0.0f) {
                            height = height + height + 1.0f;
                        } else if (0.0f < along) {
                            height = 1.0f - height * 3.0f;
                        }
                    } else {
                        vars->f60[j] = vars->f14;
                        height = 0.0f;
                    }
                    {
                        f32 share = speed * -0.25f;
                        f32 lift = share * height + 1.0f;

                        lift = lift < 1.5f ? lift : 1.5f;
                        lift = lift > 0.375f ? lift : 0.375f;
                        vars->f60[j] += lift;
                    }
                    Q(vars->f80[j]) = vu0_turn_point(Q(vars->f230[i]), moby->mtx.r, moby->pos);
                    Q(vars->f80[j]) = withZ(Q(vars->f80[j]), vu0_load_x(vars->f60[j]));
                    func_L01_004F32D0(moby, vars, &Q(vars->f80[j]));
                    Q(vars->fA0[j]) = Q(vars->f80[j]);
                    Q(vars->fA0[j]) = withW(Q(vars->fA0[j]), vu0_w_const(0xBF80));
                    vars->f78[j] = -1;
                }
            }
        }
    }
}
