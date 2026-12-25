/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 79/696 (33 words differ).
 * Check: python3 tools/check_func.py --version pal func_L02_004CB9F8 nonmatching/pal/shared/func_L02_004CB9F8.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"

typedef struct {
    vu0_q turn;
    u8 pad10[0x30];
} Joint;

typedef struct {
    u8 pad000[0x1D0];
    f32 speed;
    u8 pad1D4[4];
    f32 lean;
    u8 pad1DC[0x2D0 - 0x1DC];
    vu0_q offset;
    u8 pad2E0[0x10];
    Joint joints[4];
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

extern f32 func_00475FB0(f32, f32, f32);

/* vu0_turn_axis of vu0_axis.h in two parts: the half angle goes to $vf15 once and four turns use it. */
#define axis_angle(angle, vf15)                                                                            \
    {                                                                                                      \
        vu0_q half_; f32 angle_ = (angle);                                                                                       \
        __asm__("mfc1 %0, %1" : "=r"(half_) : "f"(angle_ * 0.5f));                                        \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(half_) : "vf15");                                  \
    }

#define axis_turn(axis, vf15) \
    __extension__({ \
    vu0_q turn_; \
    vu0_q word_, s0_, s1_; \
    s32 axis_ = (axis); \
    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn_)); \
    __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %5, $0, 1f\n\taddi %3, %5, -1\n\tbeq %3, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n1:\tvaddx.x %0, %0, $vf15x\n3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y" : "+j"(turn_), "=&r"(s0_), "=&r"(s1_), "=&r"(word_), "=h"(vf15) : "r"(axis_), "4"(vf15) : "vf15"); \
    vu0_vf21 = word_; \
    turn_; \
    })

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return b > a ? b : a;
}

void func_L02_004CB9F8(Moby *moby) {
    Vars *vars = moby->vars;
    f32 goal;
    f32 part;
    f32 speed;
    f32 gap;
    s32 vf15;

    switch (moby->state) {
        default:
            goal = 0.0f;
            break;
        case 4:
            speed = vars->speed;
            if (speed < 0.4f) {
                part = ratio(speed, 0.4f);
                goal = (1.0f - part) * 8.0f;
                goal = smaller(goal, 2.5f);
            } else {
                part = ratio(speed - 0.4f, 0.6f);
                func_00475FB0(0.0f, -2.0f, part);
                goal = -(part * 8.0f);
                goal = larger(goal, -2.0f);
            }
            break;
    }
    gap = goal - vars->lean;
    if (gap > 0.0f) {
        if (gap <= 0.020000001f) {
            vars->lean = goal;
        } else {
            vars->lean += larger(gap * 0.19414532f, 0.020000001f);
        }
    } else {
        if (gap >= -0.020000001f) {
            vars->lean = goal;
        } else {
            vars->lean += smaller(gap * 0.052982014f, -0.020000001f);
        }
    }
    vars->offset = vu0_set_z(vars->offset, vu0_float_x(vars->lean * 1024.0f));
    axis_angle(vars->lean * -0.12f, vf15);
    vars->joints[0].turn = axis_turn(1, vf15);
    vars->joints[1].turn = axis_turn(1, vf15);
    vars->joints[2].turn = axis_turn(1, vf15);
    vars->joints[3].turn = axis_turn(1, vf15);
}
