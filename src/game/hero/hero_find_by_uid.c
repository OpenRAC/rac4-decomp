#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* PAL donor: src/pal/game/hero/hero_find_by_uid.c at 44341724. */
extern u8 *hero_list[];

/* Return the player whose first word equals id, or NULL. */
void *hero_find_by_uid(u32 id) {
    s32 index;
    u8 *player;

    for (index = 0, player = hero_list[0]; index < 10; player = hero_list[++index]) {
        if (player != NULL) {
            player = hero_list[index];
            if (player != NULL && *(u32 *)player == id) {
                return player;
            }
        }
    }
    return NULL;
}
