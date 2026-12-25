/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004C2978 (src/levels/39_multiplayer_menu/L39_004C2588.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

extern s32 func_L00_00526938(s32);
extern void rsa_free(s32);

/* Duplicates the RSA key and stores it in the slot in place of the old one. Returns 1, or 0
   after reporting an error. */
s32 ssl3_replace_temp_rsa(s32 *slot, s32 rsa) {
    s32 copy = func_L00_00526938(rsa);
    if (copy == 0) {
        ERR_put_error(0x14, 0xD7, 0x804, 0, 0);
        return 0;
    }
    if (*slot != 0) {
        rsa_free(*slot);
    }
    *slot = copy;
    return 1;
}
