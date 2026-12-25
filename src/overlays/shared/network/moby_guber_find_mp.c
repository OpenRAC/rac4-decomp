#include "common.h"
#include "names/levels.h"

extern s32 func_L00_006AA100(s32);

/* Returns the guber looked up from the word at offset 0x90 of the moby, or 0 for a null moby. */
s32 moby_guber_find_mp(u8 *moby) {
    if (moby != NULL) {
        return func_L00_006AA100(*(s32 *)(moby + 0x90));
    }
    return 0;
}
