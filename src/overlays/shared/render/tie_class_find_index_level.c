#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern s32 tie_class_count;
extern s16 tie_class_ids[];
/* Returns the index of `class_id` in the first `tie_class_count` entries of `tie_class_ids`, or 0xFF when it
   is not there. */
s32 tie_class_find_index_level(s16 class_id) {
    u8 i;
    for (i = 0; i < tie_class_count; i++) {
        if (tie_class_ids[i] == class_id) {
            return i;
        }
    }
    return 0xFF;
}
