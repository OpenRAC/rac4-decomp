/* cflags: @divpad -x c++ -mvu0-use-vf0-vf6 */
/* C++ for one operator, <? (a minimum): the min.s of the lean stands in the delay slot of a bc1f (0x4CBFF0), where an asm never
   goes, and SN's C compiler makes a min.s of its own only with -ffast-math, which drops the products with 0.0f that the disc has
   (100 bytes shorter). The same file as C, with a < b ? a : b: 20 bytes longer; with fmin_asm: 4 bytes shorter; in both only the
   code in front of the first call differs. cc1plus.exe comes with the same toolchain. */
extern "C" {
#include "common.h"
#include "vu0.h"
#include "vu0_axis_held.h"
#include "names/pal/levels.h"
}

typedef struct {
    u8 pad000[0x250];
    vu0_q velocity;
} Body;

typedef struct {
    vu0_q turn;
    u8 pad10[0x10];
    vu0_q offset;
    u8 pad30[0x10];
} Joint;

typedef struct {
    u8 pad000[0x170];
    Body *body;
    u8 pad174[0x1DC - 0x174];
    f32 up_bend;
    f32 right_bend;
    f32 left_bend;
    u8 pad1E8[0x1F0 - 0x1E8];
    f32 stick_x;
    f32 stick_y;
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

extern "C" {
void winged_vehicle_ease_wing_bend(f32 *value, f32 target);
void winged_vehicle_bend_wings(Moby *moby);
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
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

/* vu0_call_c60 (vu0.h) for a file with a variable of $vf15 (vu0_axis_held.h): the asms name it instead of clobbering vf15. */
#define sin_cos(angle)                                                                                         \
    __extension__({                                                                                            \
        vu0_q lanes_;                                                                                          \
        __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle));                                                    \
        __asm__("qmtc2.ni %1, $vf15" : "=j"(vu0_vf15) : "r"(lanes_));                                          \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(lanes_), "=j"(vu0_vf15) : "j"(vu0_vf15));          \
        lanes_;                                                                                                \
    })

static __inline__ vu0_q second(vu0_q lanes) {
    vu0_q y;

    __asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
    return y;
}

static __inline__ vu0_q euler_quat(const f32 *angle) {
    f32 sc[2];
    vu0_q a, b, c;
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;
    vu0_q lo, hi;

    a = sin_cos(angle[0] * 0.5f);
    b = sin_cos(angle[1] * 0.5f);
    c = sin_cos(angle[2] * 0.5f);
    sx = sc[0] = vec_x(a);
    cx = sc[1] = vec_x(second(a));
    sy = sc[0] = vec_x(b);
    cy = sc[1] = vec_x(second(b));
    sz = sc[0] = vec_x(c);
    cz = sc[1] = vec_x(second(c));
    cxcz = cx * cz;
    cxsz = cx * sz;
    sxcz = sx * cz;
    sxsz = sx * sz;
    lo = vu0_quad_floats(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz);
    hi = vu0_quad_floats(cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
    return vu0_join(lo, hi);
}

static __inline__ vu0_q euler(f32 x, f32 z, f32 y) {
    f32 angle[4];

    angle[0] = x;
    angle[1] = y;
    angle[2] = z;
    angle[3] = 0.0f;
    return euler_quat(angle);
}

/* Half the angle of a turn, into $vf15. */
static __inline__ void load_half(f32 half) {
    vu0_q word = vu0_held_angle(half);

    /* FAKEMATCH: the move does not write $0. The clobber gives it the weight of one more register in sched1, which then takes the
     * words of the offsets first where they are level; the disc has them first. Without it 46 instructions differ. */
    __asm__("qmtc2.ni %1, %0" : "=j"(vu0_vf15) : "r"(word) : "$0");
}

/*
 * One turn of a joint about the x, y or z axis (0, 1 or 2): vu0_turn_axis_held (vu0_axis_held.h) with the move of the angle behind the
 * cleared vector. state is the output that chains the turns.
 * FAKEMATCH: no instruction names spare_, and vu0_vf21 takes the count of the branches, both as in vu0_axis.h.
 */
#define turn_joint_chain(out, axis, angle, state)                                                              \
    __extension__({                                                                                            \
        vu0_q turn_, count_, spare_;                                                                           \
        s32 axis_ = (axis);                                                                                    \
        __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn_));                                                     \
        load_half((angle) * 0.5f);                                                                             \
        __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %1, %4, -1\n\t"                     \
                "beq %1, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"                                    \
                "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"                                                         \
                "1:\tvaddx.x %0, %0, $vf15x\n"                                                                 \
                "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"                                                 \
                : "+j"(turn_), "=&r"(count_), "=&r"(spare_), state : "r"(axis_), "j"(vu0_vf15));               \
        vu0_vf21 = count_;                                                                                     \
        (out) = turn_;                                                                                         \
    })

#define turn_joint(out, axis, angle) turn_joint_chain(out, axis, angle, "=h"(vf15))

/* Bends the nine joints of the winged vehicle's moby, three at a time. While it is driven (state 4) the stick sets how far each
   group should bend, scaled by the speed along the moby's own forward axis; in state 5 the bend is full, in any other state none.
   Each bend is eased towards its target, turns its three joints and shifts two of them. */
void winged_vehicle_bend_wings(Moby *moby) {
    Vars *vars = moby->vars;
    Body *body = vars->body;
    f32 up, left, right, in, out;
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
        f32 speed = dot(body->velocity, moby->fC0);
        f32 speed_share = ratio(fabs_asm(speed), 0.48000002f) <? 1.0f;

        if (speed > 0.0f) {
            if (vars->stick_y > 0.0f) {
                up = speed_share * 1.5f * vars->stick_y;
            } else if (vars->stick_y == 0.0f) {
                up = speed_share * 0.0f;
            } else {
                up = 0.0f;
            }
        } else {
            up = 0.0f;
        }
        if (vars->stick_x < 0.0f) {
            left = speed_share * vars->stick_x * -0.6f;
            right = 0.0f;
        } else if (vars->stick_x > 0.0f) {
            right = speed_share * vars->stick_x * 0.6f;
            left = 0.0f;
        } else {
            left = 0.0f;
            right = 0.0f;
        }
    }
    winged_vehicle_ease_wing_bend(&vars->up_bend, up);
    {
        /* FAKEMATCH: register pin. The third turn does not write $0; named as its output it takes the place of the state, so the
         * move of the angle in front of it gives way to a store of an offset (0x4CC1F0). With turn_joint that store is 8 bytes later. */
        register s32 zero __asm__("$0");
        f32 t = vars->up_bend;

        out = 1.0f - t;
        out = 1.0f - out * out;
        in = t * t;
        turn_joint(vars->joints[0].turn, 1, t * 0.2617994f);
        turn_joint(vars->joints[1].turn, 1, t * 0.2617994f);
        turn_joint_chain(vars->joints[2].turn, 1, t * 0.5235988f, "=r"(zero));
        put_x(&vars->joints[1].offset, in * 0.0f * 1024.0f);
        put_z(&vars->joints[1].offset, out * 1024.0f);
        put_x(&vars->joints[2].offset, in * 0.5f * 1024.0f);
        put_z(&vars->joints[2].offset, out * 0.8f * 1024.0f);
    }
    winged_vehicle_ease_wing_bend(&vars->right_bend, up + right);
    {
        f32 t = vars->right_bend;

        out = 1.0f - t;
        out = 1.0f - out * out;
        in = t * t;
        turn_joint(vars->joints[3].turn, 2, t * -0.2617994f);
        put_x(&vars->joints[4].offset, in * 0.0f * 1024.0f);
        turn_joint(vars->joints[4].turn, 2, t * -0.2617994f);
        turn_joint(vars->joints[5].turn, 2, t * -0.5235988f);
        put_x(&vars->joints[5].offset, in * 0.0f * 1024.0f);
        put_y(&vars->joints[4].offset, out * 1024.0f);
        put_y(&vars->joints[5].offset, out * 1024.0f);
    }
    winged_vehicle_ease_wing_bend(&vars->left_bend, up + left);
    {
        f32 t = vars->left_bend;

        out = 1.0f - t;
        out = 1.0f - out * out;
        in = t * t;
        vars->joints[6].turn = euler(t * -0.5235988f, t * -0.2617994f, 0.0f);
        vars->joints[7].turn = euler(vars->left_bend * 0.0f, vars->left_bend * -0.2617994f, 0.0f);
        vars->joints[8].turn = euler(vars->left_bend * 0.0f, vars->left_bend * -0.5235988f, 0.0f);
        put_x(&vars->joints[7].offset, in * 0.0f * -1024.0f);
        put_y(&vars->joints[7].offset, out * -1024.0f);
        put_z(&vars->joints[7].offset, out * -0.15f * 1024.0f);
        put_x(&vars->joints[8].offset, in * 0.0f * -1024.0f);
        put_y(&vars->joints[8].offset, out * -1024.0f);
        put_z(&vars->joints[8].offset, out * -0.15f * 1024.0f);
    }
}
