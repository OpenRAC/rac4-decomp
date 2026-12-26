/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 crypto_attrs_find(s32, s32, s32, s32, void *, s32);

/* Looks up attribute id of the RSA object and returns its data pointer and length, both zero if
   it is missing. Always returns 0. */
s32 rsa_get_param(void *rsa, s32 id, s32 *out_data, s32 *out_len) {
    u8 *entry;

    crypto_attrs_find(*(s32 *)((u8 *)rsa + 4), 0x10, id, 0, &entry, 0);
    if (entry != 0) {
        if (out_data != 0) {
            *out_data = *(s32 *)(entry + 0xC);
        }
        if (out_len != 0) {
            *out_len = *(s32 *)(entry + 0x10);
        }
        return 0;
    }
    if (out_data != 0) {
        *out_data = 0;
    }
    if (out_len != 0) {
        *out_len = 0;
    }
    return 0;
}
