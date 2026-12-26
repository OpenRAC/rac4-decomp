#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0;
    u8 pad4[0x10];
    s32 f14;
    s32 f18;
    u8 pad1C[0x38];
} Entry;

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
    u8 pad25D0[0x850];
    f32 health;
} Hero;

extern Entry ui_player_records[];
extern s32 pending_game_state;
/* Keep the retail gp-relative load. The strong definition is in src/pal/game/ui/menus/item_select_get_item_description.c. */
s32 is_online_game __attribute__((weak)) = 0;
extern void *local_hero_get(s32 arg0);
extern s32 hero_vehicle_is_wrecked(void *object);

/* Returns whether a player may use the menu: a global state must be -2, and unless owner matches
   the record's allowed owner there must be no lock, with further checks that the hero is alive
   and not in certain states. */
s32 ui_player_can_use_menu(s32 index, s32 owner) {
    Entry *entry = &ui_player_records[index];
    Hero *hero = local_hero_get(index);
    s32 state;

    if (pending_game_state != -2) {
        return 0;
    }
    if (owner != 0 && owner == entry->f18) {
        return 1;
    }
    if (entry->f14 != 0) {
        return 0;
    }
    if (is_online_game != 1 && entry->f0 == 1 && hero != NULL) {
        if (hero->health <= 0.0f) {
            return 0;
        }
        state = hero->state;
        if (state == 0x39 || state == 0x68 || state == 0x6A || state == 0x76 || state == 0x7A ||
            state == 0x7B || state == 0x7E || state == 0x7F || state == 0x94 || state == 0x99 ||
            hero_vehicle_is_wrecked(hero) != 0) {
            return 0;
        }
    }
    return 1;
}
