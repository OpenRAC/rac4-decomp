#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char p0[0x50];
    s32 item_count;
} UiList;
extern UiList shop_menu_list[];
extern s32 shop_menu[];
extern void ui_list_select_previous(UiList *);
extern void ui_list_select_next(UiList *);
extern s32 sound_play_by_index(s32, s32, s32);
extern s32 sound_update(void);

/* Changes selection, marks the dirty flag and refreshes the view. */
void shop_menu_move(s32 a)
{
    if (shop_menu_list[0].item_count >= 2) {
        if (a)
            ui_list_select_previous(shop_menu_list);
        else
            ui_list_select_next(shop_menu_list);
        shop_menu[1] |= 2;
        sound_play_by_index(0, 0, 0);
        sound_update();
    }
}
