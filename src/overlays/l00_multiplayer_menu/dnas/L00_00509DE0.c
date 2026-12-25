/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CDFE0 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

typedef struct {
    u8 b[24];
} DnasGetTitlePathView;

extern s32 func_L00_00509CC0(s32 source, s32 destination, s32 blocks);
extern DnasGetTitlePathView D_004ACED8;

/* Fill path with the fixed-length location of the title information file.
 * Return the decode status. */
s32 func_L00_00509DE0(s32 path) {
    DnasGetTitlePathView encoded = D_004ACED8;
    s32 ret;

    DNAS_BEGIN(func_L00_00509DE0, 0, func_L00_005336A0);
    ret = func_L00_00509CC0((s32)&encoded, path, 3);
    DNAS_END(func_L00_00509DE0, 0, func_L00_005336A0);
    return ret;
}
