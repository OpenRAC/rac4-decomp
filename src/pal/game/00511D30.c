#include "pal/player_slots.h"

/* Return the player whose first word equals id, or NULL. */
void *func_00511D30(u32 id) {
    s32 index;
    u8 *player;

    for (index = 0, player = D_003367B8[0]; index < PAL_PLAYER_SLOT_COUNT; player = D_003367B8[++index]) {
        if (player != NULL) {
            player = D_003367B8[index];
            if (player != NULL && *(u32 *)player == id) {
                return player;
            }
        }
    }
    return NULL;
}
