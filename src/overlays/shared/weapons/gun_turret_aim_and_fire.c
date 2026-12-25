/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { u8 pad0[0x10]; vu0_q f10; } Target;
typedef struct {
    u8 pad0[8];
    Target *(*f8)(void *, s32);
    s32 (*fC)(void *, s32, vu0_q *);
} Info;
typedef struct {
    u8 pad0[0x50];
    f32 health;
    u8 pad54[0x22C - 0x54];
    f32 heading;
    f32 aim_pitch;
    u8 pad234[0x23C - 0x234];
    f32 spin_speed;
    s32 last_shot_time;
    u8 pad244[0x254 - 0x244];
    void *target;
    u8 pad258[0x280 - 0x258];
    u8 next_barrel;
} Vars;
typedef struct {
    u8 pad0[0x67];
    u8 state;
    u8 pad68[0xAC - 0x68];
    Vars *vars;
} Moby;

extern Info *func_L01_004FA638(Moby *);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern vu0_q func_L01_004FD458(Moby *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern f32 func_L01_0064EEA8(f32);
extern s32 func_L01_004FC498(Moby *, s32, vu0_q, vu0_q);
extern s32 game_frame_count;
extern s32 D_002239D0;

/* Aims the launcher and fires the next of its six barrels when it is ready. */
void gun_turret_aim_and_fire(Moby *moby) {
    Vars *vars = moby->vars;
    Info *class_ops = func_L01_004FA638(moby);
    vu0_q pos;
    vu0_q muzzle;
    vu0_q forward;
    vu0_q origin;
    u8 state;
    s32 should_fire;
    Target *target;

    if (vars->health <= 0.0f) {
        return;
    }
    state = moby->state;
    if (state == 10) {
        return;
    }
    if (state == 11) {
        return;
    }
    if (state == 7) {
        return;
    }
    if (state == 8) {
        return;
    }
    should_fire = 0;
    if (0.0f < vars->spin_speed) {
        s32 interval = (s32)((1.0f - vars->spin_speed / 0.21816617f) * 16.0f) + 4;
        should_fire = game_frame_count >= vars->last_shot_time + interval;
    }
    forward = vector_from_angles(&D_002239D0, 1.0f, vars->heading, -vars->aim_pitch);
    origin = func_L01_004FD458(moby);
    target = class_ops->f8 != 0 ? class_ops->f8(vars->target, 0) : 0;
    if (target != 0) {
        pos = target->f10;
    } else if (class_ops->fC == 0 || !class_ops->fC(vars->target, 0, &pos)) {
        pos = vu0_add_xyz(origin, vu0_scale_xyz(forward, vu0_const_x(0x42200000)));
    }
    if (should_fire) {
        vu0_q dir;

        moby_joint_world_position(moby, vars->next_barrel + 4, &muzzle);
        dir = vu0_sub_xyz(pos, muzzle);
        dir = vu0_resize_at(&dir, func_L01_0064EEA8(1.5000001f));
        func_L01_004FC498(moby, vars->next_barrel + 4, muzzle, dir);
        vars->next_barrel = (vars->next_barrel + 1) % 6;
        vars->last_shot_time = game_frame_count;
    }
}
