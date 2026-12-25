/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004C28F0 (src/levels/39_multiplayer_menu/L39_004C2588.c, GPL-3.0), the same code in both games. */

extern s32 func_L00_005193E0(s32);
extern s32 dh_generate_key(s32);
extern void dh_free(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
/* Duplicates the DH parameters, generates a key pair for the copy, and stores it in the slot in
   place of the old one. Returns 1, or 0 after reporting an error. */
s32 ssl3_replace_temp_dh(s32 *slot, s32 dh) {
    s32 copy = func_L00_005193E0(dh);
    if (copy == 0 || dh_generate_key(copy) == 0) {
        ERR_put_error(0x14, 0xD6, 0x805, 0, 0);
        return 0;
    }
    if (*slot != 0) {
        dh_free(*slot);
    }
    *slot = copy;
    return 1;
}
