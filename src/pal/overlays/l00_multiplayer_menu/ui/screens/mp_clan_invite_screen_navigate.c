#include "pal/multiplayer_menu_items.h"
#include "names/pal/levels.h"

typedef struct {
    PalMenuItemMethods base;
    /* Slot +0x24 returns the prior state in the PAL list tables. */
    s32 (*mode)(PalMenuItem *, s32, s32);
} ModeMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x268 - 0x244];
    s32 sent_count;
    s32 ids[64];
    u8 pad36C[8];
    s32 choices[64];
} Menu;

extern s32 mp_menu_play_sound(s32 cue);

static inline void setListMode(PalMenuItem *item, s32 mode)
{
    ((ModeMethods *)item->f58)->mode(item, mode, 0);
}

static inline PalMenuItem **menuSlot(PalMenuItem **items, s32 index)
{
    return &items[index];
}

/* Wraps the selection at the ends of the two lists and moves the focus between them with left
   and right. Returns 1 when it handles the input. */
s32 mp_clan_invite_screen_navigate(Menu *screen, s32 input)
{
    PalMultiplayerMenu *menu = &screen->menu;
    PalMenuItem **items;
    PalMenuItem **slot;
    PalMenuItem *item;
    PalMenuListMethods *methods;
    s32 current, index, count;

    if ((u32)menu->f230 - 4U >= 2U)
        return 0;

    if (input == 1) {
        items = menu->fB0;
        item = *menuSlot(items, menu->f230);
        if (palMenuListMethods(item)->getValue(item) <= 0) {
            mp_menu_play_sound(5);
            slot = menuSlot(items, menu->f230);
            item = *slot;
            methods = palMenuListMethods(item);
            count = methods->getCount(item);
            /* Keep the methods but reload the item after getCount. */
            methods->setValue(*slot, count - 1);
            return 1;
        }
    }

    if (input == 2) {
        items = menu->fB0;
        current = menu->f230;
        item = *menuSlot(items, current);
        index = palMenuListMethods(item)->getValue(item);
        item = *menuSlot(items, menu->f230);
        count = palMenuListMethods(item)->getCount(item);
        if (index == count - 1) {
            mp_menu_play_sound(5);
            current = menu->f230;
            item = *menuSlot(items, current);
            palMenuListMethods(item)->setValue(item, 0);
            return 1;
        }
    }

    if (menu->f230 == 5) {
        if (screen->sent_count > 0) {
            if (input == 3) {
                mp_menu_play_sound(174);
                setListMode(menu->fB0[4], 4);
                mp_screen_set_selection(menu, 4, 0);
                return 1;
            }
            setListMode(menu->fB0[4], 2);
        }
    } else if (menu->f230 == 4) {
        if (input == 4) {
            mp_menu_play_sound(174);
            setListMode(menu->fB0[5], 4);
            mp_screen_set_selection(menu, 5, 0);
            return 1;
        }
        setListMode(menu->fB0[5], 2);
    }
    return 0;
}
