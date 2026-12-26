/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/bots/squad_find_free_stored_moby.c, with the US names. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 in_use;
    u8 pad04[0x4C];
} StoredMoby;

extern StoredMoby squad_stored_mobys_l01[128];

/* Return the first free slot in the 128-entry pool. */
StoredMoby *squad_find_free_stored_moby(void)
{
    StoredMoby *slot = squad_stored_mobys_l01;
    StoredMoby *end = slot + 128;

    do {
        if (slot->in_use != 0) {
            ++slot;
        } else {
            return slot;
        }
    } while ((s32)slot < (s32)end);

    return NULL;
}
