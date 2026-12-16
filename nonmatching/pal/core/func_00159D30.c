/* cflags: -G0 */
/* PAL SCES_532.85 near miss. SIZE ours 216 / disc 220. BYTES 28/220 including the unmatched tail.
 * First differing words at +0xB0, +0xB4, +0xB8, +0xBC.
 * Review the data layout.
 * Reproduce with python3 tools/check_func.py --version pal func_00159D30 nonmatching/pal/core/func_00159D30.c --diff
 */
#include "common.h"
extern void func_01E9A590(s32);
extern s32 func_01E9A0F0(void);
extern void func_00131A08(s32, s32);
extern s32 func_00139940(s32);
extern void func_00127600(s32);
extern s32 func_0013B810(s32, s32);
extern s32 func_0013B088(s32);
extern s32 func_0013B460(void);
extern void func_0013AFF8(void);
extern s32 func_0013A7A0(s32, s32 *, s32 *);
extern s32 func_0013A0F0(void);
extern u64 D_12000000, D_120000E0;

void func_00159D30(void) {
    s32 i;
    func_01E9A590(0);
    func_01E9A0F0();
    func_00131A08(0, 0);
    func_00139940(0);
    func_00127600(2);
    for (i = 0; i < 8; i++)
        func_0013B810(i >= 4, i % 4);
    func_0013B088(0);
    func_0013B088(1);
    func_0013B460();
    func_0013AFF8();
    func_0013A7A0(0, NULL, NULL);
    func_0013A0F0();
    D_12000000 = 4;
    D_120000E0 = 0;
}
