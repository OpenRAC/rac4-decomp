/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 2/48 (1 words differ).
 * First differing word at +0x20.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_0047C950 nonmatching/pal/game/func_0047C950.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad[0x2C];
    s32 value;
} Info;
typedef struct {
    u8 pad[0x34];
    u16 flags;
    u8 rest[0x76];
    Info *info;
} Object;

s32 func_0047C950(Object *obj) {
    if (!obj || !obj->info) {
    empty:
        return 0;
    }
    if (!(obj->flags & 32))
        goto empty;
    return obj->info->value;
}
