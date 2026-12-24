/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"


extern void func_L02_004C6788(u8 *);
extern void func_L02_004C6CF8(u8 *, u8 *);
extern void func_L02_004C7470(u8 *, u8 *);
extern void func_L02_004C7648(u8 *, u8 *);
extern void func_L02_004C78D0(u8 *, u8 *);
extern void func_L02_004C7C48(u8 *, u8 *);
extern void func_L02_004C7EB0(u8 *, u8 *, f32 *, f32 *, f32 *);
extern void func_L02_004C8008(u8 *, u8 *, s32, f32 *);
extern void func_L02_004C8158(u8 *, u8 *, s32, f32 *);
extern void func_L00_0063D200(u8 *, u8 *, s32, f32 *);
extern void func_L02_004C7F30(u8 *, u8 *, f32, f32, f32);
extern void func_L02_004C82E8(u8 *, u8 *, s32);
extern void func_L02_004C5B78(u8 *, u8 *);

/* The length of v in x. */
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(squares, vu0_ones()), saved, squares);
}

/* Runs one tick of a driven moby: its sub-steps, three tuning values, the move by its velocity, and records the speed. */
void func_L02_004C8918(u8 *moby, u8 *owner, s32 arg2)
{
    u8 *vars = *(u8 **)(owner + 0x170);
    f32 x;
    f32 y;
    f32 z;

    func_L02_004C6788(moby);
    func_L02_004C6CF8(moby, owner);
    func_L02_004C7470(moby, owner);
    func_L02_004C7648(moby, owner);
    func_L02_004C78D0(moby, owner);
    func_L02_004C7C48(moby, owner);
    func_L02_004C7EB0(moby, owner, &x, &y, &z);
    func_L02_004C8008(moby, owner, arg2, &x);
    func_L02_004C8158(moby, owner, arg2, &y);
    func_L00_0063D200(moby, owner, arg2, &z);
    func_L02_004C7F30(moby, owner, x, y, z);
    func_L02_004C82E8(moby, owner, arg2);
    *(vu0_q *)(moby + 0x10) = vu0_add_xyz(*(vu0_q *)(moby + 0x10), *(vu0_q *)(vars + 0x250));
    func_L02_004C5B78(moby, owner);
    vu0_store_x((f32 *)(vars + 0x2F0), length(*(vu0_q *)(vars + 0x250)));
}
