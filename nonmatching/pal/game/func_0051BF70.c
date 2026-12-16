/* PAL SCES_532.85 near miss. BYTES 3/24 (2 words differ).
 * First differing words at +0x0, +0x4.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_0051BF70 nonmatching/pal/game/func_0051BF70.c --diff
 */
#include "common.h"
typedef struct {
    u8 pad[0xBC];
    s16 type;
} Object;
s32 func_0051BF70(void *self, Object *obj) {
    s32 type = 0;
    if (obj)
        type = obj->type;
    return type == 0x23FA;
}
