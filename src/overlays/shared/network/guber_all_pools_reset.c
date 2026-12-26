#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 D_0022339C;

void guber_pool_reset_kind_2();                             /* extern */
void guber_pool_reset_kind_3();                             /* extern */
void guber_pool_reset_kind_4();                             /* extern */
void guber_pool_reset_kind_5();                             /* extern */
void guber_pool_reset_kind_6();                             /* extern */
void guber_proxy_pools_reset();                              /* extern */
extern s32 guber_local_creator_id;

/* Resets `guber_local_creator_id` and D_0022339C to -1, then calls six setup routines, five of them with the
   ids 2 to 6. */
void guber_all_pools_reset(void) {
    guber_local_creator_id = -1;
    D_0022339C = -1;
    guber_proxy_pools_reset();
    guber_pool_reset_kind_2(2);
    guber_pool_reset_kind_3(3);
    guber_pool_reset_kind_4(4);
    guber_pool_reset_kind_5(5);
    guber_pool_reset_kind_6(6);
}
