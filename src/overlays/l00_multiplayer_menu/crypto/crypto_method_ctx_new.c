#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E2D20 (src/levels/39_multiplayer_menu/L39_004E2D20.c, GPL-3.0), the same code in both games. */

extern void *crypto_malloc(s32);
extern u8 D_004A18B0[];
/* Allocates a method context with no method and no data, flagged as heap owned. Returns null on
   allocation failure. */
void *crypto_method_ctx_new(void) {
    u8 *object = crypto_malloc(0x10);
    if (object != 0) {
        *(s32 *)(object + 0xC) = 1;
        *(s32 *)object = (s32)D_004A18B0;
        *(s32 *)(object + 4) = 0;
        *(s32 *)(object + 8) = 0;
        return object;
    }
    return 0;
}
