/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 10/276 (4 words). Two saved registers are exchanged for the loop value and the -1 sentinel.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0071B998 nonmatching/pal/l00_multiplayer_menu/func_L00_0071B998.c --diff
 */
#include "common.h"

extern s32 func_00472E40(s32);
extern void func_0046DF48(void);
extern void func_0046DF88(s32, s32, s32, s32);
extern void func_L00_0071BB10(s32, s32, s32, f32, f32, f32);
extern s32 D_00223360;
extern s32 D_00223340[];
extern s32 D_00223368[];

/* Clear the menu slot table, then hand the caller's point to 0071BB10. */
void func_L00_0071B998(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, f32 x, f32 y, f32 z) {
    s32 arg6;
    s32 neg;
    s32 *right;
    s32 *left;
    s32 i;

    D_00223360 = 0;
    neg = -1;
    arg6 = t1;
    right = D_00223368;
    left = D_00223340;
    for (i = 3; i >= 0; i--) {
        *left = neg;
        left += 1;
        *right = func_00472E40(0x28);
        right += 1;
    }
    func_0046DF48();
    func_0046DF88(a2, a3, t0, arg6);
    func_L00_0071BB10(0, a0, a1, x, y, z);
}
