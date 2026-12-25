/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0xF8];
    f32 fF8;
} Type2;

typedef struct {
    u8 pad0[0x289];
    u8 f289;
    u8 pad28A[0x5F0 - 0x28A];
    Type2 *f5F0;
} Type1;

typedef struct {
    u8 pad0[0xAC];
    Type1 *fAC;
} Type3;

extern s32 D_00223220;
extern void func_0046D258(Type2 *, s32, vu0_q *);
extern vu0_q func_L01_0045C5D8(Type3 *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 func_L01_00653FD8(f32);
extern f32 func_004756F8(vu0_q, vu0_q, void *, f32, f32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern f32 func_00454328(f32, f32);
extern vu0_q func_004FF948(void *, f32, f32);
extern void func_L01_00444FC0(Type2 *, vu0_q *, vu0_q *, s32, f32, f32);

/* Writes a new z into a vector. */
static __inline__ void put_z(vu0_q *v, f32 z) { *v = vu0_set_z(*v, vu0_float_x(z)); }
/* Shoots from the turret's muzzle at the target's lead point, at most 30 degrees off the way the turret faces. */
void func_L01_0045B970(Type3 *self) {
    Type1 *vars = self->fAC;
    vu0_q muzzle;
    vu0_q velocity;
    vu0_q target;
    vu0_q aim;
    f32 speed = 0.40000004f;
    f32 rise;
    f32 turn;
    f32 yaw;

    func_0046D258(vars->f5F0, 1, &muzzle);
    target = func_L01_0045C5D8(self);
    aim = vector_lerp(vu0_set_z(muzzle, vu0_float_x(vec_z(target))), target, 0.75f);
    rise = func_004756F8(muzzle, aim, NULL, func_L01_00653FD8(speed), -0.0048f);
    turn = func_00454370(func_00454208(vec_x(aim) - vec_x(muzzle), vec_y(aim) - vec_y(muzzle)), vars->f5F0->fF8);
    turn = turn < 0.5235988f ? turn : 0.5235988f;
    turn = turn > -0.5235988f ? turn : -0.5235988f;
    yaw = func_00454328(vars->f5F0->fF8, turn);
    velocity = func_004FF948(&D_00223220, func_L01_00653FD8(speed), yaw);
    put_z(&velocity, rise);
    func_L01_00444FC0(vars->f5F0, &muzzle, &velocity, 0, 0.0048f, vars->f289);
}
