/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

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

extern s32 anim_passed_frame_mp(Moby *, f32);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern f32 func_L01_00653FD8(f32);
extern void *spawn_moby_d1b(Moby *, vu0_q, vu0_q, f32, f32);
extern s32 func_004E2EF0(s32, s32, void *);
extern void func_00493E80(vu0_q *, s32, u32, s32, s32, vu0_q, f32, f32, f32, s32);
extern vu0_q D_L00_00222390[];

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Fires a shot from a barrel at a target and returns the way to the target. */
static __inline__ vu0_q shoot(Moby *moby, vu0_q from, vu0_q aim, f32 damage, f32 speed) {
    speed = func_L01_00653FD8(speed);
    aim = vu0_sub_xyz(aim, from);
    spawn_moby_d1b(moby, from, aim, damage, speed);
    func_004E2EF0(12, 0, moby);
    return aim;
}

/* Fires the object's two barrels in turn at its target, with a sound and a flash in front of the barrel. */
void func_L01_004C9C88(Moby *moby) {
    Vars *vars = moby->vars;

    if (anim_passed_frame_mp(moby, 2.0f) || anim_passed_frame_mp(moby, 5.0f) || anim_passed_frame_mp(moby, 8.0f)) {
        vu0_q from, flash;

        func_0046D258(moby, 1, &from);
        flash = unit_of(shoot(moby, from, vars->target, vars->f288, 75.0f));
        flash = vu0_add_xyz(flash, from);
        func_00493E80(&flash, 2, 0x5F5F5F5F, 0, 2, D_L00_00222390[0], 1.0f, 4.0f, 0.0f, 0);
    }
    if (anim_passed_frame_mp(moby, 3.0f) || anim_passed_frame_mp(moby, 6.0f) || anim_passed_frame_mp(moby, 9.0f)) {
        vu0_q from, flash;

        func_0046D258(moby, 0, &from);
        flash = unit_of(shoot(moby, from, vars->target, vars->f288, 75.0f));
        flash = vu0_add_xyz(flash, from);
        func_00493E80(&flash, 2, 0x5F5F5F5F, 0, 2, D_L00_00222390[0], 1.0f, 4.0f, 0.0f, 0);
    }
}
