/* Not matching yet: BYTES 466/2064 (195 words differ) (tools/try_func.py func_L02_004CA368 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"

typedef struct {
    u8 pad000[0x250];
    vu0_q f250;
} Body;

typedef struct {
    vu0_q turn;
    u8 pad10[0x10];
    vu0_q offset;
    u8 pad30[0x10];
} Joint;

typedef struct {
    u8 pad000[0x170];
    Body *f170;
    u8 pad174[0x1DC - 0x174];
    f32 f1DC;
    f32 f1E0;
    f32 f1E4;
    u8 pad1E8[0x1F0 - 0x1E8];
    f32 f1F0;
    f32 f1F4;
    u8 pad1F8[0x3F0 - 0x1F8];
    Joint joints[9];
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0;
} Moby;

extern void func_L02_004CA2B0(f32 *, f32);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 scaled(f32 x, f32 size) {
    return x * size;
}

static __inline__ f32 no_shift(void) {
    f32 none;

    __asm__("" : "=f"(none) : "0"(0.0f));
    return none;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void put_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static __inline__ void put_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static __inline__ void put_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static __inline__ vu0_q make(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

static __inline__ vu0_q second(vu0_q lanes) {
    vu0_q y;

    __asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
    return y;
}

static __inline__ vu0_q euler_quat(const f32 *angle, f32 half_y) {
    f32 sc[2];
    s32 vf15;
    vu0_q a, b, c;
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;

    a = vu0_call_c60(angle[0] * 0.5f, vf15);
    b = vu0_call_c60(half_y, vf15);
    c = vu0_call_c60(angle[2] * 0.5f, vf15);
    sx = sc[0] = vec_x(a);
    cx = sc[1] = vec_x(second(a));
    sy = sc[0] = vec_x(b);
    cy = sc[1] = vec_x(second(b));
    sz = sc[0] = vec_x(c);
    cz = sc[1] = vec_x(second(c));
    cxsz = cx * sz;
    sxcz = sx * cz;
    sxsz = sx * sz;
    cxcz = cx * cz;
    return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

static __inline__ vu0_q euler(f32 x, f32 z, f32 none) {
    f32 angle[4];

    angle[0] = x;
    angle[1] = none;
    angle[2] = z;
    angle[3] = none;
    return euler_quat(angle, none);
}

/* The same turn once more: the half angle is still in $vf15. */
#define turn_again(axis, vf15)                                                                                 \
    __extension__({                                                                                            \
        vu0_q turn_, word_, spare_;                                                                            \
        s32 axis_ = (axis);                                                                                    \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn_));                                                     \
        __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %2, %4, -1\n\t"                     \
                "beq %2, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"                                     \
                "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"                                                         \
                "1:\tvaddx.x %0, %0, $vf15x\n"                                                                 \
                "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"                                                 \
                : "+j"(turn_), "=&r"(spare_), "=&r"(word_), "=h"(vf15) : "r"(axis_), "3"(vf15) : "vf15");      \
        vu0_vf21 = word_;                                                                                      \
        turn_;                                                                                                 \
    })

/* Sets the pose of a flyer's nine joints from the way it leans: how far its body tilts and which way it steers each
   move one of three amounts, and every amount bends three joints and shifts two of them. */
void func_L02_004CA368(Moby *moby) {
    Vars *vars = moby->vars;
    Body *body = vars->f170;
    f32 up, left, right, in, out, none;
    s32 vf15;

    if (moby->state == 5) {
        left = 0.0f;
        right = 0.0f;
        up = 1.0f;
    } else if (moby->state != 4) {
        up = 0.0f;
        right = 0.0f;
        left = 0.0f;
    } else {
        f32 lean = dot(body->f250, moby->fC0);
        f32 side = fabs_asm(lean);

        side = ratio(side, 0.40000004f);
        side = smaller(side, 1.0f);

        if (lean > 0.0f) {
            if (vars->f1F4 > 0.0f) {
                up = scaled(side, 1.5f) * vars->f1F4;
            } else if (vars->f1F4 == 0.0f) {
                up = vars->f1F4;
                up = side * up;
            } else {
                up = 0.0f;
            }
        } else {
            up = 0.0f;
        }
        if (vars->f1F0 < 0.0f) {
            left = scaled(side * vars->f1F0, -0.6f);
            right = 0.0f;
        } else if (vars->f1F0 > 0.0f) {
            right = scaled(side * vars->f1F0, 0.6f);
            left = 0.0f;
        } else {
            left = 0.0f;
            right = 0.0f;
        }
    }
    func_L02_004CA2B0(&vars->f1DC, up);
    none = no_shift();
    {
        f32 t = vars->f1DC;

        vars->joints[0].turn = vu0_turn_axis(1, scaled(t, 0.2617994f), vf15);
        in = t * t;
        out = 1.0f - t;
        out = 1.0f - out * out;
        put_z(&vars->joints[2].offset, out * 1024.0f);
        put_x(&vars->joints[1].offset, scaled(in, none) * 1024.0f);
        vars->joints[1].turn = turn_again(1, vf15);
        put_z(&vars->joints[1].offset, scaled(scaled(out, 0.8f), 1024.0f));
        vars->joints[2].turn = vu0_turn_axis(1, scaled(t, 0.5235988f), vf15);
        put_x(&vars->joints[2].offset, scaled(scaled(in, 0.5f), 1024.0f));
    }
    func_L02_004CA2B0(&vars->f1E0, up + right);
    {
        f32 t = vars->f1E0;

        in = t * t;
        out = 1.0f - t;
        out = 1.0f - out * out;
        vars->joints[3].turn = vu0_turn_axis(2, scaled(t, -0.2617994f), vf15);
        vars->joints[4].turn = turn_again(2, vf15);
        put_x(&vars->joints[4].offset, scaled(in, none) * 1024.0f);
        put_x(&vars->joints[5].offset, scaled(in, none) * 1024.0f);
        vars->joints[5].turn = vu0_turn_axis(2, scaled(t, -0.5235988f), vf15);
        put_y(&vars->joints[4].offset, out * 1024.0f);
        put_y(&vars->joints[5].offset, out * 1024.0f);
    }
    func_L02_004CA2B0(&vars->f1E4, up + left);
    {
        f32 t = vars->f1E4;

        in = t * t;
        out = 1.0f - t;
        out = 1.0f - out * out;
        vars->joints[6].turn = euler(scaled(t, -0.5235988f), scaled(t, -0.2617994f), none);
        vars->joints[7].turn = euler(scaled(vars->f1E4, none), scaled(vars->f1E4, -0.2617994f), none);
        vars->joints[8].turn = euler(scaled(vars->f1E4, none), scaled(vars->f1E4, -0.5235988f), none);
        put_x(&vars->joints[7].offset, scaled(in, none) * -1024.0f);
        put_y(&vars->joints[7].offset, out * -1024.0f);
        put_z(&vars->joints[7].offset, scaled(scaled(out, -0.15f), 1024.0f));
        put_x(&vars->joints[8].offset, scaled(in, none) * -1024.0f);
        put_y(&vars->joints[8].offset, out * -1024.0f);
        put_z(&vars->joints[8].offset, scaled(scaled(out, -0.15f), 1024.0f));
    }
}
