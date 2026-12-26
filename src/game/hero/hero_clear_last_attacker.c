#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 object_id_none;

// Clear the word at 0x2DF4, set the word at 0x2E7C to -1 and copy the global into 0x2E78.
void hero_clear_last_attacker(void *arg0) {
    s32 var_v0;

    var_v0 = object_id_none;
    *(s32 *)((char *)arg0 + 0x2DF4) = 0;
    *(s32 *)((char *)arg0 + 0x2E78) = var_v0;
    *(s32 *)((char *)arg0 + 0x2E7C) = -1;
}
