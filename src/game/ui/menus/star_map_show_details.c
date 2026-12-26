#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 star_map_menus[];

s32 gui_context_current(void);
void star_map_show_planet_info(s32 arg0);
void destination_info_panel_update(s32 arg0);

/* Shows the info panel of the selected entry (planet or cup) and clears redraw flag 4. */
void star_map_show_details(void)
{
    s32 menu;
    s32 list;
    s32 selected;
    s32 entry;
    s32 item;
    s32 type;

    menu = (s32)(star_map_menus + gui_context_current() * 0x258);
    list = menu + 0x1EC;
    if (*(s32 *)(list + 0x50) > 0) {
        selected = *(s32 *)(list + 0x54);
        if (selected < 0) {
            entry = 0;
        } else {
            entry = *(s32 *)(list + 0x34) + selected * 0x18;
        }
        item = *(s32 *)(entry + 8);
        type = *(s32 *)(item + 8);
        if (type == 0) {
            star_map_show_planet_info(item);
        } else if (type == 1) {
            destination_info_panel_update(item);
        }
    }
    *(s32 *)(menu + 4) &= -5;
}
