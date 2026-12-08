/* PAL SCES_532.85 near miss.
 * SIZE 196/204. Retail copies the table base and uses a branch-likely exit.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007156F8 nonmatching/pal/l00_multiplayer_menu/func_L00_007156F8.c --diff
 */
#include "common.h"

/* Pick a nonzero byte near the requested index and record it. */
void func_L00_007156F8(u8 *obj, s32 index) {
    s32 cur;
    s32 limit;
    u8 *base;

    if (index >= 0 && index < *(s32 *)(obj + 0x60)) {
        *(s32 *)(obj + 0x14A8) = index;
    }
    cur = *(s32 *)(obj + 0x14A8);
    base = obj + 0x1464;
    if (base[cur] != 1) {
        goto done;
    }
    if (*(s32 *)(obj + 0x14A8) <= 0) {
        goto forward;
    }
    do {
        cur = *(s32 *)(obj + 0x14A8) - 1;
        *(s32 *)(obj + 0x14A8) = cur;
        if (base[cur] == 0) {
            *(s32 *)(obj + 0x14AC) = *(s32 *)(obj + 0x14A8);
            return;
        }
    } while (*(s32 *)(obj + 0x14A8) > 0);
forward:
    limit = *(s32 *)(obj + 0x60) - 1;
    if (*(s32 *)(obj + 0x14A8) >= limit) {
        goto fail;
    }
    do {
        *(s32 *)(obj + 0x14A8) = *(s32 *)(obj + 0x14A8) + 1;
        if (base[*(s32 *)(obj + 0x14A8)] == 0) {
            *(s32 *)(obj + 0x14AC) = *(s32 *)(obj + 0x14A8);
            return;
        }
    } while (*(s32 *)(obj + 0x14A8) < limit);
fail:
    *(s32 *)(obj + 0x14A8) = -1;
done:
    *(s32 *)(obj + 0x14AC) = *(s32 *)(obj + 0x14A8);
}

/* December 8 PAL follow-up.
 * SIZE ours 196 / disc 204.
 * Direct backward-loop guards and nested scans tie the retained 196-byte result. Retail still
 * copies the flag-table base and uses a likely exit branch with a reload in its delay slot.
 * The rejected-index path needs a valid initial selection.
 */
