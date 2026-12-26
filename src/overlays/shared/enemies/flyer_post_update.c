#include "common.h"
#include "names/levels.h"

typedef struct FlyerPostMoby FlyerPostMoby;
struct FlyerPostMoby {
    char _p0[0x20];
    u8 state;
};

s32 func_005AF4B8(void);

/* Calls func_005AF4B8 unless the object is in state 13, 14 or 15; always returns 0. */
s32 flyer_post_update(FlyerPostMoby *moby) {
    if ((u32)(moby->state - 0xD) < 3U) {
        return 0;
    }
    func_005AF4B8();
    return 0;
}
