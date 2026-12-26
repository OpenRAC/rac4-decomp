#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Item {
    s32 kind;
    s32 id;
    s32 cost;
    s32 unknownC;
    s32 unknown10;
    s32 label;
} Item;
typedef struct Shop {
    u8 pad00[4];
    u32 dirty;
    u8 pad08[0x1398];
    s32 mode;
    u8 pad13A4[0x14];
    s32 selected;
    u8 changed;
    u8 rebuild;
} Shop;
typedef struct List {
    u8 pad00[0x34];
    u32 rows;
    u8 pad38[0x18];
    s32 count;
    s32 selected;
} List;
extern List skin_menu_list;
extern Shop D_00321B98;
extern u8 skin_menu_current_skin_id[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 skin_menu_skin_is_unlocked(s32 id);
extern s32 vendor_buy_item(Item *item, s32 player, s32 mode);
extern void ui_play_sound(s32 sound);

/* When accepted, buys or selects the highlighted skin entry, marks the screen dirty and plays a
   sound that says whether the selection changed. */
void skin_menu_buy(s32 accepted)
{
    u32 row;
    s32 index;
    Item *item;
    Shop *shop;
    s32 *current_id;

    if (accepted == 0)
        return;
    index = skin_menu_list.selected;
    if (index < 0)
        row = 0;
    else
        row = skin_menu_list.rows + (u32)index * 24u;
    item = *(Item **)(row + 8);
    if (skin_menu_skin_is_unlocked(item->id) == 0) {
        D_00321B98.rebuild = 1;
        D_00321B98.changed = 1;
    }
    shop = &D_00321B98;
    vendor_buy_item(item, 0, shop->mode);
    shop->dirty |= 5;
    if (is_online_game != 0)
        goto alternate;
    if (D_0021EE58 != 1)
        goto alternate;
    if (shop->mode == 1) {
        current_id = &shop->selected;
        goto selectedTarget;
    }
alternate:
    current_id = (s32 *)skin_menu_current_skin_id;
selectedTarget:
    if (item->id != *current_id) {
        *current_id = item->id;
        if (item->cost > 0)
            ui_play_sound(0x21);
        else
            ui_play_sound(0x16);
    } else {
        ui_play_sound(4);
    }
}
