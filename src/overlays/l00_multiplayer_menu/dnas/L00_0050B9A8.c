/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CFBA8 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern s32 dnas_report_initialized;
extern s32 D_00499E4C;
extern u8 D_00499E50[];
extern u8 D_0049E520[][8];
extern u8 dnas_rpc_client[];
extern s32 func_L00_0050BC20(void);
extern s32 func_003FBDD8(u32, u32);
extern void dnas_free(void *);
extern s32 dnas_triple_cbc_decrypt(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L00_0050B800(u8 *, s32);
extern s32 dnas_rpc_bind_menu(u8 *, u32, s32);
extern s32 dnas_random_menu(void);

/* Load the device module if absent and bind the RPC client once. Return zero
 * or an error. */
s32 func_L00_0050B9A8(void) {
    u8 *image = 0;
    s32 ret = -1;
    u32 i;

    DNAS_BEGIN(func_L00_0050B9A8, 0, func_L00_005336A0);
    if (dnas_report_initialized != 0) {
        return 0;
    }
    if (func_L00_0050BC20() == 0) {
        image = (u8 *)func_003FBDD8(0x40, 0x4710);
        if (image == 0) {
            ret = -1;
            goto cleanup;
        }
        if (dnas_triple_cbc_decrypt((s32)D_00499E50, (s32)D_0049E520[0], (s32)D_0049E520[1],
                              (s32)D_0049E520[2], (s32)(image + 0x30), (s32)D_0049E520[3], 0x8DA) < 0) {
            ret = -1;
            goto cleanup;
        }
        if (func_L00_0050B800(image + 0x40,
                              ((image[0x30] << 24 | image[0x31] << 16 | image[0x32] << 8 | image[0x33]) + 0x3F) & ~0x3F) < 0) {
            ret = -1;
            goto cleanup;
        }
    }
    if (D_00499E4C == 0) {
        if (dnas_rpc_bind_menu(dnas_rpc_client, 0x80000F03, 0) < 0) {
            ret = -1;
            goto cleanup;
        }
        D_00499E4C = 1;
    }
    ret = 0;
    dnas_report_initialized = 1;
cleanup:
    if (image != 0) {
        for (i = 0; i < 0x4710; i++) {
            image[i] = (u32)((f32)dnas_random_menu() / 2147483520.0f * 256.0f);
        }
        dnas_free(image);
    }
    DNAS_END(func_L00_0050B9A8, 0, func_L00_005336A0);
    return ret;
}
