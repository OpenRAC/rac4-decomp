#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_difficulty;
extern s32 score_objective_is_over(void *arg0);

/* checks a state value against a table entry */
s32 score_objective_is_failed(void *arg0) {
    u8 *p;
    if (score_objective_is_over(arg0) != 0) {
        p = *(u8 **)((u8 *)arg0 + 0xAC);
        if (*(s32 *)(p + 0x88) < *(s32 *)(p + (game_difficulty << 2) + 0x74)) {
            return 1;
        }
    }
    return 0;
}
