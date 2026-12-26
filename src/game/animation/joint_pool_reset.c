/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 joint_pool_base_short;
extern s32 joint_pool_next_short;
extern s32 joint_pool_free_count_short;
extern s32 joint_pool_entry_count_short;
extern s32 D_221468;
extern s32 D_22146C;

s32 D_221460 = 0;

/* Empties the pool of joint matrix blocks. */
void joint_pool_reset(void) {
    joint_pool_next_short = joint_pool_base_short;
    joint_pool_free_count_short = 0x3094;
    D_22146C = 0x7FFFFFFF;
    joint_pool_entry_count_short = 0;
    D_221468 = 0;
    D_221460 = 0;
}
