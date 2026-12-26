/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xBC];
    s32 fBC;
};

s32 func_L00_005DEBD0(s16, s32, s32);
s32 moby_has_collision(void *);

/* Returns 1 for a moby that the shot prediction passes through: its class passes a test with the values 6 and 0xD0
   and a second check on it succeeds; otherwise 0. */
s32 shot_prediction_passes_moby(Type1 *moby) {
    if ((moby != NULL) && (func_L00_005DEBD0(moby->fBC, 6, 0xD0) != 0)) {
        return moby_has_collision(moby) != 0;
    }
    return 0;
}
