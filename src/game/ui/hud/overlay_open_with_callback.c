#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void game_state_request(s32, s32, s32, s32, s32);
extern s32 game_state;
extern s32 pending_game_state;
extern s32 overlay_state_short[];
extern void overlay_default_callback(void);

/* Stores two words and a callback (a default one when null) in the overlay state, and opens
   overlay 4 when the menu mode is 0 and `pending_game_state` is -2. */
void overlay_open_with_callback(s32 id, s32 param, void *callback) {
    u8 *p = (u8 *)overlay_state_short;

    *(s32 *)(p + 0x98) = id;
    *(s32 *)(p + 0x9C) = param;
    if (callback != NULL) {
        *(void **)(p + 0xA0) = callback;
    } else {
        *(void **)(p + 0xA0) = (void *)overlay_default_callback;
    }
    if (game_state == 0 && pending_game_state == -2) {
        game_state_request(4, 1, 0x10, 0, 0);
    }
}
