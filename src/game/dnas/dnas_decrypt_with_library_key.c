/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CDEC0 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/game.h"
#include "names/game_data.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_chain_b(s32, s32, s32, u32);

typedef struct {
    u8 b[8];
} DnasDecodeResourceView;

extern DnasDecodeResourceView dnas_library_key;
extern s32 dnas_des_decrypt(s32, s32, s32, s32);

/* Decode blocks of resource data from source to destination using the
 * built-in resource key. Return the operation status. */
s32 dnas_decrypt_with_library_key(s32 source, s32 destination, s32 blocks) {
    DnasDecodeResourceView key = dnas_library_key;
    s32 ret;

    DNAS_BEGIN(func_003F3970, 0, func_00404B10);
    ret = dnas_des_decrypt(source, (s32)&key, destination, blocks);
    DNAS_END(func_003F3970, 0, func_00404B10);
    return ret;
}
