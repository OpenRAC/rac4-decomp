/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct { u8 pad0[0x10]; vu0_q f10; } AimedMoby;
typedef struct {
    u8 pad0[8];
    AimedMoby *(*get_target_moby)(void *, s32);
    s32 (*get_aim_position)(void *, s32, vu0_q *);
} TargetClassOps;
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

extern TargetClassOps *turret_get_target_interface(Moby *);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern vu0_q turret_get_mount_point(Moby *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 difficulty_scale_value(f32);
extern s32 turret_fire_shot(Moby *, s32, vu0_q, vu0_q);
extern s32 game_frame_count;
extern s32 D_00223220;

/* Aims the launcher and fires the next of its six barrels when it is ready. */
void gun_turret_aim_and_fire(Moby *moby) {
    Vars *vars = moby->vars;
    TargetClassOps *class_ops = turret_get_target_interface(moby);
    vu0_q pos;
    vu0_q muzzle;
    vu0_q forward;
    vu0_q origin;
    u8 state;
    s32 should_fire;
    AimedMoby *target;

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
        s32 interval = (s32)((1.0f - vars->spin_speed / 0.26179942f) * 14.0f) + 3;
        should_fire = game_frame_count >= vars->last_shot_time + interval;
    }
    forward = vector_from_angles_pal(&D_00223220, 1.0f, vars->heading, -vars->aim_pitch);
    origin = turret_get_mount_point(moby);
    target = class_ops->get_target_moby != 0 ? class_ops->get_target_moby(vars->target, 0) : 0;
    if (target != 0) {
        pos = target->f10;
    } else if (class_ops->get_aim_position == 0 || !class_ops->get_aim_position(vars->target, 0, &pos)) {
        pos = vu0_add_xyz(origin, vu0_scale_xyz(forward, vu0_const_x(0x42200000)));
    }
    if (should_fire) {
        vu0_q dir;

        moby_joint_world_position_pal(moby, vars->next_barrel + 4, &muzzle);
        dir = vu0_sub_xyz(pos, muzzle);
        dir = vu0_resize_at(&dir, difficulty_scale_value(1.8000001f));
        turret_fire_shot(moby, vars->next_barrel + 4, muzzle, dir);
        vars->next_barrel = (vars->next_barrel + 1) % 6;
        vars->last_shot_time = game_frame_count;
    }
}
