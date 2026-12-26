/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x9C];
    s32 f9C;
    u8 padA0[0x580];
    u128 goal;
    u8 pad630[0x56];
    u8 spawn_fade;
} TrooperCommandVars;

typedef struct {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x14];
    u16 mode_flags;
    u8 pad36[0x76];
    TrooperCommandVars *vars;
    u8 padB0[0x40];
    u128 rotation;
} TrooperCommandMoby;

typedef struct {
    f32 launch_speed;
    f32 launch_rise_speed;
    u8 pad8[4];
    union {
        u8 b;
        s32 i;
    } fC;
    u128 rotation;
} TrooperCommandParams;

void route_trooper_reset(TrooperCommandMoby *);
void route_trooper_spawn_bone_effect(TrooperCommandMoby *);
void route_trooper_launch_callback(void);
void route_trooper_action_end_callback(void);
void moby_launch_forward(TrooperCommandMoby *, f32, f32);
s32 moby_start_action(TrooperCommandMoby *, s32, void (*)(void), s32, s32, s32, f32);
void moby_set_state(TrooperCommandMoby *, s32, s32);
void moby_reaction_vars_setup(TrooperCommandMoby *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles an order sent to a trooper, after resetting it: 0 and 1 launch it with a velocity, 2
   sends it to a point, 3 plays action 10, 5 places it at a position and rotation and fades it
   in. */
void route_trooper_handle_command(TrooperCommandMoby *moby, s32 command, TrooperCommandParams *params) {
    TrooperCommandVars *vars = moby->vars;
    route_trooper_reset(moby);
    switch (command) {
        case 1:
            if (params->fC.b != 0) {
                route_trooper_spawn_bone_effect(moby);
            }
            moby_launch_forward(moby, params->launch_speed * 0.016666668f, params->launch_rise_speed * 0.016666668f);
            moby_start_action(moby, 3, route_trooper_launch_callback, 0, 0, 0, 0.0f);
            moby_set_state(moby, 1, 1);
            break;
        case 0:
            moby_launch_forward(moby, params->launch_speed * 0.016666668f, params->launch_rise_speed * 0.016666668f);
            moby_start_action(moby, 3, route_trooper_launch_callback, 0, 0, 0, 0.0f);
            vars->f9C = params->fC.i;
            moby_set_state(moby, 1, 1);
            break;
        case 2:
            vars->goal = *(u128 *)params;
            moby_set_state(moby, 0xB, 5);
            break;
        case 3:
            moby_start_action(moby, 0xA, route_trooper_action_end_callback, 0, 0, 1, 0.0f);
            moby_set_state(moby, 2, 2);
            break;
        case 4:
            break;
        case 5:
            moby->position = *(u128 *)params;
            moby->rotation = params->rotation;
            moby->mode_flags = (moby->mode_flags & 0xFF7F) | 0x800;
            vars->spawn_fade = 1;
            moby_reaction_vars_setup(moby, 0x18, 8, 4, 0x29, 0xFFFF, 0xFFFF, -1, -1);
            moby_set_state(moby, 3, 3);
            break;
    }
}
