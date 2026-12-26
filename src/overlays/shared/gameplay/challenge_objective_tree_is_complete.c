#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *moby_get_mission_vars(void);
extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 moby_array;

// Recursive check over the two `moby_array` entries linked from `moby_get_mission_vars`'s
// record (+4 and 0): returns 1 when the first passes; returns 0 when the
// second is set and fails; otherwise asks the callback registered for this
// object's type (table 0x11, at 0).
s32 challenge_objective_tree_is_complete(u8 *object) {
    u8 *data = (u8 *)moby_get_mission_vars();
    s32 first = *(s32 *)(data + 4);
    s32 second;
    void *callback;

    if (first != -1 && challenge_objective_tree_is_complete((u8 *)(moby_array + (first << 8))) != 0) return 1;
    second = *(s32 *)data;
    if (second != -1 && challenge_objective_tree_is_complete((u8 *)(moby_array + (second << 8))) == 0) return 0;
    callback = func_L00_005DEBD0(*(s16 *)(object + 0xBC), 0x11, 0xC);
    return callback == 0 ? 0 : ((s32 (*)(void *))*(void **)((u8 *)callback))(object);
}
