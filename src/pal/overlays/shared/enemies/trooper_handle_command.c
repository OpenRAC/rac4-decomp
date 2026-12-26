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
    u8 pad140[0x4B8 - 0x140];
    f32 f4B8;
    u8 pad4BC[0x4DC - 0x4BC];
    u8 f4DC;
    u8 pad4DD[0x4F0 - 0x4DD];
    vu0_q goal_position;
} TrooperVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    MobyClass *class_data;
    u8 pad28[0x34 - 0x28];
    u16 mode_flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    TrooperVars *vars;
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
} TrooperCommand;

extern s32 D_221280;
extern void trooper_randomize_look(Moby *);
extern void trooper_grow_in_action(void);
extern void moby_launch_forward(Moby *, f32, f32);
extern void moby_jump_to(Moby *, f32, vu0_q);
extern s32 moby_start_action_pal(Moby *, s32, void (*)(void), s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void spawn_effect_class_dispatch(void *, Moby *, vu0_q *, vu0_q *, s32, s32, s32);
extern void moby_reaction_vars_setup(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles a command sent to the trooper: walk in, appear near the spot, jump in, move to a
   point, or teleport there. */
void trooper_handle_command(Moby *moby, s32 command, TrooperCommand *params) {
    TrooperVars *pvars = moby->vars;

    switch (command) {
    case 0:
        trooper_randomize_look(moby);
        moby->scale = moby->class_data->scale * params->f8;
        moby_launch_forward(moby, params->forward_speed * 0.020000001f, params->f4 * 0.020000001f);
        moby_start_action_pal(moby, 2, trooper_grow_in_action, 0, 0, 0, 0.0f);
        pvars->f13C = params->fC.i;
        func_00474368(moby, 1, -1);
        break;
    case 3:
        trooper_randomize_look(moby);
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
        moby_start_action_pal(moby, 2, trooper_grow_in_action, 0, 0, 0, 0.0f);
        func_00474368(moby, 1, -1);
        break;
    case 1:
        trooper_randomize_look(moby);
        if (((u8 *)params)[0xD] != 0) {
            vu0_q dest = params->destination;

            moby_jump_to(moby, params->f8 + vec_z(dest) - vu0_lane_z(moby->pos), dest);
        } else {
            moby_launch_forward(moby, params->forward_speed * 0.020000001f, params->f4 * 0.020000001f);
        }
        moby_start_action_pal(moby, 2, trooper_grow_in_action, 0, 0, 0, 0.0f);
        if (params->fC.b != 0) {
            spawn_effect_class_dispatch(&D_221280, moby, &moby->pos, &moby->rot, 0, 0, 0);
        }
        func_00474368(moby, 1, -1);
        break;
    case 2:
        trooper_randomize_look(moby);
        pvars->goal_position = *(vu0_q *)params;
        pvars->f4B8 = *(f32 *)&params->destination;
        func_00474368(moby, 9, -1);
        break;
    case 4:
        trooper_randomize_look(moby);
        moby->scale = moby->class_data->scale * *(f32 *)((u8 *)params + 0x14);
        moby_jump_to(moby, *(f32 *)&params->destination, *(vu0_q *)params);
        moby_start_action_pal(moby, 2, trooper_grow_in_action, 0, 0, 0, 0.0f);
        func_00474368(moby, 1, -1);
        break;
    case 5:
        trooper_randomize_look(moby);
        moby->pos = *(vu0_q *)params;
        moby->rot = params->destination;
        moby->mode_flags = (moby->mode_flags & 0xFF7F) | 0x800;
        pvars->f4DC = 1;
        moby_reaction_vars_setup(moby, 0xD, -1, 4, 0xC, 0xFFFF, 0xFFFF, -1, -1);
        func_00474368(moby, 1, -1);
        break;
    }
}
