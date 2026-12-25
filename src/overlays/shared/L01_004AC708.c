/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[4];
    s32 f4;
} Anim;

/* The part that moves the object. */
typedef struct {
    u8 pad0[0x48];
    s32 f48;
    u8 pad4C[0x5C - 0x4C];
    Moby *f5C;
    u8 pad60[0xBC - 0x60];
    f32 fBC;
    u8 padC0[0xDC - 0xC0];
    f32 fDC;
    u8 padE0[0x10A - 0xE0];
    u8 f10A;
    u8 f10B;
    s32 *f10C;
    u8 pad110[0x10];
    vu0_q f120;
    u8 pad130[0x1B0 - 0x130];
} Mover;

typedef struct {
    u8 pad0[0x44];
    u16 f44;
    s16 f46;
} Parts;

typedef struct {
    u8 pad0[0x50];
    Mover f50;
    Parts f200;
    u8 pad248[0x310 - 0x248];
    vu0_q f310;
    Moby *f320;
    u8 pad324[0x3C0 - 0x324];
    s32 f3C0;
    u8 pad3C4[0x418 - 0x3C4];
    s32 f418;
    s32 f41C;
    u8 pad420[0x5D0 - 0x420];
    vu0_q f5D0;
    vu0_q f5E0;
    vu0_q f5F0;
    vu0_q f600;
    u8 pad610[0x61C - 0x610];
    s32 f61C;
    s16 f620;
    u8 pad622[0x632 - 0x622];
    u8 f632;
    u8 f633;
} Vars;

struct Moby {
    f32 f0[4];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[3];
    u16 f34;
    u8 pad36[0x6A - 0x36];
    u16 f6A;
    u8 pad6C[0xAC - 0x6C];
    Vars *fAC;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF;
    vu0_q fC0[3];
};

extern s32 D_00222B50[2];
extern s32 D_002239D0;
extern s32 *D_00297680[];

extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_00453508(s16 *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00473A88(Moby *, s32, s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern Anim *func_004765F0(void *);
extern void func_0047B320(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern s32 func_0047BA40(vu0_q, s32);
extern s32 func_00480FB8(Moby *, s32, s32 (*)(Moby *, s32), s32, s32, s32, f32);
extern s32 func_00483340(Moby *);
extern s32 func_00483368(Moby *);
extern s32 func_00483B08(Moby *, Mover *, s32);
extern s32 func_00486E68(Moby *);
extern void func_004E1AE8(s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern vu0_q func_004FE080(vu0_q, f32);
extern void func_004FE1F0(vu0_q *, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern void func_L01_004AC120(Moby *, vu0_q, vu0_q, f32);
extern void func_L01_004AC198(Moby *);
extern s32 func_L01_004AC210(Moby *, s32, f32);
extern void func_L01_004ADAC0(Moby *, s32);
extern void func_L01_004ADD20(Moby *);
extern s32 func_L01_004ADFD8(Moby *, s32);
extern void func_L01_004AE0D8(Moby *);
extern s32 func_L01_0056CCC8(s32, void *, s32);
extern s32 func_L01_0056CDB0(Moby *);
extern vu0_q func_L01_005A86C0(Moby *, s32);
extern void func_L01_005AB608(Moby *, vu0_q);
extern u8 func_L01_005B4F70(Moby *, s32);
extern u8 func_L01_005D4E18(vu0_q, s32 *, s32);
extern f32 func_L01_0064EEA8(f32);
extern vu0_q func_L01_0064F278(Moby *, void *, vu0_q, f32, f32);

/* Whether this is the first run of the current state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The square of the distance of two points in x and y. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sub_xyz(a, b);

    sum = vu0_mul(sum, sum);
    sum = vu0_sum_xy(sum);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether a point is under a height. */
static __inline__ s32 is_below(vu0_q point, f32 height, f32 ground) {
    return vec_z(point) - height < ground;
}

/* Turns the aim to the target at a speed. */
static __inline__ vu0_q track(Moby *moby, Vars *vars, f32 speed) {
    f32 step = func_L01_0064EEA8(speed);

    return func_L01_0064F278(moby, vars->f320, vu0_pack(vu0_xy_zero(), vu0_zw_const(0)), step, 0.0f);
}

/* A row of a matrix. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The matrix of a turn round an axis. */
static __inline__ void spin_matrix(vu0_q *m, vu0_q axis, f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;
    f32 x, y, z, s, c;
    f32 k, xy, xz, yz, xs, ys, zs;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = s = vec_x(lanes);
    pair[1] = c = vec_x(__builtin_prot3w(lanes));
    x = vec_x(axis);
    y = vec_y(axis);
    z = vec_z(axis);
    m[0] = row_of(x * x + (1.0f - x * x) * c, x * y * (1.0f - c) + z * s, x * z * (1.0f - c) - y * s);
    m[1] = row_of(x * y * (1.0f - c) - z * s, y * y + (1.0f - y * y) * c, y * z * (1.0f - c) + x * s);
    m[2] = row_of(x * z * (1.0f - c) + y * s, y * z * (1.0f - c) - x * s, z * z + (1.0f - z * z) * c);
}

/* Turns the three rows of a matrix by another one. */
static __inline__ void turn_rows(vu0_q *m, const vu0_q *by) {
    vu0_q x = by[0], y = by[1], z = by[2];
    vu0_q a = m[0], b = m[1], c = m[2];
    s32 acc;

    m[0] = vu0_turn_row(a, x, y, z, acc);
    m[1] = vu0_turn_row(b, x, y, z, acc);
    m[2] = vu0_turn_row(c, x, y, z, acc);
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Updates a flying enemy: it waits, wanders, follows its path, looks for a place near its target and fires from there;
 * shot down, it tumbles along until it hits something or its time is up, and blows up. center is read before it is set, as on
 * the disc: only its w is left. */
void func_L01_004AC708(Moby *moby) {
    Vars *vars = moby->fAC;

    switch (moby->f20) {
    case 0:
        break;
    case 1:
        if (entered(moby)) {
            vars->f620 = func_00472590(250, 650);
            func_L01_005B4F70(moby, 0);
        }
        vars->f5F0 = moby->f10;
        func_L01_004AC198(moby);
        if (func_00483340(moby) == 0 && func_00453508(&vars->f620)) {
            func_00473A88(moby, 2, -1);
        }
        break;
    case 2:
        if (entered(moby)) {
            f32 far = func_004725D8(0.0f, 6.0f);

            vu0_q offset = func_004FE8D8(&D_002239D0, far, func_004725D8(-3.1415927f, 3.1415927f));

            vars->f5F0 = vu0_add_xyz(vars->f600, offset);
        }
        func_L01_004AC120(moby, vars->f5F0, vars->f5F0, 0.10000001f);
        if ((func_004765F0(moby)->f4 & 4) || (func_004765F0(moby)->f4 & 0x200) || (func_004765F0(moby)->f4 & 0x400)) {
            func_00473A88(moby, 1, -1);
        }
        break;
    case 3:
        if (entered(moby)) {
            if (vars->f418 >= 0) {
                Mover *mover = &vars->f50;
                s32 *path = D_00297680[vars->f418];

                mover->f10C = path;
                mover->f10A = func_L01_005D4E18(moby->f10, path, 1);
                mover->f10B = *(u8 *)path - 1;
            }
        }
        if (func_L01_004AC210(moby, vars->f418, 0.23333335f) || (func_004765F0(moby)->f4 & 0x200) || (func_004765F0(moby)->f4 & 0x400)) {
            vars->f600 = moby->f10;
            vars->f632 = 1;
            func_00473A88(moby, 5, 2);
        }
        break;
    case 4: {
        s32 near;

        if (entered(moby)) {
            if (vars->f41C >= 0) {
                vars->f5F0 = func_L01_005A86C0(moby, vars->f41C);
            } else {
                s32 found = 0;
                s32 i;

                if (vars->f50.f48 >= 0) {
                    vu0_q place = vu0_sub_xyz(moby->f10, vu0_scale_xyz(vars->f5E0, vu0_float_x(vec_w(vars->f5E0))));

                    if (func_0047BA40(place, vars->f50.f48) == 0) {
                        vu0_q gap = vu0_sub_xyz(vars->f5D0, place);
                        f32 far = length(gap);

                        if (far < 15.0f) {
                            vars->f5F0 = vars->f5D0;
                        } else {
                            vars->f5F0 = vu0_add_xyz(vu0_resize_at_slot(&gap, 1.0f / far), place);
                        }
                        found = 1;
                    }
                }
                for (i = 0; !found && i < 5; i++) {
                    f32 far = func_004756D0(15.0f, 20.0f, func_004725D8(0.0f, 1.0f));
                    f32 turn = func_004539F0(vec_x(moby->f10) - vec_x(vars->f310), vec_y(moby->f10) - vec_y(vars->f310));
                    vu0_q offset;
                    f32 ground;

                    turn = func_00453B10(turn, func_004725D8(-0.5235988f, 0.5235988f));
                    offset = func_004FE8D8(&D_002239D0, far, turn);
                    ground = func_00473FE8(offset, 0, 0, 0.5f, 32.0f);
                    if ((u8)is_below(offset, 3.0f, ground)) {
                        offset = vu0_set_z(offset, vu0_float_x(ground + 3.0f));
                    }
                    vars->f5F0 = vu0_add_xyz(vars->f310, offset);
                    if (vars->f50.f48 < 0 || func_0047BA40(vars->f5F0, vars->f50.f48)) {
                        found = 1;
                    }
                }
            }
        }
        near = 0;
        if (vars->f41C < 0) {
            near = distance2(vars->f5F0, moby->f10) < 1.0f;
        }
        func_L01_004AC120(moby, vars->f5F0, vars->f310, 0.23333335f);
        if ((func_004765F0(moby)->f4 & 4) || (func_004765F0(moby)->f4 & 0x200) || near) {
            func_00473A88(moby, 5, -1);
        }
        break;
    }
    case 5:
        if (vars->f320) {
            vars->f310 = track(moby, vars, 1.0f);
        }
        if (entered(moby) || func_00483368(moby)) {
            vars->f620 = 45;
        }
        func_L01_004AC120(moby, vars->f5F0, vars->f310, 0.23333335f);
        if (func_00453508(&vars->f620)) {
            if (func_L01_0056CCC8(vars->f3C0, moby, 0)) {
                func_00480FB8(moby, 1, func_L01_004ADFD8, 0, 0, 0, 0.0f);
                func_00473A88(moby, 7, -1);
            } else {
                func_00473A88(moby, 4, -1);
            }
        }
        break;
    case 6:
        func_L01_005AB608(moby, vars->f310);
        func_L01_004ADD20(moby);
        if (func_00483368(moby)) {
            func_L01_005B4F70(moby, 0);
            func_00473A88(moby, 7, -1);
        } else if (moby->f6A > 90) {
            func_L01_005B4F70(moby, 0);
            func_00473A88(moby, 7, -1);
        }
        break;
    case 7:
        if (vars->f320) {
            vars->f310 = track(moby, vars, 1.0f);
            vars->f5F0 = moby->f10;
        }
        if (entered(moby)) {
            vars->f620 = 15;
        }
        if (func_00483340(moby) == 0) {
            func_L01_004AC120(moby, vars->f5F0, vars->f310, 0.23333335f);
        } else {
            func_L01_005AB608(moby, vars->f310);
        }
        if (func_00483368(moby)) {
            vars->f620 = 0;
            func_L01_0056CDB0(moby);
        } else if (func_00483340(moby) == 0 && func_00453508(&vars->f620)) {
            func_L01_0056CDB0(moby);
            func_00473A88(moby, 4, -1);
        }
        break;
    case 10: {
        Mover *mover = &vars->f50;
        Parts *parts = &vars->f200;
        vu0_q turn[3];
        vu0_q *axes;

        if (entered(moby)) {
            f32 x, y, z;

            func_00480FB8(moby, 2, 0, 0, 0, 0, 0.0f);
            moby->f34 |= 0x100;
            mover->fBC = 0.0f;
            mover->fDC = 0.104719765f;
            x = func_004725D8(-1.0f, 1.0f);
            y = sqrt_asm(1.0f - x * x);
            if (func_00472560(2)) {
                y = -y;
            }
            z = func_004725D8(-0.5f, 0.5f);
            vars->f5F0 = vu0_set_xyz(vars->f5F0, row_of(x, y, z));
            vu0_normalize(&vars->f5F0);
            vars->f633 = moby->f30;
            moby->f30 = 0xFF;
            vars->f61C = func_004E1F90(0, 4, moby);
            func_00486E68(moby);
        }
        mover->fBC = smaller(mover->fBC + 0.016666668f, 0.6666667f);
        mover->fDC = larger(mover->fDC - 0.00029088822f, 0.0f);
        func_004FE1F0(turn, 0.026179941f);
        vars->f5F0 = vu0_turn_xyz(vars->f5F0, turn);
        spin_matrix(turn, vu0_turn_xyz(vars->f5F0, moby->fC0), -mover->fDC);
        axes = moby->fC0;
        turn_rows(axes, turn);
        mover->f120 = vu0_scale_xyz(axes[2], vu0_load_x(mover->fBC));
        if (func_00483B08(moby, mover, 0) || moby->f6A > 200.0f) {
            vu0_q center;
            vu0_q push;
            f32 radius;

            center = vu0_set_x(center, vu0_float_x(moby->f0[0] * 0.0009765625f));
            center = vu0_set_y(center, vu0_float_x(moby->f0[1] * 0.0009765625f));
            center = vu0_set_z(center, vu0_float_x(moby->f0[2] * 0.0009765625f));
            radius = moby->f0[3] * 0.0009765625f;
            if (mover->f5C) {
                Moby *other = mover->f5C;

                center = vu0_add_x(center, vu0_float_x(other->f0[0] * 0.0009765625f));
                center = vu0_add_y(center, vu0_float_x(other->f0[1] * 0.0009765625f));
                center = vu0_add_z(center, vu0_float_x(other->f0[2] * 0.0009765625f));
                center = vu0_scale_xyz(center, vu0_const_x(0x3F000000));
                radius = larger(radius, other->f0[3] * 0.0009765625f);
            }
            func_0041B500(center, 0, 15, 10, 15, 20, 5, 2, radius * 0.3f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                          0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
            push = func_004FE080(mover->f120, 0.06666667f);
            func_0047B320(moby, parts->f44, push, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
            if (mover->f5C) {
                func_0047B320(mover->f5C, parts->f46, push, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
            }
            if (vars->f61C != -1) {
                func_004E1AE8(vars->f61C);
                vars->f61C = -1;
            }
            func_004E1F90(7, 0, moby);
            moby->f30 = vars->f633;
            func_L01_004ADAC0(moby, 0);
        } else {
            moby->f10 = vu0_add_xyz(moby->f10, mover->f120);
            func_L01_004AE0D8(moby);
        }
        break;
    }
    }
}
