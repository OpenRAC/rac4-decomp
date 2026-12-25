#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x20];
    u8 f20;
};

s32 func_005AF4B8(void);

/* Calls func_005AF4B8 unless the object is in state 13, 14 or 15; always returns 0. */
s32 func_L01_003D6CE8(Type1 *moby) {
    if ((u32)(moby->f20 - 0xD) < 3U) {
        return 0;
    }
    func_005AF4B8();
    return 0;
}
