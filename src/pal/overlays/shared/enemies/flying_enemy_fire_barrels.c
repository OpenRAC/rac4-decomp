/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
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
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern void *spawn_moby_d1b(Moby *, vu0_q, vu0_q, f32, f32);
extern void particle_spawn_flat_ring(vu0_q *, s32, u32, s32, s32, vu0_q, f32, f32, f32, s32);
extern vu0_q D_L00_00222390[];

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Fires a shot from each of the object's two barrels at its target, with a flash in front of the barrel. */
void flying_enemy_fire_barrels(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q from, flash, aim;

    if (anim_passed_frame_mp(moby, 1.0f) || anim_passed_frame_mp(moby, 6.0f)) {
        moby_joint_world_position_pal(moby, 2, &from);
        aim = vu0_sub_xyz(vars->target, from);
        spawn_moby_d1b(moby, from, aim, vars->f288, 30.0f);
        flash = unit_of(aim);
        flash = vu0_add_xyz(flash, from);
        particle_spawn_flat_ring(&flash, 2, 0x5F5F5F5F, 0, 2, D_L00_00222390[0], 1.0f, 4.0f, 0.0f, 0);
        moby_joint_world_position_pal(moby, 1, &from);
        aim = vu0_sub_xyz(vars->target, from);
        spawn_moby_d1b(moby, from, aim, vars->f288, 30.0f);
        flash = unit_of(aim);
        flash = vu0_add_xyz(flash, from);
        particle_spawn_flat_ring(&flash, 2, 0x5F5F5F5F, 0, 2, D_L00_00222390[0], 1.0f, 4.0f, 0.0f, 0);
    }
}
