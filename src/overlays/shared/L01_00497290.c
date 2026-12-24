/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Type3;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    u8 pad30[0x4];
    f32 f34;
    s32 f38;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x4];
    Type3 *f24;
    u8 pad28[0x8];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[0x3C];
    f32 f70;
    u8 pad74[0x38];
    Vars *fAC;
    u8 padB0[0x8];
    s32 fB8;
    u8 padBC[0x34];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Moby;

extern s32 D_0021DDB8[1];
extern Moby *func_0046B930(s32 classId, s32 privateSize);
extern f32 func_004539F0(f32 x, f32 y);
extern void func_00479580(void *arg0, s32 arg1);
extern void func_00473A88(void *object, u8 state, s32 type);
extern void func_004706F0(void *object);

static inline f32 flat_length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Creates a class 0x267F object with 0x50 bytes of private state, sets its owner, position, angles,
   colour and scale, fills the state block, then calls the state setter and the object init. */
Moby *func_L01_00497290(s32 owner, vu0_q pos, vu0_q dir, vu0_q extra, f32 scale) {
    Moby *moby;
    Vars *vars;
    f32 pitch;

    moby = func_0046B930(0x267F, 0x50);
    if (moby != 0) {
        moby->fB8 = owner;
        moby->f10 = pos;
        moby->fF0 = 0.0f;
        pitch = func_004539F0(flat_length(dir), vec_z(dir));
        moby->fF4 = -pitch;
        moby->fF8 = func_004539F0(vec_x(dir), vec_y(dir));
        moby->f30 = 0xFF;
        moby->f32 = 0x40;
        moby->f31 = 1;
        moby->f70 = moby->f24->f24 * 5.0f;
        func_00479580(moby, 0x80103080);
        vars = moby->fAC;
        vars->f0 = dir;
        vars->f10 = extra;
        vars->f34 = scale;
        vars->f20 = pos;
        vars->f38 = D_0021DDB8[0];
        func_00473A88(moby, 0, -1);
        func_004706F0(moby);
    }
    return moby;
}
