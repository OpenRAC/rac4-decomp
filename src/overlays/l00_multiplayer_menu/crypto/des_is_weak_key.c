/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_0011A2DC(u8 *, s32, s32);
extern u8 des_weak_keys[];

/* Returns 1 if the key is one of the 16 weak or semi-weak DES keys in the table. */
s32 des_is_weak_key(s32 key) {
    u8 *weak_key;
    s32 i;
    for (weak_key = des_weak_keys, i = 0; i < 0x10; i++, weak_key += 8) {
        if (func_0011A2DC(weak_key, key, 8) == 0) return 1;
    }
    return 0;
}
