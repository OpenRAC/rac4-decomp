/* Reference: OpenRAC/rac2-decomp @ 99f35ac2c084fc59cdf3d631f8f960a825e7a49c; func_L00_0037DD18 (src/levels/shared/L00_0037B6F0.c).
 * Independently reconstructed and checked against RAC4 PAL retail. */
#include "common.h"

typedef struct {
    void *object;
    u32 key;
    s32 timer;
    u32 unknownC;
} Entry;

extern Entry D_00328548[32];

/* Claims a target for an owner key for a time, in the first free of 32 entries; does nothing
   when the table is full. */
void func_004EA5F0(u32 owner_key, void *target, s32 timer)
{
    s32 i = 0;
    Entry *entry;

    if (D_00328548[0].key == 0) {
        D_00328548[0].object = target;
        D_00328548[0].key = owner_key;
        D_00328548[0].timer = timer;
        return;
    }
next:
    i++;
    if (i >= 32) {
        return;
    }
    if (D_00328548[i].key != 0) {
        goto next;
    }
    entry = &D_00328548[i];
    entry->key = owner_key;
    entry->object = target;
    entry->timer = timer;
}
