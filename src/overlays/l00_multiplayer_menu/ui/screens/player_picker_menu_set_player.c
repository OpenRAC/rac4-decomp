#include "common.h"
#include "names/levels.h"

/* Stores a player id at +0x264 of the screen. The name argument is not used. */
void player_picker_menu_set_player(void *menu, s32 player_id, const char *unused) {
    *(s32 *)((u8 *)menu + 612) = player_id;
}
