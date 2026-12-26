#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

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

extern u8 D_0021EE18;
extern s32 first_player_pad;
extern u8 game_settings[];
extern s32 gui_context_current(void);
extern void *local_hero_get(s32);
extern void ui_play_sound(s32);
extern void pause_menu_format_toggle_row(s32);

static inline SettingsSelection *settings_selection(s32 context)
{
    if (D_0021EE18 != 0) {
        return (SettingsSelection *)first_player_pad;
    }
    return ((HeroSettings *)local_hero_get(context))->settings;
}

/* Flips the flag byte for the current profile's group and item in the settings table, plays menu
   sound 16 and redraws the row. */
void controls_menu_toggle_item_flag(void)
{
    s32 player = gui_context_current();
    SettingsSelection *profile;
    u8 *base;
    s32 group;
    s32 item;
    u8 *flag;

    profile = settings_selection(player);

    group = profile->group;
    base = game_settings;
    item = profile->item;
    base += 0xB4;
    flag = base + (group * 4 + item);
    if (*flag != 0)
        *flag = 0;
    else
        *flag = 1;
    ui_play_sound(16);
    pause_menu_format_toggle_row(player);
}
