#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern u32 *display_list_cursor;
extern void *active_display_settings;
extern s32 sce_gs_put_draw_env(const void *packet);
/* Sends the current drawing environment: appends it to the display list when one is being built,
   otherwise sends it at once. */
void gfx_put_draw_env(void)
{
    if (display_list_cursor != NULL) {
        display_list_cursor[0] = 0x30000009;
        display_list_cursor[1] = ((u32)active_display_settings + 0x30) & 0x0FFFFFFF;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0x50000009;
        display_list_cursor += 4;
    } else {
        sce_gs_put_draw_env((void *)((u32)active_display_settings + 0x30));
    }
}
