#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct UiPlayerRecord {
    char pad0[0x14];
    s32 menu_lock;
    s32 lock_owner;
    char pad1C[0x38];
} UiPlayerRecord;

extern UiPlayerRecord ui_player_records[];

/* Stores the menu lock value and the owner allowed to pass it in a player's UI record. */
void ui_player_set_lock_owner(s32 player, s32 lock, s32 owner) {
    UiPlayerRecord *record = ui_player_records + player;
    record->menu_lock = lock;
    record->lock_owner = owner;
}
