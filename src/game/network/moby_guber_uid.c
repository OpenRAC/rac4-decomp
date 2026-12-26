#include "common.h"
#include "names/game.h"

extern s32 moby_get_guber(s32);

/* The word `moby_get_guber` returns a pointer to, or 0xFFFFFFFF when it returns null. */
u32 moby_guber_uid(s32 arg0) {
    u32 *p = (u32 *)moby_get_guber(arg0);
    if (p != 0) {
        return *p;
    }
    return 0xFFFFFFFF;
}
