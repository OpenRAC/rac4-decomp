/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CFBA8 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_00404B10(s32, s32, s32, u32);

extern s32 D_003C5A10;
extern s32 D_003C5A14;
extern u8 D_003C5A18[];
extern u8 D_003CA0E8[][8];
extern u8 dnas_rpc_client[];
extern s32 func_003F5330(void);
extern s32 func_003FBDD8(u32, u32);
extern void _sce_dnas_free(void *);
extern s32 func_003F7330(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_003F4F10(u8 *, s32);
extern s32 dnas_rpc_bind(u8 *, u32, s32);
extern s32 dnas_random(void);

/* Load the device module if absent and bind the RPC client once. Return zero
 * or an error. */
s32 func_003F50B8(void) {
    u8 *image = 0;
    s32 ret = -1;
    u32 i;

    DNAS_BEGIN(func_003F50B8, 0, func_00404B10);
    if (D_003C5A10 != 0) {
        return 0;
    }
    if (func_003F5330() == 0) {
        image = (u8 *)func_003FBDD8(0x40, 0x4710);
        if (image == 0) {
            ret = -1;
            goto cleanup;
        }
        if (func_003F7330((s32)D_003C5A18, (s32)D_003CA0E8[0], (s32)D_003CA0E8[1],
                              (s32)D_003CA0E8[2], (s32)(image + 0x30), (s32)D_003CA0E8[3], 0x8DA) < 0) {
            ret = -1;
            goto cleanup;
        }
        if (func_003F4F10(image + 0x40,
                              ((image[0x30] << 24 | image[0x31] << 16 | image[0x32] << 8 | image[0x33]) + 0x3F) & ~0x3F) < 0) {
            ret = -1;
            goto cleanup;
        }
    }
    if (D_003C5A14 == 0) {
        if (dnas_rpc_bind(dnas_rpc_client, 0x80000F03, 0) < 0) {
            ret = -1;
            goto cleanup;
        }
        D_003C5A14 = 1;
    }
    ret = 0;
    D_003C5A10 = 1;
cleanup:
    if (image != 0) {
        for (i = 0; i < 0x4710; i++) {
            image[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
        _sce_dnas_free(image);
    }
    DNAS_END(func_003F50B8, 0, func_00404B10);
    return ret;
}
