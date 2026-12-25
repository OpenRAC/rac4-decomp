/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    s32 f20;
};

/* Returns 1 when the moby is null or its state is 0xFE or 0xFD, that is deleted. */
s32 func_L02_004C3930(Type1 *moby) {
    s32 deleted;
    u8 state;

    deleted = 0;
    if ((moby == NULL) || (state = moby->f20, (state == 0xFE)) || (state == 0xFD)) {
        deleted = 1;
    }
    return deleted;
}
