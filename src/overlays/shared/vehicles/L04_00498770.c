/* cflags: @divpad -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/level_04.h"

typedef struct {
    u8 pad0[0x250];
    vu0_q f250;
    vu0_q f260;
    u8 pad270[0x2D8 - 0x270];
    u32 f2D8;
    u8 pad2DC[0x2E8 - 0x2DC];
    f32 f2E8;
    f32 f2EC;
    s32 f2F0;
} Body;

typedef struct {
    u8 pad0[0x54];
    s32 f54;
    u8 pad58[0x2D0 - 0x58];
    Body *body;
    u8 pad2D4[4];
    f32 f2D8;
    f32 f2DC;
    s32 f2E0;
    s32 f2E4;
    s32 f2E8;
    s32 f2EC;
    u8 pad2F0[0x300 - 0x2F0];
    s32 f300;
    s32 f304;
    u8 pad308[4];
    s32 f30C;
    u8 f310;
    u8 pad311;
    u8 f312;
    u8 pad313;
    s16 f314;
    u8 pad316[2];
    s16 f318;
    s16 f31A;
    s16 f31C;
    s16 f31E;
    s32 f320;
    f32 f324;
    s32 f328;
    u8 f32C;
    u8 pad32D;
    u8 f32E;
    u8 pad32F[0x336 - 0x32F];
    u8 f336;
    u8 f337;
    s32 f338;
    s32 f33C;
    u8 pad340[0x370 - 0x340];
    vu0_q f370;
    vu0_q f380;
    u8 pad390[0x3D0 - 0x390];
    vu0_q f3D0;
    vu0_q f3E0;
    f32 f3F0[4];
    f32 f400[4];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
} Moby;

extern void func_L04_00498038(Moby *, Vars *);
extern void func_L04_00498088(Moby *);
extern void func_L04_0049CB00(Vars *, s32);
extern void func_L04_0049CBF0(Vars *, s32);
extern f32 hover_spring_lengths[4];
f32 D_00221A98[4] = {-0.5f, -0.5f, -0.5f, -0.5f};
f32 hover_spring_rest[4] = {0.54f, 0.54f, 0.23f, 0.23f};

/* Sets the walker's state back: no motion, its down direction, its timers and the reach of its four legs, then updates
   the legs. */
void func_L04_00498770(Moby *self) {
    Vars *vars = self->fAC;
    Body *body = vars->body;
    vu0_q up[1];
    s32 i;
    f32 *reach;

    body->f250 = 0;
    body->f2F0 = 0;
    body->f2E8 = body->f2EC = vars->f54;
    vars->f370 = 0;
    vars->f3D0 = 0;
    vars->f380 = 0;
    vars->f2DC = 0.007f;
    up[0] = vu0_rotated_axis();
    vars->f3E0 = vu0_scale_xyz(up[0], vu0_const_x(0xBF800000));
    vars->f2E4 = 0;
    body->f260 = 0;
    vars->f318 = 0;
    vars->f31A = 0;
    vars->f2E0 = 0;
    vars->f312 = 0;
    vars->f30C = 0;
    vars->f310 = 0;
    vars->f337 = 0;
    vars->f314 = 0;
    vars->f2D8 = 0.6f;
    vars->f336 = 4;
    func_L04_00498038(self, vars);
    vars->f32C = 0x40;
    vars->f324 = -999.0f;
    vars->f2E8 = 0;
    vars->f2EC = 0;
    vars->f300 = 0;
    vars->f304 = 0;
    vars->f320 = 0;
    vars->f31C = 0;
    vars->f31E = 0;
    vars->f328 = 0;
    vars->f32E = 0;
    vars->f338 = 0;
    vars->f33C = 0;
    reach = hover_spring_lengths;
    for (i = 0; i < 4; i++) {
        vars->f3F0[i] = 0.0f;
        vars->f400[i] = -1.0f;
        reach[i] = hover_spring_rest[i] + fabs_asm(D_00221A98[i]);
    }
    func_L04_0049CB00(vars, 0);
    func_L04_0049CB00(vars, 1);
    func_L04_0049CBF0(vars, 2);
    func_L04_0049CBF0(vars, 3);
    body->f2D8 &= 0xFFFFFFF7;
    func_L04_00498088(self);
    body->f2D8 |= 8;
}
