#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 mission_points_unspent(void);
extern s32 player_progress_view[];
#define D_00171B40 (D_00171B40_[0])

// Returns 0 for a null arg0, otherwise 1 when `player_progress` (or `mission_points_unspent` when arg0[0] is 0xC) is not below arg0[2].
s32 shop_item_is_unlocked(s32 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    if (arg0[0] == 0xC) {
        return mission_points_unspent() >= arg0[2];
    }
    return player_progress >= arg0[2];
}
