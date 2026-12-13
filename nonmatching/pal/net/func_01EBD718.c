/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 8/52 (2 words differ).
 * First differing words at +0x24, +0x28.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EBD718__pal nonmatching/pal/net/func_01EBD718.c --diff
 */
#include "common.h"
u16 *func_01EBD718__pal(u16 *p) {
    u16 len[4];
    if (!(*p & 0x4000)) return p+1;
    len[0] = p[1];
    return &p[len[0]+2];
}
