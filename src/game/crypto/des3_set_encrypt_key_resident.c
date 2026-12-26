/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F57E8 (src/levels/39_multiplayer_menu/L39_004F57E8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/game.h"

extern void des_set_key_decrypt(void);
extern void des_set_key_schedule(void *schedule, void *key);

/* Builds a three-key DES (EDE) key schedule of 0x180 bytes for encryption from a 24-byte key: `des_set_key_schedule` for key parts 1 and 3, `des_set_key_decrypt` for key part 2. Returns 0.
 * Parameters: s is the schedule, key the 24 key bytes. */
s32 des3_set_encrypt_key_resident(u8 *schedule, u8 *key) {
    des_set_key_schedule(schedule, key);
    ((void (*)(void *, void *))des_set_key_decrypt)(schedule + 0x80, key + 8);
    des_set_key_schedule(schedule + 0x100, key + 0x10);
    return 0;
}
