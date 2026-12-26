#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
typedef struct { s32 a; s32 b; } Pair;
typedef struct { s32 pad[10]; s32 active[4]; s32 pad2[4]; s32 timer[4]; } State;
extern Entry dpad_commands[];
extern u8 dpad_hud_states[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 current_level;
extern s32 dpad_hud_command_refresh_timer;
extern s32 D_00221218;
extern s32 message_records[];
extern u32 play_time_frames;
s32 dpad_hud_update_mask = 0;
extern void callback_list_append(s32 *a, void (*b)(void *), s32 c);
extern s32 timer_tick(s32 *arg0);
extern void message_request_once(s32, s32, s32);
extern void message_request_once_after_delay(s32, s32, s32, s32);
extern void message_request_after_delay(s32, s32, s32, s32);
extern s32 squad_command_find_target(Pair *out, s32 i, s32 b);
extern void moby_draw_request_marker(void *);
extern u8 *squad_get(void);
extern s32 gui_context_current(void);

/* Every 20 frames in single player, looks up the command of each d-pad direction, queues the
   matching help messages and starts a highlight when a command changes. Also requests a marker
   for the fourth direction's target when its type is 2. */
void dpad_hud_refresh_commands(void)
{
    State *state = (State *)(dpad_hud_states + gui_context_current() * 0x64);
    Pair command;
    s32 i;

    if (is_online_game == 0 && D_0021EDD8 == 0) {
        if (timer_tick(&dpad_hud_command_refresh_timer)) {
            dpad_hud_command_refresh_timer = 0x14;
            for (i = 0; i < 4; i++) {
                if (state->active[i] != 0)
                    continue;
                if (squad_command_find_target(&command, i, dpad_commands[i].b)) {
                    switch (command.a) {
                    case 2:
                        message_request_once_after_delay(0x3460, 0x7F1, 0x4B0, 2);
                        break;
                    case 10:
                        if ((u32)message_records[0x4ED0 / 4] < play_time_frames)
                            message_records[0x4ED0 / 4] = play_time_frames;
                        break;
                    case 11:
                        if (play_time_frames - message_records[0x4ED0 / 4] < 6000)
                            message_request_once(0x333A, 0x785, 2);
                        break;
                    case 5:
                        message_request_once_after_delay(0x292A, 0x2A1, 0x1A4, 2);
                        break;
                    case 6:
                        message_request_once_after_delay(0x292E, 0x2A5, 0x258, 2);
                        break;
                    case 12:
                        break;
                    case 9:
                        if (current_level != 1)
                            message_request_once(0x2987, 0x2FE, 2);
                        message_request_after_delay(0x3202, 0x709, 0x708, 2);
                        break;
                    }
                    if (dpad_commands[i].a != command.a || dpad_commands[i].b != command.b) {
                        dpad_commands[i].a = command.a;
                        dpad_commands[i].b = command.b;
                        if (dpad_commands[i].a != 1)
                            state->timer[i] = 0x5A;
                    }
                    if (dpad_commands[i].a == 9) {
                        if (squad_get()[3] == 0)
                            state->timer[i] = 0x5A;
                    }
                } else {
                    dpad_commands[i].a = 0;
                    dpad_commands[i].b = 0;
                    state->timer[i] = 0;
                }
            }
        }
        if (dpad_commands[3].a == 2)
            callback_list_append(&D_00221218, moby_draw_request_marker, dpad_commands[3].b);
    }
    dpad_hud_update_mask |= 2;
}
