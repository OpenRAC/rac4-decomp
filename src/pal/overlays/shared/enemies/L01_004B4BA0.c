/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x28A];
    u8 f28A;
    u8 pad28B[0x4D8 - 0x28B];
    f32 f4D8;
    u8 pad4DC[0x558 - 0x4DC];
    f32 f558;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 fF8;
} Moby;

extern s32 D_00223220;
extern void func_0046D258(Moby *, s32, vu0_q *);
extern vu0_q func_L01_004B53C8(Moby *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 func_L01_00653FD8(f32);
extern f32 func_004756F8(vu0_q, vu0_q, void *, f32, f32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00454328(f32, f32);
extern vu0_q func_004FF948(void *, f32, f32);
extern void func_L01_00444FC0(Moby *, vu0_q *, vu0_q *, s32, f32, f32);

/* Writes a new z into a vector. */
static __inline__ void put_z(vu0_q *v, f32 z) { *v = vu0_set_z(*v, vu0_float_x(z)); }

/* Shoots from the muzzle at the target's lead point, at most 20 degrees off the way the barrel points. */
void func_L01_004B4BA0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q muzzle;
    vu0_q velocity;
    vu0_q target;
    vu0_q aim;
    f32 speed = 0.40000004f;
    f32 rise;
    f32 turn;
    f32 yaw;
    f32 way;

    func_0046D258(moby, 7, &muzzle);
    target = func_L01_004B53C8(moby);
    aim = vector_lerp(vu0_set_z(muzzle, vu0_float_x(vec_z(target))), target, 0.75f);
    rise = func_004756F8(muzzle, aim, NULL, func_L01_00653FD8(speed), -0.0048f);
    way = func_00454208(vec_x(aim) - vec_x(muzzle), vec_y(aim) - vec_y(muzzle));
    yaw = func_00454328(func_00454328(moby->fF8, vars->f4D8), vars->f558);
    turn = func_00454370(way, yaw);
    turn = turn < 0.34906584f ? turn : 0.34906584f;
    turn = turn > -0.34906584f ? turn : -0.34906584f;
    way = func_00454328(yaw, turn);
    velocity = func_004FF948(&D_00223220, func_L01_00653FD8(speed), way);
    put_z(&velocity, rise);
    func_L01_00444FC0(moby, &muzzle, &velocity, 0, 0.0048f, vars->f28A);
}
