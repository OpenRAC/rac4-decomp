#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 guber_local_creator_id;

void guber_pools_claim_unowned();                              /* extern */
extern s32 D_0022339C;

/* Stores the two values in `guber_local_creator_id` and D_0022339C and calls `guber_pools_claim_unowned`. */
void guber_set_client_indices(s32 arg0, s32 arg1) {
    guber_local_creator_id = arg0;
    D_0022339C = arg1;
    guber_pools_claim_unowned();
}
