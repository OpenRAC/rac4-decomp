#include "common.h"
#include "names/levels.h"

// True when the pvar's +0x88 equals 1.

typedef struct Type2 {
    char _p0[0x88];
    u8 close_requested;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
} Type1;

/* Returns true when the arm has been asked to close. */
s32 jointed_arm_is_close_requested(Type1 *moby) {
    return moby->pvars->close_requested == 1;
}
