/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_001694FC[];
extern s32 D_001B26C0[];
extern s32 func_01E9D378(void *);

/* Checks global state and returns a status. */
s32 func_01EB5B88__pal(void)
{
    if (!D_001694FC[0]) {
        return 5;
    }
    return func_01E9D378(D_001B26C0) ? 0xC350 : 0;
}
