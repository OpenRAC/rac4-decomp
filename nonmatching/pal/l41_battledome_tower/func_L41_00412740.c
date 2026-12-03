/* PAL SCES_532.85 near miss.
 * SIZE ours 332 / disc 336. The shared result path has 46 aligned
 * instruction differences, down from 50. The masked flag and return
 * allocation still differ. The native call and data targets are verified.
 * Reproduce with python3 tools/check_func.py --version pal func_L41_00412740 nonmatching/pal/l41_battledome_tower/func_L41_00412740.c --diff
 */
extern s32 D_0021EE54;
#include "pal/mask_state.h"
extern s32 func_L41_00411938(s32);
struct Type1;
extern s32 func_L41_00411448(struct Type1 *);
extern s32 func_L41_004114A8(u8 *);
extern s32 func_L41_004114B8(u8 *);
extern s32 func_L41_004114C8(u8 *);

/* Same gate as func_L41_0043B708, then a float test and an optional late call. */
s32 func_L41_00412740(u8 *arg0, u8 *arg1) {
    s32 result;
    u8 flag;
    u8 *ptr;

    result = 0;
    flag = 0;
    if (func_L41_00411938((s32)arg1) != 0) {
        goto out;
    }
    if (*(s32 *)(arg0 + 0x25D4) == 0x14) {
        goto out;
    }
    ptr = *(u8 **)(arg0 + 0x2EFC);
    if (ptr != 0 && ptr[0x27B] != 0) {
        flag = *(s32 *)(arg0 + 0x25CC) == 0x31;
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
    if (func_L41_00411448((struct Type1 *)arg1) != 0) {
        result = 1;
        goto out;
    }
    if (func_L41_004114A8(arg1) != 0) {
        result = 1;
        goto out;
    }
    if (func_L41_004114B8(arg1) == 0) {
        result = func_L41_004114C8(arg1) != 0;
        goto out;
    }
    result = *(f32 *)(arg0 + 0x2E20) < *(f32 *)(arg0 + 0x2F24);
    if (D_0021EE54 != 1) {
        goto out;
    }
    if (((u8 *)D_0021E078)[0x32] == 0) {
        goto out;
    }
    if (*(s32 *)(arg0 + 0x2F14) == 1) {
        result = 0;
    }
out:
    return result;
}
