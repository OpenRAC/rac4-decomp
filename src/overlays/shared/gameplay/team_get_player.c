#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x104];
    u8 team[10];
} MatchPlayers;

extern MatchPlayers *match_setup;
extern void *hero_by_player[];

/* Return the index-th active entry in `hero_by_player` whose byte at `match_setup`->f104[i] equals team. */
void *team_get_player(s32 team, s32 index) {
    s32 i;
    void *player;

    if (match_setup == NULL) {
        return NULL;
    }
    player = hero_by_player[0];
    i = 0;
    do {
        if (player != NULL && match_setup->team[i] == team) {
            if (index == 0) {
                return hero_by_player[i];
            }
            index--;
        }
        i++;
        player = hero_by_player[i];
    } while (i < 10);
    return NULL;
}
