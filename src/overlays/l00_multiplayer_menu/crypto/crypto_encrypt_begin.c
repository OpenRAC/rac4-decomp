#include "common.h"
#include "names/levels.h"

extern s32 evp_encrypt_init(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Starts encryption with the operation's cipher and the given key and IV. Returns 0, 0x2727 for
   a wrong key length or 0x2711 if setup fails. */
s32 crypto_encrypt_begin(u8 *operation, u8 *key, u8 *iv) {
    s32 key_data = 0;
    s32 ok;

    if (key != NULL) {
        key_data = *(s32 *)(key + 4);
        if (key_data != 0) {
            if (*(s32 *)key != *(s32 *)(*(u8 **)(operation + 0x1C) + 0x80)) {
                return 0x2727;
            }
        }
    }
    ok = evp_encrypt_init(*(u8 **)(operation + 0x1C), 0, key_data, *(s32 *)(iv + 4));
    return (ok != 0) ? 0 : 0x2711;
}
