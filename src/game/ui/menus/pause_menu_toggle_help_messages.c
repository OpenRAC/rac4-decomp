#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef union Setting {
    struct {
        u8 pad[4];
        u8 value, mirror;
    } bytes;
    struct {
        u8 pad[4];
        u16 value;
    } half;
} Setting;
extern Setting game_settings[];
extern s32 *hero_count_ptr;
extern s32 pause_menu_format_help_messages_row(s32 player);
/* Turns the help messages on or off in `game_settings`, keeps the two bytes of the setting equal and calls
   `pause_menu_format_help_messages_row` for every player. */
void pause_menu_toggle_help_messages(void)
{
    s32 i;
    game_settings[0].bytes.mirror = game_settings[0].half.value == 0;
    game_settings[0].bytes.value = game_settings[0].bytes.mirror;
    for (i = 0; i < *hero_count_ptr; i++)
        pause_menu_format_help_messages_row(i);
}
