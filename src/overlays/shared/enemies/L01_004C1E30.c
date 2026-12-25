/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x351];
    u8 f351;
    u8 pad352[0x4BE - 0x352];
    u8 f4BE;
    u8 pad4BF;
    void *f4C0;
    void *f4C4;
    void * f4C8;
    u8 pad4CC[0x500 - 0x4CC];
    vu0_q f500;
} Vars;

typedef struct Moby {
    u8 pad0[0xAC];
    Vars *fAC;
    u8 padB0[0xF8 - 0xB0];
    f32 fF8;
} Moby;

extern s32 D_002239D0;
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_fade_out_anim_layer(void *, void *, s32);
extern f32 func_00474E20(vu0_q, vu0_q, f32 *, f32, f32);
extern vu0_q func_004FE8D8(void *, f32, f32);
extern s32 anim_passed_frame_mp(void *, f32);
extern void func_L01_004C66A0(void *, vu0_q *, vu0_q *, s32, f32);

/* Handles an animation event: 0 frees the two held objects, 1 throws the third at the target, turned at most 30 degrees
   from the way it faces, 4 clears a flag. */
s32 func_L01_004C1E30(Moby *self, s32 event) {
    Vars *vars = self->fAC;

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
            rise = func_00474E20(from, vars->f500, NULL, 0.25f, 1.0f / 360.0f);
            turn = math_atan2(vec_x(vars->f500) - vec_x(from), vec_y(vars->f500) - vec_y(from));
            turn = angle_sub(turn, self->fF8);
            turn = turn < 0.5235988f ? turn : 0.5235988f;
            turn = turn > -0.5235988f ? turn : -0.5235988f;
            velocity = func_004FE8D8(&D_002239D0, 0.25f, angle_add(self->fF8, turn));
            velocity = vu0_set_z(velocity, vu0_float_x(rise));
            func_L01_004C66A0(*(void **)((u8 *)vars + 0x4C8), &from, &velocity, 0, vars->f351);
            *(void **)((u8 *)vars + 0x4C8) = NULL;
        }
        break;
    case 4:
        vars->f4BE &= ~2;
        break;
    }
    return 1;
}
