#include "common.h"
#include "object_record_lookup.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 player_moby_lists[][4];
extern s32 is_online_game;


/* Clears the word at +0x98 of every moby in a 10 by 4 table, then calls a hook of the class
   record for 0x263B in mode 0 or 0x265B in mode 1. */
void player_mobys_clear_collision(void)
{
    s32 i;
    s32 j;
    s32 moby;
    s32 *record;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            moby = player_moby_lists[i][j];
            if (moby != 0) {
                *(s32 *)(moby + 0x98) = 0;
            }
        }
    }
    if (is_online_game == 0) {
        record = class_vtable_get(0x263B, 0, 0xC);
        if (record != 0 && record[1] != 0) {
            ((void (*)(void))record[1])();
        }
    }
    if (is_online_game == 1) {
        record = class_vtable_get(0x265B, 0, 0x14);
        if (record != 0 && record[4] != 0) {
            ((void (*)(s32))record[4])(-1);
        }
    }
}
