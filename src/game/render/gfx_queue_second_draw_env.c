#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 active_display_settings_short;
extern s32 *display_list_cursor_short;

/* Writes four words of a display-list entry at `display_list_cursor_short` and advances it by 16 bytes. */
void gfx_queue_second_draw_env(void) {
    display_list_cursor_short[0] = 0x30000009;
    display_list_cursor_short[1] = (active_display_settings_short + 0xC0) & 0x0FFFFFFF;
    display_list_cursor_short[2] = 0;
    display_list_cursor_short[3] = 0x50000009;
    display_list_cursor_short += 4;
}
