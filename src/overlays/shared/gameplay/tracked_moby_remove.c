#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 tracked_moby_slot_clear(s32, s32);
extern s32 tracked_moby_ids_view[];
#define D_0039D300 (D_0039D300_[0])

/* Clears the slot that holds the id and returns 1; returns 0 when no slot of the 25 holds it. */
s32 tracked_moby_remove(s32 id) {
    s32 *id_ptr;
    s32 slot;

    id_ptr = &tracked_moby_ids;
    slot = 0;
loop_1:
    if (*id_ptr != id) {
        slot += 1;
        id_ptr += 1;
        if (slot >= 0x19) {
            return 0;
        }
        goto loop_1;
    }
    tracked_moby_slot_clear(slot, id);
    return 1;
}
