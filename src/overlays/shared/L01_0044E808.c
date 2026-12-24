/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x344];
    s32 level;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 D_002239D0;

extern s32 func_L01_00677E70(s32);
extern s32 func_00472590(s32, s32);
extern void func_L01_0044E548(vu0_q, s32);
extern void func_L01_0044E208(vu0_q, s32, s32, s32, s32, f32, f32);
extern vu0_q func_L01_00652B40(void *, vu0_q, vu0_q, s32);
extern f32 func_00472690(void);
extern void func_004534A0(vu0_q *, vu0_q *, vu0_q *);
extern void func_L01_0044E730(vu0_q, vu0_q);

/* Throws dirt and debris from a point, in amounts that grow with the object's level, about one direction. */
void func_L01_0044E808(Moby *moby, vu0_q position, vu0_q direction)
{
    Vars *vars = moby->vars;
    s32 low = func_L01_00677E70(vars->level) * 4;
    vu0_q side;
    vu0_q axis[1];
    vu0_q turn[1];
    vu0_q out[1];

    func_L01_0044E548(position, func_00472590(low, func_L01_00677E70(vars->level) * 6));
    {
        s32 near = func_L01_00677E70(vars->level) << 3;
        s32 far = func_L01_00677E70(vars->level) * 3;
        func_L01_0044E208(position, near, 0x14, 2, 0, 4.0f, 0.0f);
        func_L01_0044E208(position, far, 0x19, 3, 1, 1.0f, 0.75f);
    }
    side = func_L01_00652B40(&D_002239D0, direction, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0)), 1);
    turn[0] = vu0_axis_quat(direction, func_00472690() * 0.5f);
    axis[0] = side;
    func_004534A0(out, axis, turn);
    func_L01_0044E730(position, out[0]);
}
