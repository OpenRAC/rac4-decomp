/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class23A8;

typedef struct {
    u8 pad0[0x13C];
    s32 f13C;
    u8 pad140[0x1C0 - 0x140];
    f32 f1C0;
    f32 f1C4;
    u8 pad1C8[0x49C - 0x1C8];
    f32 f49C;
    u8 pad4A0[0x4B8 - 0x4A0];
    u8 f4B8;
    u8 pad4B9[0x4D0 - 0x4B9];
    vu0_q jump_target;
} Vars23A8;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    Class23A8 *model_class;
    u8 pad28[0x34 - 0x28];
    u16 mode_bits;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars23A8 *vars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q rot;
} Moby23A8;

typedef struct {
    f32 forward_speed;
    f32 upward_speed;
    f32 f8;
    union {
        u8 b;
        s32 i;
    } fC;
    vu0_q destination;
} Msg23A8;

extern s32 D_221280;
extern void npc_activate(Moby23A8 *);
extern void npc_appear_state_handler(void);
extern void moby_launch_forward(Moby23A8 *, f32, f32);
extern void moby_jump_to(Moby23A8 *, f32, vu0_q);
extern s32 moby_start_action_pal(Moby23A8 *, s32, void (*)(void), s32, s32, s32, f32);
extern void func_00474368(Moby23A8 *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern void spawn_effect_class_dispatch(void *, Moby23A8 *, vu0_q *, vu0_q *, s32, s32, s32);
extern void moby_reaction_vars_setup(Moby23A8 *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles a message sent to the moby: moves it, teleports it or changes its animation. */
void npc_handle_message(Moby23A8 *moby, s32 message, Msg23A8 *args) {
    Vars23A8 *vars = moby->vars;

    switch (message) {
    case 0:
        npc_activate(moby);
        moby->scale = moby->model_class->scale * args->f8;
        moby_launch_forward(moby, args->forward_speed * 0.020000001f, args->upward_speed * 0.020000001f);
        moby_start_action_pal(moby, 0xB, npc_appear_state_handler, 0, 0, 0, 0.0f);
        vars->f13C = args->fC.i;
        break;
    case 3: {
        vu0_q old;
        f32 y, x, angle;

        npc_activate(moby);
        old = moby->pos;
        moby->pos = vu0_add_z(old, vu0_const_x(0x3F000000));
        y = rand_range_pal(-1.0f, 1.0f);
        moby->pos = vu0_add_y(moby->pos, vu0_float_x(y));
        x = rand_range_pal(-1.0f, 1.0f);
        moby->pos = vu0_add_x(moby->pos, vu0_float_x(x));
        angle = math_atan2_pal(vec_x(moby->pos) - vec_x(old), vec_y(moby->pos) - vec_y(old));
        ((f32 *)&moby->rot)[2] = angle;
        vars->f1C0 = angle;
        vars->f1C4 = angle;
        moby_launch_forward(moby, 0.120000005f, 0.120000005f);
        moby_start_action_pal(moby, 0xB, npc_appear_state_handler, 0, 0, 0, 0.0f);
        break;
    }
    case 1:
        npc_activate(moby);
        if (((u8 *)args)[0xD] != 0) {
            vu0_q dest = args->destination;

            moby_jump_to(moby, args->f8 + vec_z(dest) - vu0_lane_z(moby->pos), dest);
        } else {
            moby_launch_forward(moby, args->forward_speed * 0.020000001f, args->upward_speed * 0.020000001f);
        }
        moby_start_action_pal(moby, 0xB, npc_appear_state_handler, 0, 0, 0, 0.0f);
        if (args->fC.b != 0) {
            spawn_effect_class_dispatch(&D_221280, moby, &moby->pos, &moby->rot, 0, 0, 0);
        }
        break;
    case 2:
        npc_activate(moby);
        vars->jump_target = *(vu0_q *)args;
        vars->f49C = *(f32 *)&args->destination;
        func_00474368(moby, 7, -1);
        break;
    case 4:
        npc_activate(moby);
        moby->scale = moby->model_class->scale * *(f32 *)((u8 *)args + 0x14);
        moby_jump_to(moby, *(f32 *)&args->destination, *(vu0_q *)args);
        moby_start_action_pal(moby, 0xB, npc_appear_state_handler, 0, 0, 0, 0.0f);
        break;
    case 5:
        npc_activate(moby);
        moby->pos = *(vu0_q *)args;
        moby->rot = args->destination;
        moby->mode_bits = (moby->mode_bits & 0xFF7F) | 0x800;
        vars->f4B8 = 1;
        moby_reaction_vars_setup(moby, 0xA, -1, 4, 7, 0xFFFF, 0xFFFF, -1, -1);
        func_00474368(moby, 1, -1);
        break;
    }
}
