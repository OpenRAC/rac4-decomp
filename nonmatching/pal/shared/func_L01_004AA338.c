/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 30/180 (11 words differ).
 * First differing words at +0x68, +0x6C, +0x70, +0x74.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004AA338 nonmatching/pal/shared/func_L01_004AA338.c --diff
 */
#include "common.h"
#include "vu0.h"
extern void func_0046D160(u8 *, int, vu0_q *);
extern void func_0046D258(void *, int, vu0_q *);
vu0_q func_L01_004AA338(u8 *obj, vu0_q *offset) {
    vu0_q m[6];
    u8 *data = *(u8 **)(obj + 0xAC);
    int state;
    vu0_q x;
    func_0046D160(obj, 0, m);
    state = data[0x674];
    if (state == 1 || state == 8 || state == 0 || state == 5)
        m[5] = m[3];
    else
        func_0046D258(*(void **)(data + 0x6C8), 0, &m[5]);
    x = m[0];
    if (offset) {
        m[4] = vu0_transform(*offset, x, m[1], &m[2], &m[3]);
        m[5] = vu0_add_xyz(m[5], m[4]);
    }
    return m[5];
}
