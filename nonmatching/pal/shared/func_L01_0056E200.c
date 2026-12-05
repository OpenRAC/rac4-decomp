/* PAL SCES_532.85 near miss.
 * SIZE ours 152 / disc 156 at all 12 PAL placements, with no relocations.
 * Register scheduling and the early return layout differ. The draft keeps the
 * EE's modulo-32 shift counts explicit, including a range that ends at bit 32.
 * The unsuffixed C symbol is a different routine mapped at PAL 00570DE0.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0056E200__pal
 * nonmatching/pal/shared/func_L01_0056E200.c --diff.
 */
#include "common.h"

typedef struct {
    u8 pad00[0x50];
    s16 id;
    u8 width;
    u8 start;
    s32 value;
} SlotView;

typedef struct {
    u8 pad00[0x174];
    u32 required;
    u32 completed;
} State;

/* Check the completion mask for a slot whose required bits are set. */
s32 func_L01_0056E200__pal(const State *state, s32 index)
{
    const SlotView *slot;
    u32 mask;

    if (state == NULL || index < 0 || index >= 8)
        return 1;

    slot = (const SlotView *)((const u8 *)state + index * 0x24);
    if (slot->value != -1) {
        mask = 1U << (slot->start & 31);
    } else {
        u32 start;
        if (slot->id == -1)
            return 1;
        start = slot->start;
        mask = (1U << ((start + slot->width) & 31)) - (1U << (start & 31));
    }

    if ((state->required & mask) == mask)
        return (state->completed & mask) == mask;
    return 1;
}
