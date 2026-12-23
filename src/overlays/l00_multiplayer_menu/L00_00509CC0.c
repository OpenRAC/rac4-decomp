/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CDEC0 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

typedef struct {
    u8 b[8];
} DnasDecodeResourceView;

extern DnasDecodeResourceView D_004ACED0;
extern s32 func_L00_0050DAA0(s32, s32, s32, s32);

/* Decode blocks of resource data from source to destination using the
 * built-in resource key. Return the operation status. */
s32 func_L00_00509CC0(s32 source, s32 destination, s32 blocks) {
    DnasDecodeResourceView key = D_004ACED0;
    s32 ret;

    DNAS_BEGIN(func_L00_00509CC0, 0, func_L00_005336A0);
    ret = func_L00_0050DAA0(source, (s32)&key, destination, blocks);
    DNAS_END(func_L00_00509CC0, 0, func_L00_005336A0);
    return ret;
}
