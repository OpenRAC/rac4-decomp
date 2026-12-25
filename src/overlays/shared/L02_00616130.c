#include "common.h"
/* Returns the word at +0xE0 of the object's pvars, or 0 when the object or its pvars is missing. */
s32 func_L02_00616130(void *moby) {
    void *pvars;

    if ((moby == NULL) || (pvars = (*(void **)((u8 *)(moby) + 0xAC)), (pvars == NULL))) {
        return 0;
    }
    return (*(s32 *)((u8 *)(pvars) + 0xE0));
}
