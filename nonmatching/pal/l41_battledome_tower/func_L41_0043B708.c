/* PAL SCES_532.85 near miss.
 * BYTES 142/320 (52 words differ), with 41 aligned differences versus 49 in the prior 316-byte draft.
 * This uses the native argument and return types and preserves the reject path after the score tests.
 * The native calls and GP reference were verified independently because call offsets still differ.
 * Reproduce with python3 tools/check_func.py --version pal func_L41_0043B708 nonmatching/pal/l41_battledome_tower/func_L41_0043B708.c --diff
 */
#include "pal/mask_state.h"
extern s32 func_L41_0043A3B8(s32);
extern s32 func_L41_0043A328(u8 *);
extern s32 func_L41_0043A5A8(s32);
extern s32 func_00548DA0(u8 *, s32);
extern s16 func_00547E00(u8 *, s32);
extern s16 func_00547E30(s32, s32);
extern s32 func_L41_0043A338(u8 *);

/* Accepts arg1 unless the slot, the float gate or the two scores reject it. */
s32 func_L41_0043B708(u8 *arg0, u8 *arg1) {
    s32 result;
    u8 flag;
    u8 *ptr;
    s32 obj;
    s32 scoreA;
    s32 scoreB;

    result = 0;
    flag = 0;
    if (func_L41_0043A3B8((s32)arg1) != 0) {
        goto out;
    }
    if (*(s32 *)(arg0 + 0x25D4) == 0x14) {
        goto out;
    }
    ptr = *(u8 **)(arg0 + 0x2EFC);
    if (ptr != 0 && ptr[0x27B] != 0) {
        flag = (u8)(*(s32 *)(arg0 + 0x25CC) == 0x31);
    }
    if (flag != 0) {
        goto out;
    }
    if (*(s32 *)(arg0 + 0x25CC) == 0x31) {
        goto out;
    }
    if (!(*(f32 *)(arg0 + 0x2E20) > 0.0f)) {
        goto out;
    }
    if (func_L41_0043A328(arg1) == 0) {
        goto reject;
    }
    obj = func_L41_0043A5A8(**(s32 **)(arg1 + 0xAC));
    if (obj == 0) {
        goto out;
    }
    if ((u8)func_00548DA0(*(u8 **)(arg0 + 0x26E4), obj) == 0) {
        result = 1;
        goto out;
    }
    if (((u8 *)D_0021E078)[0x20] != 0) {
        goto out;
    }
    scoreA = func_00547E00(*(u8 **)(arg0 + 0x26E4), obj);
    scoreB = func_00547E30(*(s32 *)(arg0 + 0x26E4), obj);
    if (scoreA < scoreB) {
        result = 1;
    }
    goto out;
reject:
    func_L41_0043A338(arg1);
out:
    return result;
}
