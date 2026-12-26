/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad0[0x13C];
    s32 f13C;
    u8 pad140[0x49C - 0x140];
    f32 f49C;
    u8 pad4A0[0x4F0 - 0x4A0];
    vu0_q goal_position;
} FlyerVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    MobyClass *class_data;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    FlyerVars *vars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q rot;
} Moby;

typedef struct {
    f32 forward_speed;
    f32 f4;
    f32 f8;
    union {
        u8 b;
        s32 i;
    } fC;
    vu0_q destination;
} FlyerCommand;

extern s32 D_221280;
extern void flyer_reset(Moby *);
extern void flyer_anim_launch_callback(void);
extern void moby_launch_forward(Moby *, f32, f32);
extern void moby_jump_to(Moby *, f32, vu0_q);
extern s32 moby_start_action_pal(Moby *, s32, void (*)(void), s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void spawn_effect_class_dispatch(void *, Moby *, vu0_q *, vu0_q *, s32, s32, s32);

/* Handles a message sent to the moby: moves it, teleports it or changes its animation. */
void flyer_handle_message(Moby *moby, s32 message, FlyerCommand *args) {
    FlyerVars *pvars = moby->vars;

    switch (message) {
    case 0:
        flyer_reset(moby);
        moby->scale = moby->class_data->scale * args->f8;
        moby_launch_forward(moby, args->forward_speed * 0.020000001f, args->f4 * 0.020000001f);
        moby_start_action_pal(moby, 1, flyer_anim_launch_callback, 0, 0, 0, 0.0f);
        pvars->f13C = args->fC.i;
        break;
    case 3:
        flyer_reset(moby);
        moby->pos = vu0_add_z(moby->pos, vu0_const_x(0x3F000000));
        {
            f32 y = rand_range_pal(-1.0f, 1.0f);

            moby->pos = vu0_add_y(moby->pos, vu0_float_x(y));
        }
        {
            f32 x = rand_range_pal(-1.0f, 1.0f);

            moby->pos = vu0_add_x(moby->pos, vu0_float_x(x));
        }
        ((f32 *)&moby->rot)[2] = rand_angle_pal();
        moby_launch_forward(moby, 0.120000005f, 0.120000005f);
        moby_start_action_pal(moby, 6, flyer_anim_launch_callback, 0, 0, 0, 0.0f);
        break;
    case 1:
        flyer_reset(moby);
        if (((u8 *)args)[0xD] != 0) {
            vu0_q dest = args->destination;

            moby_jump_to(moby, args->f8 + vec_z(dest) - vu0_lane_z(moby->pos), dest);
        } else {
            moby_launch_forward(moby, args->forward_speed * 0.020000001f, args->f4 * 0.020000001f);
        }
        moby_start_action_pal(moby, 1, flyer_anim_launch_callback, 0, 0, 0, 0.0f);
        if (args->fC.b != 0) {
            spawn_effect_class_dispatch(&D_221280, moby, &moby->pos, &moby->rot, 0, 0, 0);
        }
        break;
    case 2:
        flyer_reset(moby);
        pvars->goal_position = *(vu0_q *)args;
        pvars->f49C = *(f32 *)&args->destination;
        func_00474368(moby, 6, -1);
        break;
    case 4:
        flyer_reset(moby);
        moby->scale = moby->class_data->scale * *(f32 *)((u8 *)args + 0x14);
        moby_jump_to(moby, *(f32 *)&args->destination, *(vu0_q *)args);
        moby_start_action_pal(moby, 1, flyer_anim_launch_callback, 0, 0, 0, 0.0f);
        break;
    }
}
