/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D0D68 (src/levels/39_multiplayer_menu/L39_004D0C78.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

/* Combine the eight-byte identifier with mask in place and return
 * identifier. */
u8 *dnas_unmask_attribute_name_mp(u8 *mask, u8 *identifier) {
    s32 i;

    for (i = 0; i < 8; i++) {
        identifier[i] ^= mask[i];
    }
    return identifier;
}
