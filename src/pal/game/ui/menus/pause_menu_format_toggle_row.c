#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x54C];
    u8 group;
    u8 pad54D[0xB];
    u8 item;
} SettingsSelection;

typedef struct {
    u8 pad0[0x2F00];
    SettingsSelection *settings;
} HeroSettings;

extern u8 D_0021EE98;
extern s32 first_player_pad;
extern u8 game_settings[];
extern s32 gui_context_current_pal(void);
extern void *local_hero_get_pal(s32);
extern void ui_play_sound(s32);

static inline SettingsSelection *settings_selection(s32 context)
{
    if (D_0021EE98 != 0) {
        return (SettingsSelection *)first_player_pad;
    }
    return ((HeroSettings *)local_hero_get_pal(context))->settings;
}

extern s32 pause_menu_states[];
extern char pause_menu_row_format[];
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);

/* Formats a player's on/off setting row from the flag selected by two bytes of the pad or
   profile record. */
void pause_menu_format_toggle_row(s32 player)
{
    SettingsSelection *selection;
    const char *format;
    s32 index;
    const char *first;
    const char *second;
    s32 item;
    s32 table;

    item = player * 0x1F8 + (s32)pause_menu_states;
    selection = settings_selection(player);
    index = selection->group * 4 + selection->item;
    item += 0x114;
    format = pause_menu_row_format;
    first = text_get(0x3209);
    table = (s32)game_settings - (0 - index);
    second = text_get(*(u8 *)(table + 0xB4) != 0 ? 0x175 : 0x176);
    libc_sprintf((char *)item, format, first, second);
}

/* Flips the flag byte for the current profile's group and item in the settings table, plays menu
   sound 16 and redraws the row. */
void controls_menu_toggle_item_flag(void)
{
    s32 context = gui_context_current_pal();
    SettingsSelection *selection;
    u8 *base;
    s32 group;
    s32 item;
    u8 *setting;

    selection = settings_selection(context);

    group = selection->group;
    base = game_settings;
    item = selection->item;
    base += 0xB4;
    setting = base + (group * 4 + item);
    if (*setting != 0)
        *setting = 0;
    else
        *setting = 1;
    ui_play_sound(16);
    pause_menu_format_toggle_row(context);
}
