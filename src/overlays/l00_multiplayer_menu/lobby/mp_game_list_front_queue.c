/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct GameList GameList;
struct GameList {
    char _p0[0x1C];
    s32 front_index;
};

/* Returns the front queue of the game list, or NULL when there is none. */
void *mp_game_list_front_queue(GameList *list) {
    s32 front_index;
    void *queue;

    front_index = list->front_index;
    queue = NULL;
    if (front_index >= 0) {
        queue = (u8 *)list + ((front_index * 0xC) + 0x30);
    }
    return queue;
}
