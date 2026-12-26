#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void pooled_moby_activate(void);
extern void pooled_moby_is_active(void);
void *pooled_moby_callbacks[2] = {(void *)pooled_moby_activate, (void *)pooled_moby_is_active};

/* Class query: for selector 11 writes 16 to the out word and returns the table of the two
   callbacks of this class; returns 0 for any other selector. */
s32 pooled_moby_get_callbacks(s32 unused, s32 selector, u32 *out) {
    if (selector == 11) {
        *out = 16;
        return (u32)pooled_moby_callbacks;
    }
    return 0;
}
