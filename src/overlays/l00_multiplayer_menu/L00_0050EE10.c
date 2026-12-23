/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D3010 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_0050DAA0(u8 *, u8 *, u8 *, s32);
extern u8 D_0049E6C0[];
extern u8 D_0049E6C8[];

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(void *dst, void *src, u32 n) { u32 i; u8 *d = dst; u8 *s = src; for (i = 0; i < n; i++) d[i] = s[i]; }

/* Prepare the public key record in output for the input verification
 * routines. Return zero or -1. */
s32 func_L00_0050EE10(u8 *output) {
    s32 ret;

    DNAS_BEGIN(func_L00_0050EE10, 0, func_L00_005336A0);
    copy(output, D_0049E6C8, 0xA2);
    if (func_L00_0050DAA0(output, D_0049E6C0, output, 6) < 0) {
        ret = -1;
    } else if (func_L00_0050DAA0(output + 0x8A, D_0049E6C0, output + 0x8A, 3) < 0) {
        ret = -1;
    } else {
        ret = 0;
    }
    DNAS_END(func_L00_0050EE10, 0, func_L00_005336A0);
    return ret;
}
