/* cflags: -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))

#include "pal/l05_0038D700.h"

/* Restores the collision (moby +0x98, from its class) of every moby in the 64-entry list. */
void collision_toggle_list_restore(void) {
    s32 i;
    void **slot;
    void *moby;

    i = 0x3F;
    slot = &collision_toggle_mobys[0];
    do {
        moby = *slot;
        i -= 1;
        slot += 1;
        if (moby != NULL) {
            M2C_FIELD(moby, s32 *, 0x98) = (s32) M2C_FIELD(M2C_FIELD(moby, void **, 0x24), s32 *, 0x10);
        }
    } while (i >= 0);
}
