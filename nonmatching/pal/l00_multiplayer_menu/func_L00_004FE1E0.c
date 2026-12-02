/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. BYTES 2/76 (2 words differ). The two masks are scheduled in the opposite order. The still-open row is an independent callback; the next word is alignment. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_004FE1E0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_004FE1E0.c --diff. */
#include "common.h"

typedef struct {
    u8 pad00[8];
    s64 f8;
} KeyRecord;

// Writes the three key bytes, or reports that an entry is three bytes long.
s32 func_L00_004FE1E0(KeyRecord *record, u8 *out) {
    s64 key;

    if (out != NULL) {
        key = record->f8;
        if ((key & ((s64)0xFF00 << 16)) != 0x02000000) {
            return 0;
        }
        out[2] = (u8)key;
        out[1] = (u8)(key >> 8);
        out[0] = (u8)(key >> 16);
    }
    return 3;
}
