/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x351];
    u8 throw_damage;
    u8 pad352[0x4BE - 0x352];
    u8 attack_flags;
    u8 pad4BF;
    void *f4C0;
    void *f4C4;
    void * weapon_moby;
    u8 pad4CC[0x500 - 0x4CC];
    vu0_q target_position;
} TrooperVars;

typedef struct Moby {
    u8 pad0[0xAC];
    TrooperVars *pvars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

extern s32 D_002239D0;
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_fade_out_anim_layer(void *, void *, s32);
extern f32 ballistic_launch_speed(vu0_q, vu0_q, f32 *, f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern s32 anim_passed_frame_mp(void *, f32);
extern void thrown_bomb_launch(void *, vu0_q *, vu0_q *, s32, f32);

/* Handles an animation event: 0 frees the two held objects, 1 throws the third at the target, turned at most 30 degrees
   from the way it faces, 4 clears a flag. */
s32 trooper_throw_action(Moby *self, s32 event) {
    TrooperVars *vars = self->pvars;

    switch (event) {
    case 0:
        moby_fade_out_anim_layer(self, vars->f4C0, 5);
        moby_fade_out_anim_layer(self, vars->f4C4, 5);
        break;
    case 1:
        if (anim_passed_frame_mp(self, 17.0f) != 0) {
            vu0_q from;
            vu0_q velocity;
            f32 rise;
            f32 turn;

            moby_joint_world_position(self, 3, &from);
            rise = ballistic_launch_speed(from, vars->target_position, NULL, 0.25f, 1.0f / 360.0f);
            turn = math_atan2(vec_x(vars->target_position) - vec_x(from), vec_y(vars->target_position) - vec_y(from));
            turn = angle_sub(turn, self->yaw);
            turn = turn < 0.5235988f ? turn : 0.5235988f;
            turn = turn > -0.5235988f ? turn : -0.5235988f;
            velocity = vector_level_from_angle(&D_002239D0, 0.25f, angle_add(self->yaw, turn));
            velocity = vu0_set_z(velocity, vu0_float_x(rise));
            thrown_bomb_launch(*(void **)((u8 *)vars + 0x4C8), &from, &velocity, 0, vars->throw_damage);
            *(void **)((u8 *)vars + 0x4C8) = NULL;
        }
        break;
    case 4:
        vars->attack_flags &= ~2;
        break;
    }
    return 1;
}
