/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MobyClassId MobyClassId;
struct MobyClassId {
    char _p0[0xBC];
    s32 class_id;
};

/* Returns 1 when the moby is null or of class 0x1099 or 0x171C. */
s32 moby_is_null_or_class_1099_171c(MobyClassId *moby) {
    s16 class_id;
    s32 result;

    result = 0;
    if ((moby == NULL) || (class_id = moby->class_id, (class_id == 0x1099)) || (class_id == 0x171C)) {
        result = 1;
    }
    return result;
}
