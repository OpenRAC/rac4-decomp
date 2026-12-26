/* cflags: -G0 */
#include "common.h"
#include "names/game.h"

extern void ui_player_set_lock_owner(s32, s32, s32);

/* Sets the menu lock of a player to the given value with no allowed owner. */
void ui_player_set_lock(s32 player, s32 lock) {
    ui_player_set_lock_owner(player, lock, 0);
}
