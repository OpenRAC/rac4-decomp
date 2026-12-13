/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss. SIZE ours 204 / disc 192. BYTES 33/204 including the unmatched tail.
 * First differing words at +0x0, +0x4, +0x8, +0x1C.
 * Review the function boundary.
 * Reproduce with python3 tools/check_func.py --version pal func_00136EB0 nonmatching/pal/core/func_00136EB0.c --diff
 */
#include "common.h"
typedef struct {
    s32 n, m;
    u8 *a, *b;
    u8 x[64], y[64];
} Packet;
extern s32 D_001660A0;
extern int func_00136E10(s32 *);
int func_00136EB0(Packet *arg) {
    Packet *p = (Packet *)((u32)arg | (1u << 29));
    u8 *dst, *alias;
    s32 i;
    if (p->n > 0) {
        dst = p->a;
        alias = (u8 *)((u32)dst | (1u << 29));
        for (i = 0; i < p->n; i++)
            dst[i] = alias[i] = p->x[i];
    }
    if (p->m > 0) {
        dst = p->b;
        alias = (u8 *)((u32)dst | (1u << 29));
        for (i = 0; i < p->m; i++)
            dst[i] = alias[i] = p->y[i];
    }
    return func_00136E10(&D_001660A0);
}
