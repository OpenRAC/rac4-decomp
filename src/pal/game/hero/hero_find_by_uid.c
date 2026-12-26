#include "pal/player_slots.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* Return the player whose first word equals id, or NULL. */
void *hero_find_by_uid(u32 id) {
    s32 index;
    u8 *player;

    for (index = 0, player = hero_list[0]; index < PAL_PLAYER_SLOT_COUNT; player = hero_list[++index]) {
        if (player != NULL) {
            player = hero_list[index];
            if (player != NULL && *(u32 *)player == id) {
                return player;
            }
        }
    }
    return NULL;
}
