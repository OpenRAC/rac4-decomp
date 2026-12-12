/* cflags: @ee29 -O2 -G0 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. SIZE ours 52 / disc 44. BYTES 8/52 including the unmatched tail.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_006F22C8 nonmatching/pal/shared/func_L00_006F22C8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x1A0];
    u32 mask;
} SlotSource;

typedef struct {
    u8 pad00[0x22F8];
    u8 active;
    u8 pad22F9[7];
    u32 mask;
} SlotView;

typedef struct {
    u8 pad00[0x2F00];
    SlotSource *source;
} SlotOwner;

void func_L00_006F22C8(SlotOwner *owner, s32 index) {
    SlotView *slot = (SlotView *)((u8 *)owner + index * 0x50);
    SlotSource *source = owner->source;
    u32 mask = slot->mask;

    if (source->mask & mask) {
        slot->active = 1;
    } else {
        slot->active = 0;
    }
}
