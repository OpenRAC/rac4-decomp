/* PAL SCES_532.85 near miss.
 * Stock checker verdict is SIZE ours 100 / disc 104.
 *
 * The output stores precede the fresh index read, including when both outputs
 * refer to the same word. Retail uses a separate copy of the sequence entry
 * address before the second load, and the address calculation still differs.
 * The layout has 64 entries. This draft assumes a valid table count and that
 * both signed position additions fit in 32 bits. Retail uses word addition.
 *
 * Both positional address pairs, D_00235A40 and D_00235DD8, pass in main.
 * The 15 other copies have distinct or program-specific placements that are
 * missing from the data map. The positional audit reports 30 mismatches and
 * 0 unresolved references. The adjacent tracked callers corroborate the field
 * offsets. Their global views need to be reconciled before integration.
 *
 * Reproduce from the clone root with:
 * python3 tools/check_func.py --version pal func_00447028 \
 *   nonmatching/pal/game/func_00447028.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x22];
    s16 f22;
    s16 f24;
} SequenceState;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0C[0x40];
} SequenceEntry;

typedef struct {
    SequenceEntry entries[64];
    s32 count;
} SequenceTable;

extern SequenceState D_00235A40;
extern SequenceTable D_00235DD8;

/* Return whether the adjusted position is within the current sequence entry. */
s32 func_00447028(s32 offset, s32 *entryIndex, s32 *position)
{
    s32 adjusted;
    s32 index;

    *entryIndex = D_00235A40.f22;
    adjusted = D_00235A40.f24 + offset;
    *position = adjusted;
    index = *entryIndex;
    if (index >= 0 && index < D_00235DD8.count) {
        SequenceEntry *entry = &D_00235DD8.entries[index];
        return entry->f08 >= entry->f04 + adjusted;
    }
    return 0;
}
