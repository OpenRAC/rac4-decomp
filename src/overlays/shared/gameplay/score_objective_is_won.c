#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 score_objective_is_over(void *arg0);
extern s32 game_difficulty;

// Return 1 when `score_objective_is_over` passes and the entry's +0x88 word is not below the table word at +0x74 of the indexed slot.
s32 score_objective_is_won(void *arg0) {
    u8 *temp_a2;

    if (score_objective_is_over(arg0) != 0) {
        temp_a2 = *(u8 **)((u8 *)arg0 + 0xAC);
        if (!(*(s32 *)(temp_a2 + 0x88) < *(s32 *)(temp_a2 + (game_difficulty << 2) + 0x74))) {
            return 1;
        }
    }
    return 0;
}
