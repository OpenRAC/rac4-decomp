/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    char name[16];
} Name;

typedef struct {
    u8 pad0[0x1C];
    s32 winning_team, winning_player;
} Result;

typedef struct {
    u8 pad0[0x2F10];
    s32 id, team;
    u8 pad2F18[0xD2];
    u8 controller;
    u8 pad2FEB[0x205];
} Player;

typedef struct {
    s32 first, second;
    u32 flags;
} Message;

typedef struct {
    u8 pad0[0x24];
    s16 timer;
    u8 pad26, active;
} Display;

extern s32 hud_hidden[];
extern Result match_results;
extern Name *D_L00_0021E070;
extern char match_result_winner_format[], match_result_banner_text_format[];
extern s32 *hero_count_ptr;
extern Player local_heroes[];
extern s32 D_00354690[];
extern s32 current_level;
extern Message message_records[];
extern Display message_state;
extern s32 split_screen_mode, font_current;
extern u8 language_setting[];
extern s32 screen_info[];

extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern const char *team_get_name(s32);
extern s32 message_request_once_per_level(s16, s16, s32);
extern s32 message_is_pending(s16);
extern void ui_overlays_request_forward(s32, u32, s32);
extern s32 map_selection_is_active_forward_ntsc(s32);
extern void map_selection_cancel_forward_ntsc(s32);
extern void font_select(s32);
extern s32 font_string_width_unscaled(const char *, s32);
extern void draw_rounded_box_ntsc(s32, s32, s32, s32, s32, s32);
extern void func_00469610(f32, f32, f32, f32, s32, s32);
extern void font_draw_string(f32, f32, f32, u64, const char *, s32, f32, s32, s32, u64, f32, f32);

/* Draws the banner at the end of a match naming the winning player or team, or a tie or time
   limit, and requests the matching voice message. */
/* Format the round result, register the message and draw the result banner. */
s32 match_result_banner_draw(void)
{
    char text[64];
    s32 i;
    s32 local_won;
    Player *player, *local;
    Player *member;
    s32 k, local_team_won;
    s32 j;
    s32 id, message_index;
    u32 color;
    s32 x, y, height, width, old, font;
    f32 scale;

    if (hud_hidden[0])
        return 0;
    color = 0x80D6CBBE;
    message_index = -1;
    id = -1;
    if (match_results.winning_player != -1) {
        libc_sprintf(text, match_result_winner_format, D_L00_0021E070[match_results.winning_player].name, text_get(0x2CF0));
        local_won = 0;
        for (i = 0, player = local_heroes; i < *hero_count_ptr; i++, player = &local_heroes[i]) {
            if (player->id == match_results.winning_player) {
                local_won = 1;
                break;
            }
        }
        if (local_won) {
            id = 0x339F;
            message_index = 0x7E0;
            message_request_once_per_level(id, message_index, 2);
        } else {
            id = 0x33A0;
            message_index = 0x7E1;
            message_request_once_per_level(id, message_index, 2);
        }
    } else if (match_results.winning_team != -1) {
        libc_sprintf(text, text_get(0x1B9F), team_get_name(match_results.winning_team));
        switch (match_results.winning_team) {
        case 0:
            id = 0x33A1;
            message_index = 0x7E2;
            message_request_once_per_level(id, message_index, 2);
            break;
        case 1:
            id = 0x33A2;
            message_index = 0x7E3;
            message_request_once_per_level(id, message_index, 2);
            break;
        case 2:
            id = 0x33A3;
            message_index = 0x7E4;
            message_request_once_per_level(id, message_index, 2);
            break;
        case 3:
            id = 0x33A4;
            message_index = 0x7E5;
            message_request_once_per_level(id, message_index, 2);
            break;
        case 4:
            id = 0x33A7;
            message_index = 0x7E8;
            message_request_once_per_level(id, message_index, 2);
            break;
        case 5:
            id = 0x33A6;
            message_index = 0x7E7;
            message_request_once_per_level(id, message_index, 2);
            break;
        case 6:
            id = 0x34F1;
            message_index = 0x7FC;
            message_request_once_per_level(id, message_index, 2);
            break;
        case 7:
            id = 0x33A5;
            message_index = 0x7E6;
            message_request_once_per_level(id, message_index, 2);
            break;
        default:
            local_team_won = 0;
            for (k = 0, member = local_heroes; k < *hero_count_ptr; k++, member = &local_heroes[k]) {
                if (member->team == match_results.winning_team) {
                    local_team_won = 1;
                    break;
                }
            }
            if (local_team_won) {
                id = 0x339F;
                message_index = 0x7E0;
                message_request_once_per_level(id, message_index, 2);
            } else {
                id = 0x33A0;
                message_index = 0x7E1;
                message_request_once_per_level(id, message_index, 2);
            }
            break;
        }
    } else if (D_00354690[0] != 1) {
        id = 0x34F3;
        message_index = 0x7FE;
        message_request_once_per_level(id, message_index, 2);
        libc_sprintf(text, match_result_banner_text_format, text_get(0x3477));
    } else {
        id = 0x34F4;
        message_index = 0x7FF;
        message_request_once_per_level(id, message_index, 2);
        libc_sprintf(text, match_result_banner_text_format, text_get(0x185E));
    }
    if (id != -1 && message_index != -1) {
        if ((message_records[message_index].flags & (1U << ((current_level - 1) % 20))) && !message_state.active && !message_is_pending(id)) {
            message_state.active = 1;
            message_state.timer = 50;
        }
        message_records[0x7FD].flags |= (1U << ((current_level - 1) % 20));
        message_records[0x7FE].flags |= (1U << ((current_level - 1) % 20));
        message_records[0x7FF].flags |= (1U << ((current_level - 1) % 20));
        message_records[0x800].flags |= (1U << ((current_level - 1) % 20));
    }
    for (j = 0, local = local_heroes; j < *hero_count_ptr; j++, local = &local_heroes[j]) {
        ui_overlays_request_forward(local->controller, 32, 0);
        if (map_selection_is_active_forward_ntsc(local->controller))
            map_selection_cancel_forward_ntsc(local->controller);
    }
    old = font_current;
    x = 0;
    y = 0;
    height = 0;
    scale = 1.0f;
    font = 1;
    switch (split_screen_mode) {
    case 0:
        y = -140;
        height = 40;
        if ((u32)(language_setting[0] - 2) < 4) {
            height = 20;
            font = 0;
        }
        break;
    case 1:
        y = -60;
        height = 20;
        font = 0;
        break;
    case 2:
    case 3:
        x = 20;
        y = -60;
        height = 20;
        font = 0;
        break;
    }
    font_select(font);
    width = font_string_width_unscaled(text, -1) + 10;
    if ((split_screen_mode == 2 || split_screen_mode == 3) && language_setting[0] == 5) {
        scale = 0.85f;
        width *= scale;
        height *= scale;
    }
    draw_rounded_box_ntsc(screen_info[1] / 2 + y, screen_info[1] / 2 + y + height,
                 screen_info[0] / 2 - width / 2 + x, screen_info[0] / 2 + width / 2 + x, 51, 0x33423E39);
    func_00469610(screen_info[1] / 2 + y, screen_info[1] / 2 + y + height,
                  screen_info[0] / 2 - width / 2 + x, screen_info[0] / 2 + width / 2 + x, 51, 0x6080786D);
    font_draw_string(screen_info[0] / 2 + x, screen_info[1] / 2 + y + 2.0f * scale, scale,
                  color, text, -1, scale, 1, 1, 0x80000000ULL, 2.0f, 2.0f);
    font_select(old);
    return 0;
}
