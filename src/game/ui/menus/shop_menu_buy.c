#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32 arg0);
extern s32 shop_menu_entry_is_unlocked(void *arg0);
extern s32 vendor_buy_item(s32 *arg0, s32 arg1, s32 arg2);

typedef struct {
    s32 type;
    s32 extra_id;
    s32 f8;
} ShopEntry;

typedef struct {
    u8 pad0[8];
    ShopEntry *f8;
    u8 padC[0xC];
} UiListRow;

typedef struct {
    u8 pad0[0x34];
    UiListRow *rows;
    u8 pad38[0x1C];
    s32 selected_index;
} UiList;

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad8[0x13A8];
    u8 f13B0;
    u8 f13B1;
} ShopMenu;

extern ShopMenu shop_menu_short;
extern UiList shop_menu_list_short;

s32 D_0021FBB0 = 0;
s32 D_0021FBB4 = 0;

static inline UiListRow *get_selected(UiList *list) {
    if (list->selected_index < 0) {
        return 0;
    }
    return &list->rows[list->selected_index];
}

/* When accepted, buys or selects the highlighted shop entry and plays a sound that depends on
   its type and on whether the selection of that extra changes. */
void shop_menu_buy(s32 accepted) {
    ShopEntry *entry;
    s32 selected_id;

    if (accepted == 0) {
        return;
    }
    entry = get_selected(&shop_menu_list_short)->f8;
    if (shop_menu_entry_is_unlocked(entry) == 0) {
        shop_menu_short.f13B1 = 1;
        shop_menu_short.f13B0 = 1;
    }
    vendor_buy_item((s32 *)entry, 0, 0);
    shop_menu_short.flags |= 5;
    if (entry->type == 0xA || entry->type == 0xB) {
        selected_id = (entry->type == 0xB) ? D_0021FBB4 : D_0021FBB0;
        if (selected_id != entry->extra_id) {
            if (entry->type == 0xB) {
                D_0021FBB4 = entry->extra_id;
            } else if (entry->type == 0xA) {
                D_0021FBB0 = entry->extra_id;
            }
            if (entry->f8 > 0) {
                ui_play_sound(0x21);
            } else {
                ui_play_sound(0x16);
            }
        } else {
            ui_play_sound(4);
        }
    } else if (entry->type == 8) {
        ui_play_sound(0x3A);
    } else if (entry->type == 9) {
        ui_play_sound(0x39);
    }
}
