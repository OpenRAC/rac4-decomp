/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xBC];
    s32 fBC;
};

s32 func_L00_005DEBD0(s16, s32, s32);
s32 func_L00_005E8130(void *);

/* Returns 1 when the moby is not null, its class passes a test with the values 6 and 0xD0, and a
   second check on the moby succeeds; otherwise 0. */
s32 func_L01_003F1750(Type1 *moby) {
    if ((moby != NULL) && (func_L00_005DEBD0(moby->fBC, 6, 0xD0) != 0)) {
        return func_L00_005E8130(moby) != 0;
    }
    return 0;
}
