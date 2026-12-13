/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 14/84 (5 words differ).
 * First differing words at +0xC, +0x18, +0x30, +0x34.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_004DB940 nonmatching/pal/game/func_004DB940.c --diff
 */
#include "common.h"
typedef struct {
    u8 pad[0x18];
    s32 bits;
    u8 pad1C[0xA];
    u8 flag;
    u8 pad27[0xF];
    s16 limit;
} Progress;
extern Progress D_00171BC0;
s32 func_004DB940(s32 id)
{
    Progress *p;
    if (id == 0 || id == 5) {
available:
        return 1;
    }
    p = &D_00171BC0;
    if (p->limit >= id) goto available;
    if (id < 5 && p->flag) goto available;
    return (D_00171BC0.bits >> id) & 1;
}
