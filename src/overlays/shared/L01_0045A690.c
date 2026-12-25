/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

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

extern s32 D_002239D0;
extern void moby_joint_world_position(Type2 *, s32, vu0_q *);
extern vu0_q func_L01_0045B2F8(Type3 *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 func_L01_0064EEA8(f32);
extern f32 func_00474E20(vu0_q, vu0_q, void *, f32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern void func_L01_00443F58(Type2 *, vu0_q *, vu0_q *, s32, f32, f32);

/* Writes a new z into a vector. */
static __inline__ void put_z(vu0_q *v, f32 z) { *v = vu0_set_z(*v, vu0_float_x(z)); }
/* Shoots from the turret's muzzle at the target's lead point, at most 30 degrees off the way the turret faces. */
void func_L01_0045A690(Type3 *self) {
    Type1 *vars = self->fAC;
    vu0_q muzzle;
    vu0_q velocity;
    vu0_q target;
    vu0_q aim;
    f32 speed = 0.33333334f;
    f32 rise;
    f32 turn;
    f32 yaw;

    moby_joint_world_position(vars->f5F0, 1, &muzzle);
    target = func_L01_0045B2F8(self);
    aim = vector_lerp(vu0_set_z(muzzle, vu0_float_x(vec_z(target))), target, 0.75f);
    rise = func_00474E20(muzzle, aim, NULL, func_L01_0064EEA8(speed), -0.0033333334f);
    turn = angle_sub(math_atan2(vec_x(aim) - vec_x(muzzle), vec_y(aim) - vec_y(muzzle)), vars->f5F0->fF8);
    turn = turn < 0.5235988f ? turn : 0.5235988f;
    turn = turn > -0.5235988f ? turn : -0.5235988f;
    yaw = angle_add(vars->f5F0->fF8, turn);
    velocity = func_004FE8D8(&D_002239D0, func_L01_0064EEA8(speed), yaw);
    put_z(&velocity, rise);
    func_L01_00443F58(vars->f5F0, &muzzle, &velocity, 0, 0.0033333334f, vars->f289);
}
