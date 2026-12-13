/* PAL SCES_532.85 near miss. BYTES 31/252 (20 words differ).
 * First differing words at +0x4, +0xC, +0x14, +0x1C.
 * Review the data layout.
 * Reproduce with python3 tools/check_func.py --version pal func_0046CE70 nonmatching/pal/game/func_0046CE70.c --diff
 */
#include "common.h"
#include "vu0.h"
extern vu0_q D_70000000[];
extern int D_70002000;
extern vu0_q D_70002030[];
extern struct {
    u8 *ptr;
    int size;
} D_00265CE0;
extern int D_00221544;
extern void func_004DE4A8(vu0_q *, int);
int func_0046CE70(u8 *a, vu0_q *dst) {
    vu0_q *p;
    int i;
    vu0_q *out = D_70000000;
    if (dst)
        out = dst;
    if (!a || !*(u8 **)(a + 36) || !(*(u8 **)(a + 36))[15])
        return 0;
    D_00265CE0.ptr = a;
    D_00265CE0.size = 4096;
    D_00221544 = 1;
    func_004DE4A8((vu0_q *)&D_70002000, 8192);
    if (!D_70002000)
        return 0;
    p = D_70002030;
    for (i = 0; i < D_70002000; i++) {
        if (*(s16 *)p == 0) {
            vu0_q q = p[1];
            p += 2;
            out[1] = 0;
            out[0] = q;
            out += 2;
        } else if (*(s16 *)p == 1) {
            out[0] = p[1];
            out[1] = p[2];
            p += 3;
            out += 2;
        }
    }
    return D_70002000;
}
