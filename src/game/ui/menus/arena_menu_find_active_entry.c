#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 current_challenge_index;
extern u8 arena_menus_short[];

static inline u8 *get_entry(u8 *p, s32 i) {
    if (i < 0) {
        i = *(s32 *)(p + 0x54);
        if (i < 0) {
            return 0;
        }
    }
    return *(u8 **)(p + 0x34) + i * 0x18;
}

/* Returns the index of the list entry that matches the active challenge (`current_challenge_index`) and is not
   a separator, or -1. */
s32 arena_menu_find_active_entry(void) {
    s32 found;
    s32 searching;
    u8 *menu;
    u8 *list;
    s32 i;
    u8 *e;
    s32 active;

    menu = (u8 *)(gui_context_current() * 0x534 + (s32)arena_menus_short);
    found = -1;
    searching = 1;
    active = current_challenge_index;
    if (active != -1) {
        list = menu + 0x4C8;
        for (i = 0; i < *(s32 *)(list + 0x50); i++) {
            if (searching) {
                e = *(u8 **)(get_entry(menu + 0x4C8, i) + 8);
                if (*(s32 *)(e + 8) != 1 && *(s32 *)(e + 4) == active) {
                    found = i;
                    searching = 0;
                }
            }
        }
    }
    return found;
}
