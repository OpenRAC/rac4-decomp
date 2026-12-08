/* cflags: -O1 -G0 -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 38/160 after masking (42 bytes after resolving known addresses). The first global references and the call resolve. The second table pair is shifted; the prologue and test registers remain different. Entry[] is a local view of the word-table owner.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00712A28
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00712A28.c --diff
 */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/request_761c88.h"

typedef struct Entry {
    s32 f0;
    u8 pad4[0x28];
} Entry;

extern Entry D_003B1738[];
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
        first = D_003B1738[0].f0;
        if (first == -1) {
            result = 0;
        }
        if (result != 0) {
            s32 *selected = *(s32 **)((u8 *)D_002234A4 + 0x34); id = *selected;
            match = 0;
            if (id != -1) {
                match = id == first;
            }
            if ((u8)match != 0) {
                entry = D_003B1738;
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
