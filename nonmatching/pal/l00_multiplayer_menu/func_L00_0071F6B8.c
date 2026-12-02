/* cflags: -fno-strength-reduce */
/* Not matching yet. SIZE ours 152 / disc 148.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_0071F6B8 nonmatching/pal/l00_multiplayer_menu/func_L00_0071F6B8.c --diff
 */
#include "common.h"

/* Walks a ring of entries backward from arg1 and returns the first slot whose +4 field is at least 4. */
s32 func_L00_0071F6B8(void *arg0, s32 arg1) {
    s32 idx;
    s32 count;
    s32 i;
    s32 slot;
    void **base;
    void *entry;
    s32 result;

    idx = arg1;
    result = -1;
    if (idx == -1) {
        idx = *(s32 *)((u8 *)arg0 + 0x230);
    }
    count = *(s32 *)((u8 *)arg0 + 0xAC);
    if (idx == -1) {
        idx = 0;
    }
    i = 0;
    if (count <= 0) {
        return result;
    }
    base = (void **)((u8 *)arg0 + 0xB0);
    slot = (idx - 1 + count) % count;
    entry = base[slot];
    while (*(s32 *)((u8 *)entry + 4) < 4) {
        i++;
        if (i >= count) {
            return result;
        }
        slot = (idx - 1 - i + count) % count;
        entry = base[slot];
    }
    return slot;
}
