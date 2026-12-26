#include "common.h"
#include "names/levels.h"

// True when pvar+0x94 equals 1.

typedef struct Type2 {
    char _p0[0x94];
    s32 close_requested;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
} Type1;

/* Returns true when the door's request word at pvars +0x94 is 1, which asks it to close. */
s32 door_is_close_requested(Type1 *moby) {
    return moby->pvars->close_requested == 1;
}
