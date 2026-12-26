#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 mode, flags;
    char pad[0x1304];
    char context[0x6C];
} State;
extern State vendor_menu;
extern void vendor_menu_handle_input(void), vendor_menu_rebuild_list(void), vendor_menu_refresh_preview(void), vendor_menu_update_bolt_counter(void);
extern void gui_id_base_clear(void *);
extern s32 ui_list_update(void *);
/* Per-frame update of the shop screen: advances the mode word at +0, then runs the list refresh,
   preview refresh and bolt counter as flagged. */
void vendor_menu_update(void *descriptor)
{
    switch (vendor_menu.mode) {
    case 0:
        vendor_menu.mode = 2;
        break;
    case 2:
        vendor_menu_handle_input();
        break;
    case 1:
        gui_id_base_clear(descriptor);
        break;
    }
    if (vendor_menu.flags & 1)
        vendor_menu_rebuild_list();
    ui_list_update(vendor_menu.context);
    if (vendor_menu.flags & 2)
        vendor_menu_refresh_preview();
    if (vendor_menu.flags & 4)
        vendor_menu_update_bolt_counter();
}
