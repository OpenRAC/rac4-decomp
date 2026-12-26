/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 state;
};

/* Returns 1 when the moby's state is 1, 2 or 4. */
s32 weapon_pickup_is_active(Type1 *moby) {
    s32 result;
    u8 state;

    state = moby->state;
    result = 0;
    if (((u32) (state - 1) < 2U) || (state == 4)) {
        result = 1;
    }
    return result;
}
