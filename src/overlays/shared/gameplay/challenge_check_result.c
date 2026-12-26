#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 challenge_objective_tree_is_complete(u8 *object);
extern s32 challenge_objective_tree_is_failed(u8 *object);
s32 challenge_result = 0;
// Return 1 and record 2 or 1 when either check passes, otherwise 0.
s32 challenge_check_result(u8 *object) {
    if (challenge_objective_tree_is_failed(object) != 0) {
        challenge_result = 2;
        return 1;
    }
    if (challenge_objective_tree_is_complete(object) != 0) {
        challenge_result = 1;
        return 1;
    }
    return 0;
}
