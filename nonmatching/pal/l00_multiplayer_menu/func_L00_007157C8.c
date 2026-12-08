/* PAL SCES_532.85 near draft.
 * SIZE ours 160 / disc 164.
 * Moving the forward increment into the continuation reduces the size gap to four bytes. The
 * downward branch, flag base copy and forward delay slot still differ. The caller must provide
 * a nonnegative index and storage for the advertised flag count.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007157C8 nonmatching/pal/l00_multiplayer_menu/func_L00_007157C8.c --diff
 */
#include "common.h"

/* Mark flags[index] and, when that index is selected, move the selection to another clear flag. */
void func_L00_007157C8(u8 *obj, s32 index) {
    u8 *flags;
    s32 i;
    s32 last;

    if (index >= *(s32 *)(obj + 0x60)) {
        return;
    }
    flags = obj + 0x1464;
    flags[index] = 1;
    if (*(s32 *)(obj + 0x14A8) != index) {
        return;
    }
    if (index > 0) {
        i = index;
        do {
            i -= 1;
            *(s32 *)(obj + 0x14A8) = i;
            if (flags[i] == 0) {
                return;
            }
        } while (i > 0);
    }
    i = *(s32 *)(obj + 0x14A8);
    last = *(s32 *)(obj + 0x60) - 1;
    if (i >= last) {
        *(s32 *)(obj + 0x14A8) = -1;
        return;
    }
    i += 1;
    do {
        *(s32 *)(obj + 0x14A8) = i;
        if (flags[i] == 0) {
            return;
        }
    } while (i++ < last);
    *(s32 *)(obj + 0x14A8) = -1;
}
