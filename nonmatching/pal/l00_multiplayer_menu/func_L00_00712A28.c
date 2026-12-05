/* cflags: -O1 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 42/160 (19 words differ). The prologue, current ID test register and table address setup differ. The
 * candidate retains the match mask and loop alignment.
 * Mode 2 searches five slots for the requested ID, clears the matching entry and calls the update routine.
 * The placement is confirmed by the L00 callback pointer at 004D78B8. The call and first reference to each
 * global pass the position-based audit. The candidate emits a second LUI for D_003B1738 at +0x54, where
 * retail reuses the LUI at +0x14 with the same low part at +0x58. Both operands independently resolve to
 * 003B1738.
 * Run python3 tools/check_func.py --version pal func_L00_00712A28
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00712A28.c --diff.
 */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/request_761c88.h"

typedef struct Entry {
    s32 f0;
    u8 pad4[0x28];
} Entry;

extern s32 D_003B1738[];
extern void func_L00_0070D1F0(void);

/* Mode 2 drops the slot whose id matches the request, then returns 2. Other modes return 1. */
s32 func_L00_00712A28(s32 mode, PalRequest761C88 *request) {
    s32 result;
    s32 first;
    s32 id;
    s32 match;
    Entry *entry;
    Entry *end;

    result = 1;
    if (mode == 2) {
        first = D_003B1738[0];
        if (first == -1) {
            result = 0;
        }
        if (result != 0) {
            id = **(s32 **)((u8 *)D_002234A4 + 0x34);
            match = 0;
            if (id != -1) {
                match = id == first;
            }
            if ((u8)match != 0) {
                entry = (Entry *)D_003B1738;
                end = entry + 5;
                while ((s32)entry < (s32)end) {
                    if (entry->f0 == request->word_08) {
                        entry->f0 = -1;
                        func_L00_0070D1F0();
                        break;
                    }
                    entry += 1;
                }
            }
        }
        result = 2;
    }
    return result;
}
