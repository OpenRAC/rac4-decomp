/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"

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
    u8 padB0[0x48];
    f32 heading;
} Moby;

extern s32 D_002239D0[2];
extern void func_0046C978(Moby *, s32, vu0_q *);
extern vu0_q func_L01_004B3898(Moby *);
extern vu0_q func_004756E0(vu0_q, vu0_q, f32);
extern f32 func_L01_0064EEA8(f32);
extern f32 func_00474E20(vu0_q, vu0_q, void *, f32, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00453B58(f32, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern void func_L01_00443F58(Moby *, vu0_q *, vu0_q *, s32, f32, f32);

/* Launches the moby's shot from its bone toward its target, the direction turned by at most 20 degrees
 * from the aim. */
void func_L01_004B3070(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q start;
    vu0_q velocity;
    vu0_q target;
    vu0_q mid;
    f32 third;
    vu0_q from;
    f32 dist;
    f32 yaw;
    f32 aim;
    f32 turn;
    f32 speed;

    func_0046C978(moby, 7, &start);
    third = 1.0f / 3.0f;
    target = func_L01_004B3898(moby);
    from = vu0_set_z(start, vu0_float_x(vec_z(target)));
    mid = func_004756E0(from, target, 0.75f);
    dist = func_00474E20(start, mid, 0, func_L01_0064EEA8(third), -0.0033333334140479565f);
    yaw = func_004539F0(vec_x(mid) - vec_x(start), vec_y(mid) - vec_y(start));
    aim = func_00453B10(func_00453B10(moby->heading, vars->f4D8), vars->f558);
    turn = func_00453B58(yaw, aim);
    turn = turn > 0.3490658402442932f ? 0.3490658402442932f : turn;
    turn = turn < -0.3490658402442932f ? -0.3490658402442932f : turn;
    yaw = func_00453B10(aim, turn);
    speed = func_L01_0064EEA8(third);
    velocity = func_004FE8D8((void *)D_002239D0, speed, yaw);
    velocity = vu0_set_z(velocity, vu0_float_x(dist));
    func_L01_00443F58(moby, &start, &velocity, 0, 0.0033333334140479565f, vars->f28A);
}
