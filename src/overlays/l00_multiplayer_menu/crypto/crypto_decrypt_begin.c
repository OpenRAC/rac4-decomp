/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 evp_decrypt_init(void *, s32, s32, s32);
typedef struct {
    s32 pad[32];
    s32 key_len;
} CryptoEncryptBeginView;

/* Start encryption using the key and IV records. Return zero on success or
 * an error for mismatched length or initialization failure. */
s32 crypto_decrypt_begin(void *operation, s32 *key, s32 *iv) {
    s32 key_data = 0;
    if (key != 0) {
        key_data = key[1];
        if (key_data != 0 && key[0] != (*(CryptoEncryptBeginView **)((char *)operation + 0x1C))->key_len) {
            return 0x2727;
        }
    }
    if (evp_decrypt_init(*(void **)((char *)operation + 0x1C), 0, key_data, iv[1]) != 0) {
        return 0;
    }
    return 0x2711;
}
