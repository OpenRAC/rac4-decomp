/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CFF30 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_report_initialized;
extern s32 dnas_driver_query_menu(u8 *, s32, s32);
extern s32 dnas_random_menu(void);

/* Copy n bytes from the source to the destination. */
static __inline__ void copy(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* Fill n bytes at dst from the DNAS random generator. */
static __inline__ void randfill(u8 *dst, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
    }
}

/* Copy the driver clock to out and return its status. Supply fallback time
 * fields on failure and return zero. */
s32 func_L00_0050BD30(u8 *out) {
    u8 record[12];
    s32 ret;

    DNAS_BEGIN(func_L00_0050BD30, 0, func_L00_005336A0);
    if (dnas_report_initialized != 1) {
        ret = 0;
        out[5] = 1;
        out[3] = 1;
        out[2] = 1;
        out[1] = 1;
    } else if (dnas_driver_query_menu(record, 12, 0x22799) < 0) {
        ret = 0;
        out[5] = 1;
        out[3] = 1;
        out[2] = 1;
        out[1] = 1;
    } else {
        ret = *(s32 *)record;
        copy(out, record + 4, 8);
    }
    randfill(record, 12);
    DNAS_END(func_L00_0050BD30, 0, func_L00_005336A0);
    return ret;
}
