/* Not matching yet: BYTES 3/52 (3 words differ). Candidate and retail both contain the two returns. Registers for the mask loads and AND differ.
 * Reproduce with python tools/check_func.py --version pal func_L00_006F22C8 nonmatching/pal/shared/func_L00_006F22C8.c --diff
 */
/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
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

    if (mask & source->mask) {
        slot->active = 1;
    } else {
        slot->active = 0;
    }
}
