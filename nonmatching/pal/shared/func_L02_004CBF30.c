/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. SIZE ours 2060 / disc 2064.
 * Check: python3 tools/check_func.py --version pal func_L02_004CBF30 nonmatching/pal/shared/func_L02_004CBF30.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"

typedef struct {
    u8 pad000[0x250];
    vu0_q f250;
} Body;

typedef struct {
    vu0_q turn;
    vu0_q size;
    vu0_q place;
    vu0_q pad30;
} Joint;

typedef struct {
    u8 pad000[0x170];
    Body *f170;
    u8 pad174[0x1DC - 0x174];
    f32 f1DC;
    f32 f1E0;
    f32 f1E4;
    u8 pad1E8[8];
    f32 f1F0;
    f32 f1F4;
    u8 pad1F8[0x3F0 - 0x1F8];
    Joint joints[9];
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q fC0;
} Moby;

register vu0_q vf15 __asm__("vf15");

#define turn_axis(axis, angle)                                                                                 \
    __extension__({                                                                                            \
        vu0_q turn_, word_, half_;                                                                             \
        s32 axis_ = (axis);                                                                                    \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn_));                                                     \
        __asm__("mfc1 %0, %1" : "=r"(half_) : "f"((angle) * 0.5f));                                            \
        vf15 = half_;                                                                                          \
        __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %2, $0, 1f\n\taddi %1, %2, -1\n\t"                     \
                "beq %1, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"                                     \
                "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"                                                         \
                "1:\tvaddx.x %0, %0, $vf15x\n"                                                                 \
                "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"                                                 \
                : "+j"(turn_), "=&r"(word_) : "r"(axis_), "j"(vf15));                                          \
        vu0_vf21 = word_;                                                                                      \
        turn_;                                                                                                 \
    })

extern void func_L02_004CBE78(f32 *val, f32 target);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a > b ? b : a;
}

/* 0 to 1, fast at first. */
static __inline__ f32 ease_out(f32 t) {
    t = 1.0f - t;
    return 1.0f - t * t;
}

static __inline__ vu0_q make(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

static __inline__ vu0_q euler_quat(const f32 *angle) {
    f32 sc[2];
    s32 state;
    vu0_q a, b, c;
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;

    a = vu0_call_c60(angle[0] * 0.5f, state);
    b = vu0_call_c60(angle[1] * 0.5f, state);
    c = vu0_call_c60(angle[2] * 0.5f, state);
    sc[0] = vec_x(a);
    sc[1] = vec_x(__builtin_prot3w(a));
    sx = sc[0];
    cx = sc[1];
    sc[0] = vec_x(b);
    sc[1] = vec_x(__builtin_prot3w(b));
    sy = sc[0];
    cy = sc[1];
    sc[0] = vec_x(c);
    sc[1] = vec_x(__builtin_prot3w(c));
    sz = sc[0];
    cz = sc[1];
    cxsz = cx * sz;
    sxcz = sx * cz;
    cxcz = cx * cz;
    sxsz = sx * sz;
    return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

static __inline__ void set_euler(vu0_q *turn, f32 t, f32 x, f32 y, f32 z) {
    f32 angle[4];

    angle[0] = t * x;
    angle[1] = y;
    angle[2] = t * z;
    angle[3] = 0.0f;
    *turn = euler_quat(angle);
}

static __inline__ vu0_q units(f32 t, f32 k, f32 unit) {
    f32 x = t * k;

    return vu0_float_x(x * unit);
}

static __inline__ void axis_turn(vu0_q *out, s32 axis, f32 angle) {
    *out = turn_axis(axis, angle);
}

void func_L02_004CBF30(Moby *moby) {
    Vars *vars = moby->vars;
    Body *body = vars->f170;
    f32 first, up, down;
    f32 t, out;

    if (moby->f20 == 5) {
        first = 1.0f;
        up = 0.0f;
        down = 0.0f;
    } else if (moby->f20 != 4) {
        first = 0.0f;
        up = 0.0f;
        down = 0.0f;
    } else {
        f32 side = dot(body->f250, moby->fC0);
        f32 speed = fmin_asm(ratio(fabs_asm(side), 0.48000002f), 1.0f);

        if (side > 0.0f) {
            if (vars->f1F4 > 0.0f) {
                f32 scale = speed * 1.5f;
                first = scale * vars->f1F4;
            } else if (vars->f1F4 == 0.0f) {
                first = speed * vars->f1F4;
            } else {
                first = 0.0f;
            }
        } else {
            first = 0.0f;
        }
        if (vars->f1F0 < 0.0f) {
            up = 0.0f;
            down = speed * vars->f1F0 * -0.6f;
        } else if (vars->f1F0 > 0.0f) {
            down = 0.0f;
            up = speed * vars->f1F0 * 0.6f;
        } else {
            down = 0.0f;
            up = 0.0f;
        }
    }

    func_L02_004CBE78(&vars->f1DC, first);
    t = vars->f1DC;
    out = ease_out(t);
    axis_turn(&vars->joints[0].turn, 1, t * 0.2617994f);
    vars->joints[1].place = vu0_set_x(vars->joints[1].place, units(t * t, 0.0f, 1024.0f));
    vars->joints[2].place = vu0_set_x(vars->joints[2].place, units(t * t, 0.5f, 1024.0f));
    axis_turn(&vars->joints[1].turn, 1, t * 0.2617994f);
    vars->joints[1].place = vu0_set_z(vars->joints[1].place, vu0_float_x(out * 1024.0f));
    vars->joints[2].place = vu0_set_z(vars->joints[2].place, units(out, 0.8f, 1024.0f));
    axis_turn(&vars->joints[2].turn, 1, t * 0.5235988f);

    func_L02_004CBE78(&vars->f1E0, first + up);
    t = vars->f1E0;
    out = ease_out(t);
    axis_turn(&vars->joints[3].turn, 2, t * -0.2617994f);
    axis_turn(&vars->joints[4].turn, 2, t * -0.2617994f);
    vars->joints[4].place = vu0_set_x(vars->joints[4].place, units(t * t, 0.0f, 1024.0f));
    vars->joints[5].place = vu0_set_x(vars->joints[5].place, units(t * t, 0.0f, 1024.0f));
    axis_turn(&vars->joints[5].turn, 2, t * -0.5235988f);
    vars->joints[4].place = vu0_set_y(vars->joints[4].place, vu0_float_x(out * 1024.0f));
    vars->joints[5].place = vu0_set_y(vars->joints[5].place, vu0_float_x(out * 1024.0f));

    func_L02_004CBE78(&vars->f1E4, first + down);
    t = vars->f1E4;
    out = ease_out(t);
    set_euler(&vars->joints[6].turn, t, -0.5235988f, 0.0f, -0.2617994f);
    set_euler(&vars->joints[7].turn, vars->f1E4, 0.0f, 0.0f, -0.2617994f);
    set_euler(&vars->joints[8].turn, vars->f1E4, 0.0f, 0.0f, -0.5235988f);
    vars->joints[7].place = vu0_set_x(vars->joints[7].place, units(t * t, 0.0f, -1024.0f));
    vars->joints[8].place = vu0_set_x(vars->joints[8].place, units(t * t, 0.0f, -1024.0f));
    vars->joints[7].place = vu0_set_y(vars->joints[7].place, vu0_float_x(out * -1024.0f));
    vars->joints[8].place = vu0_set_y(vars->joints[8].place, vu0_float_x(out * -1024.0f));
    vars->joints[7].place = vu0_set_z(vars->joints[7].place, units(out, -0.15f, 1024.0f));
    vars->joints[8].place = vu0_set_z(vars->joints[8].place, units(out, -0.15f, 1024.0f));
}
