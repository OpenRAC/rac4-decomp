/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MobyView MobyView;
struct MobyView {
    char _p0[0x20];
    s32 state;
};

/* Returns 1 when the moby is null or its state is 0xFE or 0xFD, that is deleted. */
s32 moby_is_deleted(MobyView *moby) {
    s32 deleted;
    u8 state;

    deleted = 0;
    if ((moby == NULL) || (state = moby->state, (state == 0xFE)) || (state == 0xFD)) {
        deleted = 1;
    }
    return deleted;
}
