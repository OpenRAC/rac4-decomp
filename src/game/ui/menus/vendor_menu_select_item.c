#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 kind, other, count;
} Data;
typedef struct {
    s32 a, b;
    Data *data;
    char tail[12];
} Item;
typedef struct {
    char pad[0x34];
    Item *items;
    char gap[0x18];
    s32 count, index;
} List;
extern List vendor_menu_list;
extern s32 shop_item_is_unlocked(Data *), gui_context_current(void);
extern const char *text_get(s32);
extern void vendor_menu_buy_confirmed(s32), ui_play_sound(s32), ui_message_box_open(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
/* Handles confirm on the selected shop item: buys it at once when the count is 0 or less or the
   kind is 1, asks first otherwise, and plays sound 4 if `shop_item_is_unlocked` refuses. */
void vendor_menu_select_item(void)
{
    if (vendor_menu_list.count) {
        Data *data = selected(&vendor_menu_list)->data;
        if (shop_item_is_unlocked(data)) {
            if (data->count <= 0 || data->kind == 1)
                vendor_menu_buy_confirmed(1);
            else {
                s32 context = gui_context_current();
                ui_message_box_open(context, text_get(0x8D0), vendor_menu_buy_confirmed, 3, 0, 0, 0, -1.0f);
            }
        } else
            ui_play_sound(4);
    }
}
