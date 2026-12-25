/* Not matching yet: BYTES 90/692 (40 words differ) (tools/try_func.py func_L02_004C9E30 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 -ffast-math */
#include "common.h"
#include "vu0.h"

register vu0_q reg21 __asm__("vf21");

typedef struct {
    vu0_q turn;
    u8 pad10[0x30];
} Joint;

typedef struct {
    u8 pad0[0x1D0];
    f32 f1D0;
    u8 pad1D4[4];
    f32 f1D8;
    u8 pad1DC[0x2D0 - 0x1DC];
    vu0_q f2D0;
    u8 pad2E0[0x10];
    Joint joints[4];
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

extern f32 func_004756D0(f32, f32, f32);

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a < b ? a : b;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* q */
static __inline__ vu0_q axis_turn(s32 axis, s32 *vf15) {
    vu0_q turn;
    vu0_q word, spare;
    s32 state = *vf15;

    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(turn));
    __asm__("vcallms 0xC60\n\t.set noreorder\n\tbeq %4, $0, 1f\n\taddi %2, %4, -1\n\t"
            "beq %2, $0, 2f\n\tnop\n\tb 3f\n\tvaddx.z %0, %0, $vf15x\n"
            "2:\tb 3f\n\tvaddx.y %0, %0, $vf15x\n"
            "1:\tvaddx.x %0, %0, $vf15x\n"
            "3:\n\t.set reorder\n\tvsuby.w %0, %0, $vf15y"
            : "+j"(turn), "=&r"(spare), "=&r"(word), "=h"(state) : "r"(axis), "3"(state));
    *vf15 = state;
    reg21 = word;
    return turn;
}


static __inline__ vu0_q set_z(vu0_q v, vu0_q z) {
    __asm__("vaddx.z %0, $vf0, %1x" : "+j"(v) : "j"(z));
    return v;
}

static __inline__ void lift(vu0_q *v, f32 z) {
    *v = set_z(*v, vu0_float_x(z));
}

/* Bends the four joints of an object and shifts its base with the course of its jump, moving the bend a part of the way each frame. */
void func_L02_004C9E30(Moby *moby) {
    Vars *vars = moby->vars;
    f32 target, t, step;

    if (moby->state != 4) {
        target = 0.0f;
    } else {
        if (vars->f1D0 < 0.4f) {
            t = ratio(vars->f1D0, 0.4f);
            target = (1.0f - t) * 8.0f;
            target = smaller(2.5f, target);
        } else {
            t = ratio(vars->f1D0 - 0.4f, 0.6f);
            func_004756D0(0.0f, -2.0f, t);
            target = -(t * 8.0f);
            target = larger(target, -2.0f);
        }
    }
    step = target - vars->f1D8;
    if (step > 0.0f) {
        if (step <= 0.016666668f) {
            vars->f1D8 = target;
        } else {
            vars->f1D8 += larger(step * 0.25f, 0.016666668f);
        }
    } else {
        if (step >= -0.016666668f) {
            vars->f1D8 = target;
        } else {
            vars->f1D8 += fmin_asm(step * 0.075f, -0.016666668f);
        }
    }
    {
        f32 bend = vars->f1D8;
        f32 angle = bend * -0.12f;
        f32 half = angle * 0.5f;
        s32 vf15;
        vu0_q word;

        __asm__("mfc1 %0, %1" : "=r"(word) : "f"(half));lift(&vars->f2D0, bend * 1024.0f);
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(word));
vars->joints[0].turn = axis_turn(1, &vf15);
        vars->joints[1].turn = axis_turn(1, &vf15);
        vars->joints[2].turn = axis_turn(1, &vf15);
        vars->joints[3].turn = axis_turn(1, &vf15);
    }
}
