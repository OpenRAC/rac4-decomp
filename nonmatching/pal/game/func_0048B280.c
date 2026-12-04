/* Not matching yet. BYTES 7/232 (7 words differ).
 * Differing instruction offsets include 0x14, 0x1C, 0x38, 0x40 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_0048B280 nonmatching/pal/game/func_0048B280.c --diff
 */
#include "common.h"

extern s32 func_00138D70(s32);
extern s32 func_00157FA8(void);
extern void func_0048AF50(void *, f32);
extern s32 func_0048B250(void *unused0, void *array);
extern void func_0048B408(void *arg0);
extern f32 D_0021DE8C;
typedef struct { u8 pad0[8]; u8 f8; u8 pad9[0x47]; } Type1;
extern Type1 D_00355DC0[];

// Pumps func_0048AF50 until the three records are done or the count runs out, then resets live entries.
void func_0048B280(void *arg0, void *arg1, s32 count, void (*cb)(s32), s32 cbArg) {
    Type1 *p;

    while (!func_0048B250(arg0, arg1) && count != 0) {
        if (cb != 0) {
            cb(cbArg);
        }
        count--;
        func_0048AF50(arg0, D_0021DE8C);
        func_00157FA8();
        func_00138D70(0);
    }
    if (!func_0048B250(arg0, arg1)) {
        p = D_00355DC0;
        do {
            if (p->f8 != 0) {
                func_0048B408(p);
            }
            p++;
        } while ((s32)p < (s32)(D_00355DC0 + 3));
    }
}
