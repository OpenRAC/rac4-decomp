/* Reference: OpenRAC/rac2-decomp @ 99f35ac2c084fc59cdf3d631f8f960a825e7a49c; func_L00_0037DD18 (src/levels/shared/L00_0037B6F0.c).
 * Independently reconstructed and checked against RAC4 PAL retail. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    void *object;
    u32 key;
    s32 timer;
    u32 unknownC;
} Entry;

extern Entry target_claims[32];

/* Claims a target for an owner key for a time, in the first free of 32 entries; does nothing
   when the table is full. */
void target_claim(u32 owner_key, void *target, s32 timer)
{
    s32 i = 0;
    Entry *entry;

    if (target_claims[0].key == 0) {
        target_claims[0].object = target;
        target_claims[0].key = owner_key;
        target_claims[0].timer = timer;
        return;
    }
next:
    i++;
    if (i >= 32) {
        return;
    }
    if (target_claims[i].key != 0) {
        goto next;
    }
    entry = &target_claims[i];
    entry->key = owner_key;
    entry->object = target;
    entry->timer = timer;
}
