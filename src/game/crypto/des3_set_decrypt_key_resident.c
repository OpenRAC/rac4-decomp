/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5750 (src/levels/39_multiplayer_menu/L39_004F5750.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern void des_set_key_decrypt(void *, void *);
extern void des_set_key_schedule(void *schedule, void *key);

/* Builds a three-key DES (EDE) key schedule of 0x180 bytes for decryption from a 24-byte key: the last key part goes first. Calls `des_set_key_decrypt` for the first and last 8 bytes and `des_set_key_schedule` for the middle one. Returns 0.
 * Parameters: p is the schedule, q the key. */
s32 des3_set_decrypt_key_resident(u8 *schedule, u8 *key) {
    des_set_key_decrypt(schedule + 0x100, key);
    des_set_key_schedule(schedule + 0x80, key + 8);
    des_set_key_decrypt(schedule, key + 0x10);
    return 0;
}
