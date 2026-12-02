/* cflags: -O2 -G0 -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 6/72 (2 words differ). The global address setup and index initialization trade places in all 16 PAL
 * bodies. The compiler moves the high half out of the first branch delay slot.
 * Main 004EE7E0 ends at 004EE828 exclusive and frontbin starts at 004EE0E0. The independent frontbin function
 * at numeric address 004EE7E0 is outside this family. The 14 overlays begin 0x18 before their locations in
 * the func_004EE7F8 row. The position-based audit compares the wrong high word in all placements. The actual
 * retail data address was decoded from +0x04 and +0x1C and is 00327A60 in main, 003277E0 in frontbin. Main
 * body fingerprint a5c144c8bf0ecade.
 * Tests the four object pointers at +0xB8 of the menu state. The local type projects just the field under
 * study. Reconcile it with the existing menu-state declaration before integration.
 * Compare the full 72-byte extents with tools/check_func.py disc_bytes and verdict.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_004EE7E0
 * nonmatching/pal/game/func_004EE7E0.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 72 / disc 16. */
#include "common.h"

typedef struct Type1 Type1;
typedef struct { u8 pad00[0xB8]; Type1 *entries[4]; } Type2;
extern Type2 D_00327A60;

s32 func_004EE7E0(Type1 *object)
{
    Type2 *state = &D_00327A60;
    Type1 *const *entry;
    s32 index = 0;

    if (object == 0) {
        return 0;
    }
    entry = state->entries;
    for (; index < 4; index++, entry++) {
        if (*entry == object) {
            return 1;
        }
    }
    return 0;
}
