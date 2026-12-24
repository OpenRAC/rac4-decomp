/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
typedef struct Joint {
    u8 pad0[0x10];
    vu0_q position;
} Joint;

typedef struct Body Body;

typedef struct {
    u8 pad0[0x10];
    Joint *(*f10)(Body *);
} Methods;

struct Body {
    u8 pad0[0x14];
    Methods *f14;
};

typedef struct {
    s32 f0;
    f32 f4;
    u8 pad8[8];
    s32 f10;
    u8 pad14[4];
    f32 f18;
    s32 f1C;
    u8 pad20[0x1C];
    s32 f3C;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31;
    s16 f32_;
    u8 pad34[0x78];
    Vars *fAC;
} Moby;

extern s32 D_0021DE10[];
extern Body *func_00511060(s32);
extern f32 func_00473FE8(vu0_q, f32, f32, s32, s32);

static __inline__ Joint *joint_of(Body *body) {
    return body ? body->f14->f10(body) : 0;
}

/* Sets the moby's start values and puts it at the height of its anchor or of the ground. */
void func_L41_00448CA0(Moby *moby) {
    Vars *vars = moby->fAC;
    f32 z;

    vars->f10 = -1;
    vars->f1C = 10;
    vars->f18 = 1.0f;
    vars->f4 = 2.0f;
    vars->f3C = 0;
    if (D_0021DE10[0] == 0x29 || D_0021DE10[0] == 0x3D) {
        Joint *joint;

        z = vu0_lane_z(moby->position);
        joint = joint_of(func_00511060(vars->f0));
        if (joint) {
            z = vu0_lane_z(joint->position);
        }
        moby->position = vu0_set_z(moby->position, vu0_float_x(z));
    } else {
        f32 h = func_00473FE8(moby->position, 1.0f, 32.0f, 0, 0);
        moby->position = vu0_set_z(moby->position, vu0_float_x(h));
    }
    moby->f30 = moby->f32_ = 0xFF;
    moby->f20 = 0;
}
