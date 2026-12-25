/* cflags: @ee29 -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/crypto/des_check_key_parity.c, with the US names. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern const u8 des_odd_parity[];

/* Returns 1 if all 8 bytes of a DES key have odd parity, 0 otherwise. */
s32 des_check_key_parity(const u8 *key) {
    u32 i = 0;

    do {
        u8 byte = key[i];
        if (byte != des_odd_parity[byte])
            return 0;
    } while (++i < 8);
    return 1;
}
