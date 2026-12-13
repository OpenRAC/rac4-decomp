/* PAL SCES_532.85 near miss. SIZE ours 48 / disc 40. BYTES 8/48 including the unmatched tail.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_0046CCF8 nonmatching/pal/game/func_0046CCF8.c --diff
 */
#include "common.h"
typedef struct {
    u8 pad[0x2E];
    s16 offset;
} Data;
typedef struct {
    u8 pad[0x24];
    Data *data;
} Object;
s32 func_0046CCF8(Object *obj, s32 index) {
    Data *data = obj->data;
    s32 offset = data->offset;
    u8 *table;
    if (!offset)
        return 0;
    table = (u8 *)data + offset * 16;
    return table[index + 1] != 0xff;
}
