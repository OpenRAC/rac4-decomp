#include "common.h"

/* PAL donor: src/pal/game/00511D30.c at 44341724. */
extern u8 *D_003367B8[];

/* Return the player whose first word equals id, or NULL. */
void *func_00510C58(u32 id) {
    s32 index;
    u8 *player;

    for (index = 0, player = D_003367B8[0]; index < 10; player = D_003367B8[++index]) {
        if (player != NULL) {
            player = D_003367B8[index];
            if (player != NULL && *(u32 *)player == id) {
                return player;
            }
        }
    }
    return NULL;
}
