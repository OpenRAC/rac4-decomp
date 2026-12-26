#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Player {
    u8 prefix[0x2F10];
    s32 slot;
} Player;
extern u8 pause_menu_states[];
extern s32 control_layout[];
extern u8 camera_turn_speed_setting[];
extern char pause_menu_percent_format[];
extern Player *local_hero_get(s32 context);
extern const char *text_get(s32 id);
extern s32 libc_sprintf(char *output, const char *format, ...);

/* Formats the player's percentage setting row (label and a value out of 64 shown as percent). */
void pause_menu_format_percent_row(s32 player_index)
{
    u32 menu = (u32)pause_menu_states + (u32)player_index * 0x1F8u;
    Player *player = local_hero_get(player_index);
    char *row_text = (char *)(menu + 0xD4);
    u32 slot = (u32)player->slot * 4u;
    const char *format = pause_menu_percent_format;
    s32 setting = *(s32 *)((u32)control_layout + slot);
    const char *label = text_get(0x3162);
    u32 record = (u32)setting * 40u + slot + (u32)camera_turn_speed_setting;
    s32 percent = (s32)((u32) * (s32 *)record * 100u) / 64;

    libc_sprintf(row_text, format, label, percent);
}
