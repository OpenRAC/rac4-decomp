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
extern u8 vendor_menu[];
extern s32 vendor_buy_item(s32 *, s32, s32);
extern void ui_play_sound(s32);
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
/* Message box callback: when confirmed is set, buys the selected item, starts the bolt countdown and
   plays a sound that depends on the item kind. */
void vendor_menu_buy_confirmed(s32 confirmed)
{
    Data *data;
    if (!confirmed)
        return;
    data = selected(&vendor_menu_list)->data;
    vendor_buy_item((s32 *)data, -1, 0);
    vendor_menu[0x13A9] = 1;
    vendor_menu[0x13A8] = 1;
    *(s32 *)(vendor_menu + 4) |= 5;
    if (data->kind == 1)
        ui_play_sound(0x38);
    else if (data->kind == 2)
        ui_play_sound(0x3A);
    else
        ui_play_sound(0x21);
    if ((u32)(data->kind - 4) < 2)
        vendor_menu[0x13AA] = 1;
}
