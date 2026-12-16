/* PAL SCES_532.85 near miss. BYTES 2/664 (2 words differ).
 * First differing words at +0x238, +0x23C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00513AD8 nonmatching/pal/l01_dreadzone_station/func_L01_00513AD8.c --diff
 */
#include "vu0.h"
extern int D_0021EC58, D_0021DE98, D_L01_00269A40;
extern u8 D_0021EC70, D_L01_00220C10, D_L01_00220C11;
extern u8 D_001F8878[];
extern u8 *D_L01_00222EA0;
extern void *D_L01_003660F8[];
extern void func_00474368(u8 *, int, int);
extern void func_00520F80(void *, void *, void *, int, int, int, int, int);
extern void func_L00_005D1D58(int, int);
int func_L01_00513AD8(u8 *m) {
    u8 *p, *r, *mat;
    int i, result = 1;
    void **it, *player;
    if (D_0021EC58 >= 8 && !D_0021EC70)
        return 1;
    if (m[32])
        return 0;
    p = *(u8 **)(m + 172);
    m[48] = 255;
    *(vu0_q *)(p + 64) = *(vu0_q *)(m + 16);
    *(vu0_q *)(p + 80) = *(vu0_q *)(m + 240);
    if (D_0021EC58 == 1 || D_0021EC58 == 6) {
        u8 *record = D_0021EC58 * 12 + ((D_0021DE98 - 1) % 20) * 772 + D_001F8878;
        if (!record[9])
            record[9] = 1;
    }
    if (D_L01_00220C10 && D_L01_00220C11) {
        func_00474368(m, 6, 1);
        r = D_0021EC58 * 12 + ((D_0021DE98 - 1) % 20) * 772 + D_001F8878;
        if (!r[9])
            r[9] = result;
        return result;
    } else if (*p) {
        func_00474368(m, 8, 0);
        if ((m[190] ^ 1) & 1)
            m[190] |= 1;
    } else if (D_L01_00220C10 && !D_L01_00220C11) {
        int flags = D_001F8878[((D_0021DE98 - 1) % 20) * 772 + 768];
        if ((flags >> 4) & 1) {
            mat = D_L01_00222EA0 + 128 * *(int *)(p + 4);
            it = D_L01_003660F8;
            for (i = 9, player = *it; i >= 0; i--, player = *++it) {
                if (player)
                    func_00520F80(player, mat + 48, mat + 112, -1, 1, 1, 0, 1);
            }
            func_L00_005D1D58(0, 0);
            if (D_L01_00269A40)
                return 1;
            func_00474368(m, 12, 1);
        } else
            func_00474368(m, 13, 1);
    } else
        func_00474368(m, 1, 1);
    return 1;
}
