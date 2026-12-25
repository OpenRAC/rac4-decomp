/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Guber {
    u32 f0;
    s32 f4;
    u8 pad8[0x24];
    u8 f2C;
} Guber;

extern Guber *func_005112C8(u8 *);
extern s32 uid_matches_local_target(Guber *);
extern s32 D_002204A0[];
extern s32 D_002204A8[];
extern s32 D_00223754;

/* Tells whether this machine owns the object: a claimed type 6 record by its owner, any other by the general test. */
s64 func_L41_0061C668(u8 *moby) {
    Guber *guber = func_005112C8(moby);
    Guber *other;
    s64 result;
    s32 owned;

    if (guber != 0 && ((guber->f0 & D_002204A8[0]) >> D_002204A0[0]) == 6 && guber->f2C != 0) {
        return guber->f4 == D_00223754;
    }
    other = func_005112C8(moby);
    result = 0;
    if (other != 0) {
        owned = uid_matches_local_target(other) != 0;
        result = owned;
    }
    return result;
}
