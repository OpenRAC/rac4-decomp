/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_00531AE8 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void des_set_key_decrypt();
extern void des_set_key_schedule(void *, void *);

/* Builds a 0x180-byte three-key DES key schedule for encryption from a 24-byte key; the middle
   part is scheduled for decryption. Returns 0. */
s32 des3_set_encrypt_key(void *schedule, void *key) {
    des_set_key_schedule(schedule, key);
    des_set_key_decrypt((u8 *)schedule + 0x80, (u8 *)key + 8);
    des_set_key_schedule((u8 *)schedule + 0x100, (u8 *)key + 0x10);
    return 0;
}
