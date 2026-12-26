#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 moby_pooled_group_first;

/* 0 for id 0xFF, else whether id is at least `moby_pooled_group_first`. */
s32 moby_group_is_pooled(s32 i) {
    if (i == 0xFF) {
        return 0;
    }
    return i >= moby_pooled_group_first;
}
