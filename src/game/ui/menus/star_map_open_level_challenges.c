#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
u8 D_0021F93B = 0;
s32 star_map_saved_selection = 0;
extern char star_map_menus[];
extern s32 gui_context_current(void);
extern void ui_menu_push_page(s32, s32);

/* Marks the mode active and snapshots the selected record value. */
void star_map_open_level_challenges(void)
{
    s32 i = gui_context_current();
    char *p = star_map_menus + i * 600;
    D_0021F93B = 1;
    star_map_saved_selection = *(s32 *)(p + 0x240);
    ui_menu_push_page(i, 21);
}
