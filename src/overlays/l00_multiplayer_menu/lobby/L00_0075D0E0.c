/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x264];
    s32 f264;
};

/* Returns the team limit for the game mode at +0x264: 2 for mode 0, 10 for modes 2 to 4, and 4
   otherwise (probably the number of team choices). */
s32 func_L00_0075D0E0(Type1 *page) {
    s32 mode;
    s32 limit;

    mode = page->f264;
    if (mode == 0) {
        limit = 2;
    } else {
        limit = ((u32) (mode - 2) <= 2U) ? 0xA : 4;
    }
    return limit;
}
