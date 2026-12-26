/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -mno-split-addresses */
/* C adapted from rac3-decomp func_L40_005416F0 (commit cd0e7c20fd8a). */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 local_target_uid[];
extern s32 D_00223750;

/* Returns 1 when the second word of the pair is the UID this console follows, or is -1 while
   that UID is the local one. */
s32 uid_matches_local_target(s32 *pair) {
    s32 result = 0;
    s32 target_uid = local_target_uid[0];
    if (target_uid != -1) {
        s32 uid = pair[1];
        if (uid == target_uid || (uid == -1 && D_00223750 == target_uid)) {
            result = 1;
        }
    }
    return result;
}
