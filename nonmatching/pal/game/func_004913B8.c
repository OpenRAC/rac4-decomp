/* PAL SCES_532.85 near miss. SIZE ours 140 / disc 116. BYTES 27/140 including the unmatched tail.
 * First differing words at +0x30, +0x50, +0x64.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_004913B8 nonmatching/pal/game/func_004913B8.c --diff
 */
#include "common.h"
extern int D_0021EE54;
extern struct {
    u8 pad[0xA8];
    u8 flags[4];
} D_00171DB8;
int func_004913B8(int mask, int index) {
    if (D_0021EE54 != 1 && mask == 1)
        return 3;
    if (D_00171DB8.flags[index]) {
        switch (mask) {
        case 64:
            return 68;
        case 4:
        case 8:
            mask = 1;
            break;
        case 16:
            mask = 18;
            break;
        }
    }
    return mask;
}
