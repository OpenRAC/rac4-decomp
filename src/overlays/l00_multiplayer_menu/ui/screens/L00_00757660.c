#include "common.h"

// True when +0x298 is clear or func_L00_007575D8 reports at least 2.

typedef struct Type1 {
    char _p0[0x298];
    u8 f298;
} Type1;

extern s32 func_L00_007575D8(Type1 *arg0);

/* Returns 1 when the flag at +0x298 is clear or func_L00_007575D8 reports at least 2. */
s32 func_L00_00757660(Type1 *page) {
    s32 can_start = 0;

    if (page->f298 == 0 || func_L00_007575D8(page) >= 2) {
        can_start = 1;
    }
    return can_start;
}
