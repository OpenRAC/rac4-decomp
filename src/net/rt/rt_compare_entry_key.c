/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 rt_key_bytes_empty(u8 *);
extern s32 rt_get_entry_cipher(s32, s32, u8 *);
/* Compares the 64-byte key with the stored entry key for ids a and address from the high byte down.
   Returns -1, 0 or 1; -1 for an empty key and 1 when none is stored. */
s32 rt_compare_entry_key(s32 id, s32 address, u8 *key) {
    u8 stored[64];
    s32 i;
    if (rt_key_bytes_empty(key) != 0) {
        return -1;
    }
    if (rt_get_entry_cipher(id, address, stored) != 0) {
        return 1;
    }
    i = 63;
    do {
        if (key[i] > stored[i]) {
            return 1;
        }
        if (key[i] < stored[i]) {
            return -1;
        }
    } while (i-- > 0);
    return 0;
}
