#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 pad0[8]; s32 flags; s32 item; u8 pad10[0x48]; s8 state[10]; u8 pad62[0x12]; } Entry;

extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 weapon_menu_slot_get_weapon(s32 i);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern s32 weapon_get_level(s32, s32);
extern Entry weapon_mod_menus[];

/* Fills the player's ten slot states from the counts owned of the selected item and marks the record changed. */
void weapon_mod_menu_fill_mod_slots(void) {
    s32 i = 0;
    s32 kind = 1;
    s32 idx = gui_context_current();
    Entry *e = &weapon_mod_menus[idx];
    u8 *q = local_hero_get(idx);
    s32 item = weapon_menu_slot_get_weapon(e->item);
    s32 count, last;

    for (; kind < 9; kind++) {
        for (count = alpha_mod_installed_count(*(s32 *)(q + 0x26E4), item, kind); count > 0; count--) {
            e->state[i] = kind;
            i++;
        }
    }
    for (;;) {
        last = weapon_get_level(*(s32 *)(q + 0x26E4), item);
        if (last >= 10) {
            last = 9;
        }
        if (i > last) {
            break;
        }
        e->state[i] = 0;
        i++;
    }
    for (; i < 10; i++) {
        e->state[i] = -1;
    }
    e->flags |= 0x10;
}
