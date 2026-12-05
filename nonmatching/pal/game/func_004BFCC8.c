/* Not matching yet. SIZE ours 128 / disc 136.
 * Reproduce with
 * python tools/check_func.py --version pal func_004BFCC8 nonmatching/pal/game/func_004BFCC8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad[8];
    u8 flags;
    u8 tail[3];
} PalProgressRecord;

extern PalProgressRecord D_001F8878[];

// Choose an initial slot from the selector and override it with the last flagged slot.
s32 func_004BFCC8(s32 selector)
{
    s32 result = 1;
    s32 i;
    PalProgressRecord *row;

    switch (selector) {
    case 0: result = 1; break;
    case 1: result = 2; break;
    case 2: result = 3; break;
    case 3: result = 4; break;
    case 4: result = 5; break;
    default: break;
    }
    row = D_001F8878;
    for (i = 0; i < 7; ++i) {
        s32 unlocked = (row->flags >> 1) & 1;
        if (unlocked)
            result = i;
        ++row;
    }
    return result;
}
