/* PAL SCES_532.85 near miss. SIZE ours 68 / disc 72. BYTES 14/72 including the unmatched tail.
 * First differing words at +0x1C, +0x30, +0x38, +0x3C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_004ABF78 nonmatching/pal/game/func_004ABF78.c --diff
 */
#include "common.h"
typedef struct {
    s32 state;
    u8 pad[0x154];
    s32 id;
    u8 tail[0x14];
} Entry;
extern Entry D_00308C80[];
s32 func_004ABF78(s32 index) {
    return D_00308C80[index].id != -1 && D_00308C80[index].state != 7 && D_00308C80[index].state != 8;
}
