/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CE2D0 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_L00_0050C3D8(u8 *, s32, s32);
extern s32 func_L00_0050CA78(void);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
}

/* Copy eight bytes from the second driver query into out. Return the
 * record status or zero on RPC failure. */
s32 func_L00_0050A0D0(u8 *out) {
    u8 record[12];
    s32 ret;

    DNAS_BEGIN(func_L00_0050A0D0, 0, func_L00_005336A0);
    if (func_L00_0050C3D8(record, 12, 0x57709) < 0) {
        ret = 0;
    } else {
        ret = *(s32 *)record;
        copy(out, record + 4, 8);
    }
    randfill(record, 12);
    DNAS_END(func_L00_0050A0D0, 0, func_L00_005336A0);
    return ret;
}
