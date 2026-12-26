#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern u8 arena_menus_short[];

static inline s32 get_count(u8 *p) {
    return *(s32 *)(p + 0x50);
}

static inline u8 *get_entry(u8 *p, s32 i) {
    if (i < 0) {
        i = *(s32 *)(p + 0x54);
        if (i < 0) {
            return 0;
        }
    }
    return *(u8 **)(p + 0x34) + i * 0x18;
}

// Return the index of the first entry of the current slot's list whose record is not kind 1 and has byte +1 clear, or -1.
s32 arena_menu_find_unfinished_entry(void) {
    s32 found;
    u8 *menu;
    s32 i;
    u8 *item;

    menu = (u8 *)(gui_context_current() * 0x534 + (s32)arena_menus_short);
    found = -1;
    for (i = 0; i < get_count(menu + 0x4C8); i++) {
        if (found == -1) {
            item = *(u8 **)(get_entry(menu + 0x4C8, i) + 8);
            if (*(s32 *)(item + 8) != 1 && item[1] == 0) {
                found = i;
            }
        }
    }
    return found;
}
