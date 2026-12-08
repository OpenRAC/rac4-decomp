/* Not matched: PAL SCES_532.85.
 * SIZE ours 328 / disc 340.
 * Retail keeps the 128-bit zero passed to func_00493E80 in callee-saved $s1 (frame 0xA0); SN cc1
 * folds every plain-C zero to por $t1,$zero,$zero at each call, so the frame is 0x90 and saved registers shift.
 * Reproduce: python3 tools/check_func.py --version pal func_0041CDE8 nonmatching/pal/game/func_0041CDE8.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_00472E40(s32);
extern void func_00493E80(u128 *, s32, s32, s32, s32, u128, s32, f32, f32, f32);
extern void func_0046D258(void *object, s32 bone, void *out);
extern void func_0041CC68(void *dst, s32 index, u128 pos, u128 dir, f32 a, f32 b);
s32 D_002215B8__pal = 0;

/* Stores both ends, runs func_00493E80 on each, then calls func_0041CC68 for both ends. */
void func_0041CDE8(void *object, u8 *dst, u128 from, u128 fromDir, u128 to, u128 toDir)
{
    u128 bone;

    *(u128 *)(dst + 0x10) = from;
    *(u128 *)(dst + 0x50) = to;
    func_00493E80(&from, 2, D_002215B8__pal, 0, func_00472E40(5), 0, 0, 0.4f, 0.4f, 0.0f);
    func_00493E80(&to, 2, D_002215B8__pal, 0, func_00472E40(5), 0, 0, 0.4f, 0.4f, 0.0f);
    func_0046D258(object, 0, &bone);
    func_0041CC68(dst, 0, from, fromDir, 1.4f, 0.0f);
    func_0041CC68(dst, 1, to, toDir, 1.4f, -0.25f);
}
