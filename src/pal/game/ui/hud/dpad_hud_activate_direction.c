/* cflags: -O2 -G16 -fopt-stack -mno-check-zero-division -ffunction-sections */
#include "common.h"
#include "pal/record_001F1480.h"
#include "pal/record_003093A0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
typedef struct { s32 a; s32 b; } Pair;
typedef struct { s32 pad[10]; s32 active[4]; s32 pad2[4]; s32 timer[4]; } State;
extern Entry dpad_commands[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 current_level;
extern s32 dpad_hud_command_refresh_timer;
extern s32 D_00221318;
extern u32 play_time_frames;
s32 D_0021F73C__pal = 0;
extern void callback_list_append_pal(s32 *a, void (*b)(void *), s32 c);
extern s32 timer_tick_pal(s32 *arg0);
extern void message_request_once_pal(s32, s32, s32);
extern s32 squad_command_find_target(Pair *out, s32 i, s32 b);
extern void moby_draw_request_marker(void *);
extern u8 *squad_get_pal(void);
extern s32 gui_context_current_pal(void);

void dpad_hud_refresh_commands(void)
{
    State *flags = (State *)((u8 *)dpad_hud_states + gui_context_current_pal() * 0x64);
    Pair cur;
    s32 i;

    if (is_online_game == 0 && D_0021EE58 == 0) {
        if (timer_tick_pal(&dpad_hud_command_refresh_timer)) {
            dpad_hud_command_refresh_timer = 0x14;
            for (i = 0; i < 4; i++) {
                if (flags->active[i] != 0)
                    continue;
                if (squad_command_find_target(&cur, i, dpad_commands[i].b)) {
                    switch (cur.a) {
                    case 2:
                        message_request_once_after_delay(0x3460, 0x7F1, 0x3E8, 2);
                        break;
                    case 10:
                        if ((u32)message_records[1681].f4 < play_time_frames)
                            message_records[1681].f4 = play_time_frames;
                        break;
                    case 11:
                        if (play_time_frames - message_records[1681].f4 < 0x1388)
                            message_request_once_pal(0x333A, 0x785, 2);
                        break;
                    case 5:
                        message_request_once_after_delay(0x292A, 0x2A1, 0x15E, 2);
                        break;
                    case 6:
                        message_request_once_after_delay(0x292E, 0x2A5, 0x1F4, 2);
                        break;
                    case 12:
                        break;
                    case 9:
                        if (current_level != 1)
                            message_request_once_pal(0x2987, 0x2FE, 2);
                        message_request_after_delay(0x3202, 0x709, 0x5DC, 2);
                        break;
                    }
                    if (dpad_commands[i].a != cur.a || dpad_commands[i].b != cur.b) {
                        dpad_commands[i].a = cur.a;
                        dpad_commands[i].b = cur.b;
                        if (dpad_commands[i].a != 1)
                            flags->timer[i] = 0x5A;
                    }
                    if (dpad_commands[i].a == 9) {
                        if (squad_get_pal()[3] == 0)
                            flags->timer[i] = 0x5A;
                    }
                } else {
                    dpad_commands[i].a = 0;
                    dpad_commands[i].b = 0;
                    flags->timer[i] = 0;
                }
            }
        }
        if (dpad_commands[3].a == 2)
            callback_list_append_pal(&D_00221318, moby_draw_request_marker, dpad_commands[3].b);
    }
    D_0021F73C__pal |= 2;
}

s32 D_0021F7C8[4] = {13, 12, 11, 16};
extern u32 ui_palette_get_color(s32, s32);
extern s32 ui_player_get_equipped_weapon(s32);
extern u32 ui_player_get_color_pal(s32, s32);

/* Returns the color of a d-pad entry: by its command type in single player, and in multiplayer a
   shared color whose alpha drops to 20 percent for the matching weapon. */
u32 dpad_hud_get_entry_color(s32 row)
{
    u32 context = gui_context_current_pal();
    u32 color;
    if (is_online_game == 0 && D_0021EE58 == 1) {
        color = ui_palette_get_color(4, 3);
        if (ui_player_get_equipped_weapon(context < 1) == *(s32 *)((u32)D_0021F7C8 + ((u32)row << 2))) {
            u32 alpha = color >> 24;
            f32 scaled = (f32)alpha;
            color = ((u32)(s32)(scaled * 0.2f) << 24) | (color & 0x00FFFFFF);
        }
    } else {
        s32 kind = *(s32 *)((u32)dpad_commands + (u32)row * 12);
        switch (kind) {
        case 9:
            color = ui_palette_get_color(4, 3);
            break;
        case 12:
            color = ui_player_get_color_pal(0, 2);
            break;
        default:
            color = 0x80D0D0D0;
            break;
        }
    }
    return color;
}

typedef int Quad __attribute__((mode(TI)));
typedef struct Player {
    u8 pad[0xA0];
    Quad position;
} Player;
extern Player *D_0021EE38;
extern s32 dpad_hud_widgets;
f32 D_0021F738__pal = 0.0f;

extern void squad_notice_add_for_moby(u8 *, s32);
/* The caller passes the full position in a0. The callee ignores it. */
extern void squad_notice_add(Quad, s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_alpha(u32, f32);
extern s32 func_0047CE20(u32);
extern s32 gui_element_set_text_ntsc(s32, u32);
extern s32 gui_element_set_position_ntsc(s32, f32, f32);
extern s32 ui_player_can_equip_weapon(s32, s32);
extern void func_004AF168(void);
extern void func_004A90A0(void);
extern s32 ui_player_try_equip_weapon(s32, s32);

/* Activate one of the four HUD rows for the current player. */
void dpad_hud_activate_direction(s32 row)
{
    s32 player = gui_context_current_pal();
    PalRecord003093A0 *hud = &dpad_hud_states[player];

    if (!is_online_game && !D_0021EE58) {
        s32 handle;

        if (dpad_commands[row].b)
            squad_notice_add_for_moby((u8 *)dpad_commands[row].b, 0);
        else
            squad_notice_add(D_0021EE38->position, dpad_commands[row].a, 0);
        hud->value[1][row] = 15;
        hud->value[3][row] = 0;
        D_0021F738__pal = 4.0f;
        D_0021F73C__pal |= 8;
        gui_element_set_alpha(ui_id_offset(&dpad_hud_widgets, 100), 1.0f);
        handle = ui_id_offset(&dpad_hud_widgets, 100);
        gui_element_set_text_ntsc(handle, func_0047CE20(dpad_commands[row].a));
        gui_element_set_position_ntsc(ui_id_offset(&dpad_hud_widgets, 100), 0.128f, 0.7f);
    } else if (ui_player_can_equip_weapon(player, D_0021F7C8[row])) {
        func_004AF168();
        func_004A90A0();
        hud->value[1][row] = 15;
        hud->value[3][row] = 0;
        ui_player_try_equip_weapon(player, D_0021F7C8[row]);
    }
}
