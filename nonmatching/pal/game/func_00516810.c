/* PAL SCES_532.85 near miss. SIZE ours 72 / disc 64. BYTES 8/72 including the unmatched tail.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_00516810 nonmatching/pal/game/func_00516810.c --diff
 */
#include "common.h"
typedef struct {
    u8 pad[0x25CC];
    s32 id;
    u8 gap[4];
    s32 state;
} Obj;
int func_00516810(Obj *p) {
    if (p->state == 17 || p->state == 18 || p->id == 106 || p->id == 129 || p->id == 117 || p->id == 116)
        return 1;
    return 0;
}
