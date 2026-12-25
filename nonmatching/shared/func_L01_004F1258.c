/* Not matching yet: SIZE ours 3584 / disc 3608 (tools/try_func.py func_L01_004F1258 --diff). Not part of the build. */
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

static __inline__ s32 is_idle2(const vu0_q *v) {
    return vec_x(*v) == 0.0f && vec_y(*v) == 0.0f;
}
static __inline__ s32 is_idle3(Moby *moby, Vars *vars, const vu0_q *v) {
    s32 idle = 0;

    if ((vec_x(*v) == 0.0f && vec_y(*v) == 0.0f) || (moby->f20 == 3 && vars->f38 != 0)) {
        idle = 1;
    }
    return (u8)idle;
}

static __inline__ vu0_q taken(const vu0_q *v) {
    vu0_q r[1];
    r[0] = *v;
    return r[0];
}

static __inline__ vu0_q unit2(const vu0_q *v) {
    vu0_q r = *v;

    vu0_normalize(&r);
    return vu0_copy(r);
}
static __inline__ vu0_q unit3(const vu0_q *v) {
    vu0_q r[1];
    r[0] = *v;
    vu0_normalize(r);
    return r[0];
}

static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    saved[0] = vu0_reduce_xyz(vu0_mul(a, b), vu0_ones());
    return saved[0];
}

static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

static __inline__ vu0_q unit(const vu0_q *v) {
    vu0_q r;
    vu0_q ones = vu0_ones();
    r = *v;

    vu0_normalize(&r);
    return r;
}

static __inline__ vu0_q across(vu0_q v, vu0_q up) {
    vu0_q side = v;

    vu0_cross_onto(&side, up);
    return side;
}

static __inline__ vu0_q resized_xy(vu0_q v, f32 length) {
    vu0_q saved[2];
    vu0_q out, r, sum, scale;
    s32 bits, word, q;

    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word));
    sum = vu0_sum_xy(vu0_mul(v, v));
    r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum)); saved[0] = sum; __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xy %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

static __inline__ vu0_q resized_xy2(const vu0_q *v, f32 length) {
    vu0_q saved[2];
    vu0_q out, r, sum, scale;
    s32 bits, word, q;

    sum = vu0_sum_xy(vu0_mul(*v, *v));
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = *v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum)); saved[0] = sum; __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum)); if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xy %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xy %0, $vf0, $vf0" : "=j"(out) : "0"(*v));
    }
    return out;
}

static __inline__ vu0_q slowed(vu0_q v, f32 step) {
    f32 speed = vu0_read_x(length_xy(v));
    vu0_q less = resized_xy(v, step);

    if (no_more(speed, vu0_read_x(length_xy(less)))) {
        less = vu0_zero_r();
    } else {
        v = vu0_sub_xyz(v, less);
        less = v;
    }
    return less;
}

static __inline__ vu0_q slowed2(vu0_q v, f32 step) {
    f32 speed = vu0_read_x(length_xy(v));
    vu0_q less = resized_xy2(&v, step);

    if (no_more(speed, vu0_read_x(length_xy(less)))) {
        less = vu0_zero_r();
    } else {
        v = vu0_sub_xyz(v, less);
        less = v;
    }
    return less;
}

static __inline__ void take(vu0_q *v, vu0_q part) {
    *v = vu0_sub_xyz(*v, part);
}

static __inline__ vu0_q slowed3(vu0_q *v, f32 step) {
    f32 speed = vu0_read_x(length_xy(*v));
    vu0_q less = resized_xy(*v, step);

    if (no_more(speed, vu0_read_x(length_xy(less)))) {
        return vu0_zero_r();
    }
    *v = vu0_sub_xyz(*v, less);
    return *v;
}

static __inline__ vu0_q slowed4(const vu0_q *v, f32 step) {
    f32 speed = vu0_read_x(length_xy(*v));
    vu0_q less = resized_xy(*v, step);

    if (no_more(speed, vu0_read_x(length_xy(less)))) {
        return vu0_zero_r();
    }
    return vu0_sub_xyz(*v, less);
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

static __inline__ vu0_q level(vu0_q v) {
    return vu0_set_z(v, vu0_const_x(0));
}

/* Moves a ridden moby for one frame: jumps and hops, speeds up along the stick and slows down sideways, turns it, and
   sets it on the ground. */
void func_L01_004F1258(Moby *moby, Vars *vars, vu0_q *way, s32 held) {
    Calls *calls = vars->f4C;
    vu0_q *velocity;
    vu0_q offset, up, flat, next, low, high;
    f32 top, grip, slow, along;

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
        held = 0;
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
                vu0_q from, step, point;
                s32 surface;

                step = level(*velocity);
                step = vu0_scale_xyz(step, vu0_const_x(0x41A00000));
                from = moby->f10;
                point = vu0_add_xyz(from, step);
                if (func_L01_004EFE08(from, point)) {
                    offset = vu0_sub_xyz(D_00242360[0], moby->f10);
                } else {
                    offset = vu0_sub_xyz(point, moby->f10);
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
                vu0_q push;

                offset = unit(way);
                along = vu0_read_x(dot(*velocity, offset));
                push = vu0_scale_xyz(offset, vu0_float_x(along));
                *velocity = vu0_sub_xyz(*velocity, push);
                if (held < 0) {
                    push = vu0_neg_xyz(push);
                    push = resized(push, 0.06666667f);
                    height = 1.0f;
                } else {
                    f32 scale = 1.0f;
                    f32 factor = 1.5f;

                    if (near) {
                        factor = 1.25f;
                    }
                    height *= scale;
                    top = paced(vars->f3C, 0.10000001f, factor);
                    push = vu0_resize_copy(*way, top);
                }
                *velocity = vu0_add_xyz(*velocity, push);
            }
            vars->f38 = 0;
            func_L01_004F4BB8(moby, vars, height);
            func_004E1F90(3, 0, moby);
        } else if ((held & 3) != 0 && (held & 3) != 3) {
            vu0_q part;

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
            *velocity = vu0_add_xyz(*velocity, vu0_scale_xyz(offset, vu0_const_x(0x3EAEEEF0)));
            vars->f38 = 1;
            func_L01_004F4BB8(moby, vars, 2.0f);
            vars->f18 = 1.5f;
            func_004E1F90(3, 0, moby);
        }
    }
    flat = level(*velocity);
    if (moby->f20 == 3) {
        vars->f30 = 1.0f;
        top = vars->f3C * 0.10000001f;
    } else {
        f32 high = vars->f14;
        f32 low = high;
        f32 grade;
        s32 i;

        for (i = 0; i < 4; i++) {
            f32 z = vu0_lane_z(vars->f270[i]);

            if (lower(z, low)) {
                low = z;
            }
            if (lower(high, z)) {
                high = z;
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
            f32 speed = vu0_read_x(length_xy(flat));

            next = resized_xy(flat, slow);
            if (no_more(speed, vu0_read_x(length_xy(next)))) {
                next = vu0_zero_r();
            } else {
                __asm__("vsub.xyz %0, %0, %1" : "+j"(flat) : "j"(next));
                next = flat;
            }
        } else {
            vu0_q dir, side;
            f32 aside;

            dir = unit(way);
            offset = dir;
            if (moby->f20 == 3) {
                grip = 0.00083333335f;
            } else {
                grip = 0.0033333334f;
                if (moby->fB8->fBC == 0x2722) {
                    grip = 0.0016666667f;
                }
            }
            along = vu0_read_x(dot(flat, dir));
            if (along > top) {
                along -= slow;
                along = larger(along, top);
            } else {
                along += grip;
                along = smaller(along, top);
            }
            side = across(dir, up);
            aside = vu0_read_x(dot(flat, side));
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
