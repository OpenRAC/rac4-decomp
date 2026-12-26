/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 state;
};

/* Returns 1 when the moby's state is 3, 5 or 7. */
s32 turret_is_active(Type1 *moby) {
    s32 result;
    u8 state;

    state = moby->state;
    result = 0;
    if ((state == 5) || (state == 3) || (state == 7)) {
        result = 1;
    }
    return result;
}
