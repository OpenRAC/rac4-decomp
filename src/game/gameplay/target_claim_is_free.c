#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    int target, owner_key, f8, fC;
} Entry;
extern Entry target_claims[];
/* Returns 0 if the table already holds this owner key and target pair, else 1. */
int target_claim_is_free(int owner_key, int target)
{
    int i;
    int result = 1;
    for (i = 0; i < 32; i++) {
        if (target_claims[i].owner_key == owner_key && target_claims[i].target == target) {
            result = 0;
            break;
        }
    }
    return result;
}
