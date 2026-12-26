/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D73E0 (src/levels/39_multiplayer_menu/L39_004D6488.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

/* Set the four-bit message type and request flag in header bytes two and
 * three. */
void dnas_set_header_type(void *type, void *flag, void *header) {
    u8 *bytes = (u8 *)header;
    u16 *word = (u16 *)(bytes + 2);

    DNAS_BEGIN(func_L00_005131E0, 0, func_L00_004F9150);
    bytes[2] = 0;
    bytes[3] = 0;
    if (flag != 0) {
        *word |= 0x80;
    }
    *word = (*word & 0xF0FF) | (((s32)type & 0xF) << 8);
    do { DNAS_END(func_L00_005131E0, 0, func_L00_004F9150); } while (0);
}
