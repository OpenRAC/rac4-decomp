/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x9C];
    s32 f9C;
    u8 padA0[0x400];
    u128 goal_position;
    u8 pad4B0[0x55];
    u8 f505;
} Inner469D18;

typedef struct {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[0x14];
    u16 f34;
    u8 pad36[0x76];
    Inner469D18 *pvars;
    u8 padB0[0x40];
    u128 rotation;
} Arg469D18;

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[4];
    union {
        u8 b;
        s32 i;
    } fC;
    u128 rotation;
} Msg469D18;

void jumping_bot_respawn(Arg469D18 *);
void jumping_bot_start_spawn_effect(Arg469D18 *);
void jumping_bot_jump_action_callback(void);
void moby_launch_forward(Arg469D18 *, f32, f32);
s32 moby_start_action(Arg469D18 *, s32, void (*)(void), s32, s32, s32, f32);
void moby_set_state(Arg469D18 *, s32, s32);
void moby_reaction_vars_setup(Arg469D18 *, s32, s32, s32, s32, s32, s32, s32, s32);

/* Handles a message sent to a bot: 0 and 1 launch it with the given per-second speeds, 2 sets a
   new goal, 5 places it at a position and rotation. */
void jumping_bot_handle_message(Arg469D18 *moby, s32 message, Msg469D18 *data) {
    Inner469D18 *vars = moby->pvars;
    jumping_bot_respawn(moby);
    switch (message) {
        case 1:
            if (data->fC.b != 0) {
                jumping_bot_start_spawn_effect(moby);
            }
            moby_launch_forward(moby, data->f0 * 0.016666668f, data->f4 * 0.016666668f);
            moby_start_action(moby, 0xD, jumping_bot_jump_action_callback, 0, 0, 0, 8.5f);
            moby_set_state(moby, 1, 1);
            break;
        case 0:
            moby_launch_forward(moby, data->f0 * 0.016666668f, data->f4 * 0.016666668f);
            moby_start_action(moby, 0xD, jumping_bot_jump_action_callback, 0, 0, 0, 8.5f);
            vars->f9C = data->fC.i;
            moby_set_state(moby, 1, 1);
            break;
        case 2:
            vars->goal_position = *(u128 *)data;
            moby_set_state(moby, 10, 4);
            break;
        case 5:
            moby->position = *(u128 *)data;
            moby->rotation = data->rotation;
            moby->f34 = (moby->f34 & 0xFF7F) | 0x800;
            vars->f505 = 1;
            moby_reaction_vars_setup(moby, 0x1A, 7, 4, -1, 0xFFFF, 0xFFFF, -1, -1);
            moby_set_state(moby, 2, -1);
            break;
    }
}
