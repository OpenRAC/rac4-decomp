/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x288];
    u8 f288;
    u8 pad289[0x87];
    vu0_q target;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 func_L00_005F0BD8(Moby *, f32);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern void *func_L01_004AC708(Moby *, vu0_q, vu0_q, f32, f32);
extern void func_00493E80(vu0_q *, s32, u32, s32, s32, vu0_q, f32, f32, f32, s32);
extern vu0_q D_L00_00222390[];

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Fires a shot from each of the object's two barrels at its target, with a flash in front of the barrel. */
void func_L01_004AF7C8(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q from, flash, aim;

    if (func_L00_005F0BD8(moby, 1.0f) || func_L00_005F0BD8(moby, 6.0f)) {
        func_0046D258(moby, 2, &from);
        aim = vu0_sub_xyz(vars->target, from);
        func_L01_004AC708(moby, from, aim, vars->f288, 30.0f);
        flash = unit_of(aim);
        flash = vu0_add_xyz(flash, from);
        func_00493E80(&flash, 2, 0x5F5F5F5F, 0, 2, D_L00_00222390[0], 1.0f, 4.0f, 0.0f, 0);
        func_0046D258(moby, 1, &from);
        aim = vu0_sub_xyz(vars->target, from);
        func_L01_004AC708(moby, from, aim, vars->f288, 30.0f);
        flash = unit_of(aim);
        flash = vu0_add_xyz(flash, from);
        func_00493E80(&flash, 2, 0x5F5F5F5F, 0, 2, D_L00_00222390[0], 1.0f, 4.0f, 0.0f, 0);
    }
}
