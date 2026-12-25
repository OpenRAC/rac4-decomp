#include "common.h"
#include "names/game_data.h"

/* PAL donor: src/pal/game/hero/00511D30.c at 44341724. */
extern u8 *hero_list[];

/* Return the player whose first word equals id, or NULL. */
void *func_00510C58(u32 id) {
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
