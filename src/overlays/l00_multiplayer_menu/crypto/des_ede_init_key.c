/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 des_set_key(u8 *key, unsigned long *k);

typedef struct {
    s64 w[48];
} TripleDesSchedules;

/* Saves the IV in the cipher context and, given a key, builds the two key schedules and copies
   the first into the third (two-key triple DES). */
void des_ede_init_key(void *cipher_ctx, void *key, void *iv) {
    u8 *schedules = *(u8 **)((u8 *)cipher_ctx + 0x78);

    if (iv != 0) __builtin_memcpy((u8 *)cipher_ctx + 0x0C, iv, 8);
    __builtin_memcpy((u8 *)cipher_ctx + 0x2C, (u8 *)cipher_ctx + 0x0C, 8);
    if (key != 0) {
        des_set_key(key, (unsigned long *)schedules);
        des_set_key((u8 *)key + 8, (unsigned long *)(schedules + 0x180));
        *(TripleDesSchedules *)(schedules + 0x300) = *(TripleDesSchedules *)schedules;
    }
}
