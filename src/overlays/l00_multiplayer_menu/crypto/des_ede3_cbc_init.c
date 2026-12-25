/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern void des_set_key(void *, s32);
/* Saves the IV in the cipher context and, given a 24-byte key, builds the three DES key
   schedules. */
void des_ede3_cbc_init(void *cipher_ctx, void *key, void *iv) {
    s32 schedules = *(s32 *)((u8 *)cipher_ctx + 0x78);
    if (iv != 0) __builtin_memcpy((u8 *)cipher_ctx + 0x0C, iv, 8);
    __builtin_memcpy((u8 *)cipher_ctx + 0x2C, (u8 *)cipher_ctx + 0x0C, 8);
    if (key != 0) {
        des_set_key(key, schedules);
        des_set_key((u8 *)key + 8, schedules + 0x180);
        des_set_key((u8 *)key + 0x10, schedules + 0x300);
    }
}
