/* PAL SCES_532.85 near miss. SIZE ours 56 / disc 48. BYTES 8/56 including the unmatched tail.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_005139E0 nonmatching/pal/game/func_005139E0.c --diff
 */
#include "common.h"
typedef struct {
    u8 pad[0x22F0];
    void *third;
    u8 gap[0xF0];
    void *second;
    u8 rest[0xB08];
    void *first;
} Obj;
void *func_005139E0(Obj *p, int i) {
    if (i == 0)
        return p->first;
    if (i == 1)
        return p->second;
    if (i == 2)
        return p->third;
    return NULL;
}
