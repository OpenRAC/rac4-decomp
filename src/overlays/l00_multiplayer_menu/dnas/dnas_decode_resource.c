/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CDEC0 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

typedef struct {
    u8 b[8];
} DnasDecodeResourceView;

extern DnasDecodeResourceView dnas_decode_resource_key;
extern s32 dnas_des_decrypt_menu(s32, s32, s32, s32);

/* Decode blocks of resource data from source to destination using the
 * built-in resource key. Return the operation status. */
s32 dnas_decode_resource(s32 source, s32 destination, s32 blocks) {
    DnasDecodeResourceView key = dnas_decode_resource_key;
    s32 ret;

    DNAS_BEGIN(func_L00_00509CC0, 0, func_L00_005336A0);
    ret = dnas_des_decrypt_menu(source, (s32)&key, destination, blocks);
    DNAS_END(func_L00_00509CC0, 0, func_L00_005336A0);
    return ret;
}
