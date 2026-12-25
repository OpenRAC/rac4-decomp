/* Not matching yet: SIZE ours 3064 / disc 3084 (tools/try_func.py func_L02_004C5B78 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 f0;
    s32 f4;
    u8 p8[0x10];
    s32 f18;
    u8 p1C[8];
    s16 f24;
    u8 p26[4];
    s16 f2A;
} Health;

typedef struct {
    u64 f0;
    u8 p8[8];
    s32 f10;
    u8 p14[0x2C];
    u8 f40[5];
    u8 f45;
    u8 f46;
    u8 f47;
} MobyClass;

typedef struct {
    u8 p0[0x10];
    vu0_q f10;
    u8 f20;
    u8 p21[3];
    MobyClass *f24;
    u8 p28[0x98 - 0x28];
    s32 f98;
    u8 p9C[0xBC - 0x9C];
    s16 fBC;
    u8 pBE[2];
    vu0_q fC0[3];
} Moby;

typedef struct {
    u8 p0[0x250];
    vu0_q f250;
    u8 p260[0x58];
    void *f2B8;
    u8 p2BC[0x1C];
    s32 f2D8;
    u8 p2DC[0x5C];
    f32 f338;
} Vars;

typedef struct {
    u8 p0[0x170];
    Vars *vars;
    u8 p174[0x8E];
    u8 f202;
} Vehicle;

typedef struct {
    u8 p0[0x14];
    f32 f14;
    f32 f18;
} Speeds;

f32 D_00222134 = 1.25f;
f32 D_00222138 = 1.1f;
extern vu0_q D_003A5E50[8];
vu0_q *D_0022213C = D_003A5E50;
extern u8 D_0021DE36;
extern s32 D_0021E6F4;
extern Moby *D_0023EED8;
extern vu0_q D_0023EEE0;
typedef struct { u8 p[32]; vu0_q f20; } Hit;
extern Hit D_0023EEC0;
extern vu0_q D_0023EEF0;
extern f32 D_003A5ED0[8];
extern Speeds D_003A5F90;
extern s32 func_L02_004C5A18(vu0_q, vu0_q);
extern s32 func_L02_004C5920(s32);
extern s32 func_L02_004C5970(s32);
extern s32 func_L02_004C59B0(s32);
extern s32 func_00444710(vu0_q *, s32, f32);
extern s32 func_004420A0(vu0_q *, f32, s32, void *);
extern s32 func_00445488(void);
extern void func_00517F30(void *);
extern void func_0053CCF0(void *, u32, u16, s32);
extern f32 func_004756D0(f32, f32, f32);
extern s32 func_004756A8(s32, s32, f32);
extern void func_00474580(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern s32 func_004776D8(Moby *);
extern s32 func_L01_005917A0(Moby *);
extern Health *func_00476690(Moby *);
extern void func_L00_005E85D0(Moby *, Moby *, s32, vu0_q, f32);
extern s32 func_00510CA8(Moby *);
extern f32 func_004725D8(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_L01_005CF2A8(vu0_q *, vu0_q *, f32, s32, s32, f32, f32, f32);
extern s32 func_004E1F90(s32, s32, Moby *);

static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return b > a ? b : a;
}

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved));
}

static __inline__ f32 length_flat(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    s32 acc;

    sum[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(sum[0]);
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ vu0_q part_along(vu0_q normal, vu0_q way, f32 factor, f32 *along) {
    vu0_q saved[2];
    vu0_q out, r, product, weight, sum, scale;
    s32 acc, bits, word, q;

    saved[0] = vu0_sum_acc(vu0_mul(normal, way), vu0_ones(), acc);
    *along = vu0_read_x(saved[0]);
    weight = vu0_ones();
    product = vu0_mul(normal, normal);
    word = vu0_word(*along * factor);
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word));
    r = normal;
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(normal));
    }
    return out;
}

static __inline__ f32 ahead(const vu0_q *axes, vu0_q way) {
    return dot(way, axes[1]);
}

static __inline__ const vu0_q *second(const vu0_q *axes) {
    return axes + 1;
}

static __inline__ void push_by(vu0_q *place, vu0_q way) {
    *place = vu0_sub_xyz(*place, way);
}

static __inline__ vu0_q push_to(const vu0_q *axes, vu0_q way) {
    vu0_q push;

    if (dot(way, axes[1]) > 0.0f) {
        push = vu0_scale_xyz(axes[1], vu0_const_x(0x3DCCCCCD));
    } else {
        push = vu0_scale_xyz(axes[1], vu0_const_x(0xBDCCCCCD));
    }
    return push;
}

static __inline__ vu0_q push_to2(const vu0_q *axes, vu0_q way) {
    if (dot(way, axes[1]) > 0.0f) {
        return vu0_scale_xyz(axes[1], vu0_const_x(0x3DCCCCCD));
    }
    return vu0_scale_xyz(axes[1], vu0_const_x(0xBDCCCCCD));
}

static __inline__ vu0_q push_to3(Moby *moby, Moby *other) {
    const vu0_q *axes = moby->fC0;

    if (dot(vu0_sub_xyz(other->f10, moby->f10), axes[1]) > 0.0f) {
        return vu0_scale_xyz(axes[1], vu0_const_x(0x3DCCCCCD));
    }
    return vu0_scale_xyz(axes[1], vu0_const_x(0xBDCCCCCD));
}

static __inline__ void push_out(vu0_q *push, const vu0_q *axes, vu0_q way) {
    if (dot(way, axes[1]) > 0.0f) {
        *push = vu0_scale_xyz(axes[1], vu0_const_x(0x3DCCCCCD));
    } else {
        *push = vu0_scale_xyz(axes[1], vu0_const_x(0xBDCCCCCD));
    }
}

static __inline__ f32 spring(Moby *moby, f32 damage, f32 bounce) {
    Health *health = func_00476690(moby);

    if (health) {
        if (health->f4 <= damage) {
            bounce = 0.25f;
        } else if (health->f0 <= damage) {
            bounce = 0.75f;
        }
    }
    return bounce;
}

static __inline__ s32 is_kind(Moby *moby, s32 kind) {
    return moby && moby->f24 && moby->f24->f46 == kind;
}

static __inline__ s32 is_big(Moby *moby) {
    return moby->f24 && moby->f24->f46 == 5 && (moby->f24->f45 & 0x40);
}

static __inline__ f32 rise_of(const vu0_q *speed, vu0_q slide) {
    return ((const f32 *)speed)[2] - vec_z(slide);
}

static __inline__ void push_away(vu0_q *place, vu0_q from, vu0_q to) {
    *place = vu0_sub_xyz(*place, vu0_scale_xyz(vu0_sub_xyz(from, to), vu0_const_x(0x3F8CCCCD)));
}

static __inline__ void push_away2(vu0_q *place, const vu0_q *from, vu0_q to) {
    vu0_q way = vu0_scale_xyz(vu0_sub_xyz(*from, to), vu0_const_x(0x3F8CCCCD));

    *place = vu0_sub_xyz(*place, way);
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

static __inline__ f32 clamped(f32 x, f32 low, f32 high) {
    return larger(smaller(x, high), low);
}

static __inline__ vu0_q random_vector(f32 low, f32 high) {
    f32 x = func_004725D8(low, high);
    f32 y = func_004725D8(low, high);
    f32 z = func_004725D8(low, high);

    return vu0_join(vu0_pair_floats(x, y), vu0_z_float(z));
}

static __inline__ s32 above(vu0_q normal) {
    return vec_z(normal) > -0.6f;
}

static __inline__ s32 leans(vu0_q normal, f32 bounce) {
    return vec_z(normal) > -0.6f && bounce > 1.01f;
}

static __inline__ void floor_z(vu0_q *v) {
    if (vec_z(*v) < 0.0f) {
        *v = vu0_set_z(*v, vu0_const_x(0));
    }
}

static __inline__ void shrink(vu0_q *v) {
    *v = vu0_scale_xyz(*v, vu0_const_x(0x3D99999A));
}

static __inline__ vu0_q scaled(const vu0_q *v) {
    vu0_q r = *v;

    return vu0_scale_xyz(r, vu0_const_x(0x3D99999A));
}

static __inline__ void drag(vu0_q *speed) {
    vu0_q part = *speed;

    part = vu0_scale_lit(part, 0.075f);
    floor_z(&part);
    *speed = vu0_sub_xyz(*speed, part);
}

/* Tests the eight corners of a hoverbike against the world and the objects round it: pushes it out of what it touches,
 * hurts the object it runs into, turns its speed away from the surface and throws sparks. Returns whether it touched
 * anything. */
s32 func_L02_004C5B78(Moby *moby, Vehicle *vehicle) {
    Vars *vars = vehicle->vars;
    s32 pass, hit;
    s32 touched = 0;
    s32 told = 0;
    s32 i;

    moby->f98 = 0;
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < 8; i++) {
            vu0_q point = vu0_turn_point(D_0022213C[i], moby->fC0, moby->f10);
            s32 kind;

            if (pass == 1 && func_L02_004C5A18(moby->f10, point)) {
                push_away(&moby->f10, point, D_0023EEE0);
                point = vu0_turn_point(D_0022213C[i], moby->fC0, moby->f10);
            }
            if (func_00444710(&point, 0, D_003A5ED0[i])) {
                kind = 12;
                hit = 1;
            } else {
                hit = func_004420A0(&point, D_003A5ED0[i], 4, moby) != 0;
                kind = func_00445488();
            }
            if (hit) {
                f32 speed, bounce, along, high, low, rise;
                vu0_q normal, slide;
                s32 soft;

                if (pass == 0) {
                    break;
                }
                bounce = D_00222134;
                speed = length_of(vars->f250);
                soft = func_L02_004C5920(kind);
                if (soft) {
                    bounce = 1.01f;
                }
                if (func_L02_004C5970(kind)) {
                    bounce = 0.75f;
                    if (!told) {
                        s32 loud;

                        told = 1;
                        loud = vars->f2D8 & 4 ? told : 0;
                        if (vars->f2B8) {
                            func_00517F30(vars->f2B8);
                        }
                        vehicle->f202 = told;
                        if (loud) {
                            func_0053CCF0(vars, 0xFFFFFFFF, 13, -1);
                        }
                    }
                } else {
                    Moby *other = D_0023EED8;

                    if (other) {
                        s32 flags = 0x800;
                        f32 damage;
                        vu0_q push;
                        vu0_q *axes = moby->fC0;

                        if (D_0021E6F4 != 1 && D_0021DE36) {
                            flags = 0xC00;
                        }
                        damage = (length_of(vars->f250) - D_003A5F90.f14) / (D_003A5F90.f18 - D_003A5F90.f14);
                        damage = smaller(damage, 1.0f);
                        damage = larger(damage, 0.0f);
                        damage = func_004756D0(2.0f, 20.0f, damage) * vars->f338;
                        push = push_to(moby->fC0, vu0_sub_xyz(other->f10, moby->f10));
                        if (other->fBC == 0x24C8) {
                            func_00474580(other, moby, 0x800, point, push, 999.0f);
                            bounce = 0.25f;
                        } else if (func_004776D8(other)) {
                            if (speed >= D_003A5F90.f14 * 0.5f) {
                                func_00474580(other, moby, 0x800, point, push, damage);
                                bounce = 0.25f;
                            }
                        } else if (func_L01_005917A0(other)) {
                            Health *health = func_00476690(other);
                            f32 amount;

                            if (health) {
                                health->f24 = 0;
                                health->f2A = 0;
                                health->f18 = 0;
                                amount = health->f4 + 1.0f;
                            } else {
                                amount = 9999.9f;
                            }
                            func_L00_005E85D0(other, moby, 0x800, D_0023EEE0, amount);
                        } else if (speed >= D_003A5F90.f14) {
                            if (other && other->f24 && other->f24->f46 == 0x16) {
                                func_00474580(other, moby, 0x800, point, push, damage);
                                bounce = spring(other, damage, bounce);
                            } else if (!func_00510CA8(other) && other->f24 && other->f24->f46 == 5 && (other->f24->f45 & 0x40)) {
                                func_00474580(other, moby, flags, point, push, damage);
                                bounce = spring(other, damage, bounce);
                            }
                        }
                    }
                }
                touched = 1;
                if (!func_L02_004C5970(kind)) {
                    moby->f10 = vu0_add_xyz(moby->f10, vu0_sub_xyz(D_0023EEF0, point));
                }
                normal = unit_of(vu0_sub_xyz(D_0023EEE0, point));
                if (vec_z(normal) > -0.6f) {
                    bounce = smaller(bounce, D_00222138);
                }
                slide = part_along(normal, vars->f250, bounce, &along);
                if ((u8)leans(normal, bounce)) {
                    slide = vu0_scale_z(slide, vu0_float_x(1.01f / bounce));
                }
                low = 0.16666667f;
                high = 0.25f;
                if (soft || vec_z(normal) > -0.6f) {
                    f32 z = vec_z(slide);

                    slide = vu0_resize_xy(&slide, length_flat(slide) * 1.5f);
                    slide = vu0_set_z(slide, vu0_float_x(z));
                    low *= 0.5f;
                    high *= 0.5f;
                }
                rise = ((f32 *)&vars->f250)[2];
                rise -= vec_z(slide);
                if (rise > low) {
                    high -= low;
                    low = rise - low;
                    high = low / high;
                    high = smaller(high, 1.0f);
                    low *= func_004756D0(0.0f, 0.2f, high);
                    slide = vu0_add_z(slide, vu0_float_x(low));
                }
                vars->f250 = vu0_sub_xyz(vars->f250, slide);
                if (along > 0.100000009f) {
                    if (!soft && !func_L02_004C59B0(kind)) {
                        s32 count = func_004756A8(10, 20, clamped(ratio(along - 0.100000009f, 0.149999991f), 0.0f, 1.0f));
                        vu0_q flight = vu0_scale_apart_xyz(vars->f250, vu0_const_x(0x3F000000));
                        s32 n;

                        flight = vu0_sub_xyz(flight, vu0_scale_xyz(slide, vu0_const_x(0x3C23D70A)));
                        flight = vu0_sub_xyz(flight, vu0_scale_xyz(normal, vu0_const_x(0x3CCCCCCE)));
                        flight = vu0_add_z(flight, vu0_const_x(0x3D99999A));
                        for (n = 0; n < count; n++) {
                            vu0_q place, way, pull;
                            f32 least = -0.0500000045f;
                            f32 most = 0.0500000045f;
                            vu0_q spread = random_vector(least, most);

                            if (dot(spread, normal) > 0.0f) {
                                spread = vu0_neg_xyz(spread);
                            }
                            way = vu0_add_xyz(flight, spread);
                            func_00472798(&place, 0.0f, 0.3f);
                            pull = normal;
                            pull = vu0_scale_xyz(pull, vu0_float_x(dot(place, normal)));
                            pull = vu0_scale_lit(pull, 0.8f);
                            place = vu0_sub_xyz(place, pull);
                            place = vu0_add_xyz(place, D_0023EEE0);
                            func_L01_005CF2A8(&place, &way, 0.005f, func_00472590(30, 60), 0x80003CFF, 0.0f, 2.0f, 0.99f);
                        }
                        func_004E1F90(0, 0, moby);
                    }
                }
                if (moby->f20 == 3 || moby->f20 == 5) {
                    vu0_q part;

                    part = vars->f250;
                    part = vu0_scale_lit(part, 0.075f);
                    if (vec_z(part) < 0.0f) {
                        part = vu0_set_z(part, vu0_const_x(0));
                    }
                    vars->f250 = vu0_sub_xyz(vars->f250, part);
                }
            }
        }
        if (!hit) {
            break;
        }
    }
    moby->f98 = moby->f24->f10;
    return touched;
}
