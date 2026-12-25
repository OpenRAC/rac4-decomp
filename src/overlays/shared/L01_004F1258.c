/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct Rider {
    u8 pad0[0xBC];
    s16 fBC;
} Rider;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xB8 - 0x21];
    Rider *fB8;
    u8 padBC[0xC0 - 0xBC];
    vu0_q fC0[3];
    f32 fF0[3];
} Moby;

typedef struct {
    u8 pad0[0xC];
    s32 (*fC)(Rider *);
    u8 pad10[0x1C - 0x10];
    f32 (*f1C)(Rider *);
    u8 pad20[0x40 - 0x20];
    vu0_q *(*f40)(Rider *);
} Calls;

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
    s16 f1C;
    u8 f1E;
    u8 f1F;
    u8 pad20[0x30 - 0x20];
    f32 f30;
    u8 pad34[0x38 - 0x34];
    u8 f38;
    u8 pad39[0x3C - 0x39];
    f32 f3C;
    u8 pad40[0x4C - 0x40];
    Calls *f4C;
    u8 pad50[0x270 - 0x50];
    vu0_q f270[4];
    u8 pad2B0[0x3F8 - 0x2B0];
    f32 f3F8;
    u8 pad3FC[0x420 - 0x3FC];
    vu0_q f420;
} Vars;

extern u8 D_0021DE31;
extern vu0_q D_00242360[];
extern f32 func_004539F0(f32, f32);
extern f32 func_004756D0(f32, f32, f32);
extern void func_00475F00(f32 *, f32, f32 *, f32, f32, f32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_L01_004EE520(Moby *, Vars *);
extern s32 func_L01_004EFE08(vu0_q, vu0_q);
extern void func_L01_004F0140(Moby *, Vars *);
extern s32 func_L01_004F0470(Moby *, Vars *);
extern void func_L01_004F29E0(Moby *, Vars *, s32);
extern void func_L01_004F2C78(Moby *, Vars *);
extern void func_L01_004F2F20(Moby *, Vars *);
extern f32 func_L01_004F3028(vu0_q, s32 *, f32);
extern s32 func_L01_004F31E0(Moby *);
extern s32 func_L01_004F3220(s32);
extern void func_L01_004F3818(Moby *, Vars *);
extern void func_L01_004F4BB8(Moby *, Vars *, f32);
extern void func_L01_004F4CB0(Moby *, Vars *);
extern void func_L01_004F52F0(Moby *, Vars *);
extern void func_L01_006B31B0(Rider *);
extern void func_L01_006B3270(Rider *);

static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

static __inline__ f32 paced(f32 rate, f32 factor, f32 step) {
    return rate * factor * step;
}

static __inline__ f32 share(f32 value, f32 whole) {
    return value / whole;
}

static __inline__ s32 lower(f32 a, f32 b) {
    s32 r = a < b;

    return (u8)r;
}

static __inline__ s32 no_more(f32 a, f32 b) {
    s32 r = a <= b;

    return (u8)r;
}

static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];
    return vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
}

static __inline__ vu0_q stick_length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    return vu0_sqrt_into(sum, saved, sum);
}

static __inline__ vu0_q square_xy(vu0_q v) {
    vu0_q saved[2];

    saved[0] = vu0_sum_xy(vu0_square(v));
    return saved[0];
}

static __inline__ s32 is_set(vu0_q v) {
    s32 set = 0;

    if (vec_x(v) != 0.0f || vec_y(v) != 0.0f) {
        set = 1;
    }
    return (u8)set;
}

static __inline__ s32 is_idle(Moby *moby, Vars *vars, vu0_q v) {
    s32 idle = 0;

    if ((vec_x(v) == 0.0f && vec_y(v) == 0.0f) || (moby->f20 == 3 && vars->f38 != 0)) {
        idle = 1;
    }
    return (u8)idle;
}

static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return saved[0];
}

/* The dot product of two vectors, the product and its first sum as one step. */
static __inline__ vu0_q flat_dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    saved[0] = vu0_dot_sum(a, b, vu0_ones());
    return saved[0];
}

static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

static __inline__ void unit_into(vu0_q *r, const vu0_q *v) {
    *r = *v;
    vu0_normalize(r);
}

static __inline__ vu0_q unit(const vu0_q *v) {
    /* FAKEMATCH: the first value of r is dead and flow removes its store. While gcse runs, that store stands in front of the
     * load of *v, so PRE does not join the load with the one of the idle test: the disc loads *way again. */
    vu0_q r = vu0_zero_r();

    unit_into(&r, v);
    return r;
}

static __inline__ vu0_q across(vu0_q v, vu0_q up) {
    vu0_q side = v;

    vu0_cross_onto(&side, up);
    return side;
}

static __inline__ vu0_q same(const vu0_q *v) {
    return *v;
}

static __inline__ vu0_q speed_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    return vu0_sqrt_into(sum, saved, sum);
}

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->fC0[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->fC0[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->fC0[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* A zero in x. */
static __inline__ vu0_q zero_x(void) {
    return vu0_const_x(0);
}

/* A vector without its z. */
static __inline__ vu0_q level(vu0_q v) {
    return vu0_set_z(v, zero_x());
}


/* Moves a ridden moby for one frame: jumps and hops, speeds up along the stick and slows down sideways, turns it, and
   sets it on the ground. */
void func_L01_004F1258(Moby *moby, Vars *vars, vu0_q *way, s32 held) {
    Calls *calls = vars->f4C;
    vu0_q *velocity;
    vu0_q offset, up, flat, next, low, high, part;
    f32 top, grip, slow, along;
    f32 amount; /* the height of a ground point, then the speed along the ground */

    low = vu0_pair_const_q(0, 0);
    high = vu0_pair_const_q(0x3F800000, 0);
    up = vu0_join(low, high);
    velocity = calls->f40(moby->fB8);
    if (func_L01_004F31E0(moby)) {
        return;
    }
    if (moby->fB8->fBC != 0x2722) {
        func_L01_006B31B0(moby->fB8);
    }
    vu0_store_x(&vars->f3C, stick_length(*way));
    if (moby->f20 == 3) {
        held = 0; /* FAKEMATCH: never read again; the arm must exist for gcse, which puts its copy of a zero lane there */
    } else if (moby->fB8->fBC != 0x2722) {
        s32 near;

        if (vars->f1E != 0) {
            held &= ~0x40;
        }
        if (vars->f1F != 0) {
            if (!(held & 0x40) || vars->f1F >= 2) {
                vars->f1F--;
            }
            held &= ~0x40;
        }
        near = 0;
        if (func_L01_004F3220(vars->f1C)) {
            if (vars->f3C > 0.0f || vu0_read_x(square_xy(*velocity)) > 0.0f) {
                vu0_q from;
                s32 surface;

                next = level(*velocity);
                next = vu0_scale_xyz(next, vu0_const_x(0x41A00000));
                from = moby->f10;
                part = vu0_add_xyz(from, next);
                if (func_L01_004EFE08(from, part)) {
                    offset = vu0_sub_xyz(D_00242360[0], moby->f10);
                } else {
                    offset = vu0_sub_xyz(part, moby->f10);
                }
                offset = vu0_scale_xyz(offset, vu0_const_x(0x3F733333));
                if (vars->f10 - func_L01_004F3028(vu0_add_xyz(offset, moby->f10), &surface, 1.5f) > 3.0f) {
                    if (func_L01_004F3220(surface) && vars->f3C > 0.95f) {
                        held |= 0x40;
                    } else {
                        held |= 0x80000000;
                    }
                    near = 1;
                }
            }
        }
        if (held & 0x80000040) {
            f32 rate, height;

            rate = vu0_read_x(length_xy(*velocity));
            rate = share(rate, 0.10000001f);
            rate = share(rate, vars->f30);
            rate = smaller(rate, 1.0f);
            height = func_004756D0(4.0f, 3.5f, rate);
            if (is_set(*way)) {
                offset = unit(way);
                along = vu0_read_x(dot(*velocity, offset));
                part = vu0_scale_xyz(offset, vu0_float_x(along));
                *velocity = vu0_sub_xyz(*velocity, part);
                if (held < 0) {
                    part = vu0_neg_xyz(part);
                    part = resized(part, 0.06666667f);
                    height = 1.0f;
                } else {
                    f32 scale;
                    f32 factor;

                    if (near) {
                        factor = 1.25f;
                        scale = 1.0f;
                    } else {
                        factor = 1.5f;
                        scale = 1.0f;
                    }
                    top = paced(vars->f3C, 0.10000001f, factor);
                    part = vu0_resize_copy(*way, top);
                    height *= scale;
                }
                *velocity = vu0_add_xyz(*velocity, part);
            }
            vars->f38 = 0;
            func_L01_004F4BB8(moby, vars, height);
            func_004E1F90(3, 0, moby);
        } else if ((held & 3) != 0 && (held & 3) != 3) {


            func_L01_004EE520(moby, vars);
            if (held & 1) {
                offset = vars->f420;
            } else {
                offset = vu0_neg_xyz(vars->f420);
            }
            if (D_0021DE31) {
                offset = vu0_neg_xyz(offset);
            }
            along = vu0_read_x(dot(*velocity, offset));
            part = vu0_scale_xyz(offset, vu0_float_x(along));
            *velocity = vu0_sub_xyz(*velocity, part);
            part = vu0_scale_xyz(offset, vu0_const_x(0x3EAEEEF0));
            *velocity = vu0_add_xyz(*velocity, part);
            vars->f38 = 1;
            func_L01_004F4BB8(moby, vars, 2.0f);
            vars->f18 = 1.5f;
            func_004E1F90(3, 0, moby);
        }
    }
    flat = *velocity;
    vu0_set_z_onto(flat, zero_x());
    if (moby->f20 == 3) {
        vars->f30 = 1.0f;
        top = vars->f3C * 0.10000001f;
    } else {
        f32 high = vars->f14;
        f32 low = high;
        f32 grade;
        s32 i;

        for (i = 0; i < 4; i++) {
            amount = vu0_lane_z(vars->f270[i]);

            if (lower(amount, low)) {
                low = amount;
            }
            if (lower(high, amount)) {
                high = amount;
            }
        }
        grade = (high - low) * 0.5f;
        grade = smaller(grade, 1.0f);
        grade = larger(grade, 0.0f);
        vars->f30 = 1.0f - grade * 0.3f;
        top = paced(vars->f3C, 0.10000001f, vars->f30);
    }
    if (moby->f20 == 3) {
        slow = 0.00055555557f;
        if (vars->f38 != 0) {
            slow = 0.006666667f;
        }
    } else {
        slow = 0.0016666667f;
        if (moby->fB8->fBC == 0x2722) {
            slow = 0.00083333335f;
        }
    }
    {
        if (is_idle(moby, vars, *way)) {
            vu0_read_x_to(amount, speed_of(flat));
            part = flat;
            part = vu0_resize_xy_same(&part, slow);
            part = same(&part);
            if (no_more(amount, vu0_read_x(length_xy(part)))) {
                next = vu0_zero_r();
            } else {
                next = vu0_sub_xyz(flat, part);
            }
        } else {
            vu0_q dir, side;
            f32 aside;

            dir = unit(way);
            offset = same(&dir);
            if (moby->f20 == 3) {
                grip = 0.00083333335f;
            } else {
                if (moby->fB8->fBC == 0x2722) {
                    grip = 0.0016666667f;
                } else {
                    grip = 0.0033333334f;
                }
            }
            along = vu0_read_x(flat_dot(flat, dir));
            if (along > top) {
                along -= slow;
                along = larger(along, top);
            } else {
                along += grip;
                along = smaller(along, top);
            }
            side = across(dir, up);
            aside = vu0_read_x(flat_dot(flat, side));
            if (aside < 0.0f) {
                aside += 0.006666667f;
                aside = smaller(aside, 0.0f);
            } else {
                aside -= 0.006666667f;
                aside = larger(aside, 0.0f);
            }
            next = vu0_add_xyz(vu0_scale_xyz(dir, vu0_float_x(along)), vu0_scale_xyz(side, vu0_float_x(aside)));
        }
    }
    *velocity = vu0_set_xy(*velocity, next);
    func_L01_004F0140(moby, vars);
    if (is_set(*velocity)) {
        moby->f10 = vu0_add_x(moby->f10, vu0_float_x(vu0_lane_x(*velocity)));
        moby->f10 = vu0_add_y(moby->f10, vu0_float_x(vu0_lane_y(*velocity)));
        if (moby->fB8->fBC != 0x2722) {
            func_L01_004F0470(moby, vars);
        }
    }
    {
        f32 heading;

        if (moby->f20 == 3) {
            grip = 0.00043633234f;
            slow = 0.00087266468f;
            top = 0.017453294f;
        } else {
            grip = 0.00021816617f;
            slow = 0.00043633234f;
            top = 0.0087266471f;
        }
        if (moby->fB8->fBC != 0x2722 && calls->fC(moby->fB8)) {
            if (vars->f3C > 0.0f) {
                heading = func_004539F0(vu0_lane_x(offset), vu0_lane_y(offset));
            } else {
                heading = moby->fF0[2];
            }
            func_00475F00(&moby->fF0[2], heading, &vars->f3F8, grip, slow, top, 0);
        } else {
            func_00475F00(&moby->fF0[2], calls->f1C(moby->fB8), &vars->f3F8, grip, slow, top, 0);
        }
    }
    euler_basis(moby, moby->fF0);
    if (moby->f20 == 3) {
        func_L01_004F4CB0(moby, vars);
    } else {
        func_L01_004F3818(moby, vars);
    }
    if (moby->fB8->fBC != 0x2722) {
        func_L01_004F52F0(moby, vars);
    }
    func_L01_004F29E0(moby, vars, 1);
    if (moby->fB8->fBC != 0x2722) {
        func_L01_004F2C78(moby, vars);
        func_L01_004F2F20(moby, vars);
        func_L01_006B3270(moby->fB8);
    }
}
