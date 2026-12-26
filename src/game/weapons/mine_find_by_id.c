#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    short indices[64];
} List;
extern List mine_lists[];
extern char *moby_array;
/* Returns the moby in list a of `mine_lists` whose private data holds the id mine_id at 0xC2, or 0. */
void *mine_find_by_id(int player_index, int mine_id)
{
    int i;
    for (i = 1; i <= mine_lists[player_index].indices[0]; i++) {
        char *moby = moby_array + mine_lists[player_index].indices[i] * 256;
        char *vars = *(char **)(moby + 0xAC);
        if (vars && *(short *)(vars + 0xC2) == mine_id)
            return moby;
    }
    return 0;
}
