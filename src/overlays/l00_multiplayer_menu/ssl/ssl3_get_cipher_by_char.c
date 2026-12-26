/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 valid;
    char *name;
    u64 id;
    u8 pad10[0x28 - 0x10];
} SSL_CIPHER;
extern s32 D_004996FC __attribute__((section(".data")));
extern SSL_CIPHER *ssl3_sorted_ciphers[];
extern SSL_CIPHER ssl3_cipher_table[];
extern s32 ssl_cipher_id_compare[];
extern void libc_qsort(void *, s32, s32, void *);
extern void *obj_bsearch(void *, void *, s32, s32, void *);

/* Look up the two bytes at bytes in the sorted SSLv3 cipher index.
 * Return a valid match or null. */
SSL_CIPHER *ssl3_get_cipher_by_char(const u8 *bytes) {
    SSL_CIPHER lookup, *probe = &lookup, **cpp;
    u64 id;
    s32 i;

    if (D_004996FC) {
        D_004996FC = 0;
        for (i = 0; i < 0x23; i++) {
            ssl3_sorted_ciphers[i] = &ssl3_cipher_table[i];
        }
        libc_qsort(ssl3_sorted_ciphers, 0x23, 4, ssl_cipher_id_compare);
    }
    id = 0x03000000L | ((u64)bytes[0] << 8) | (u64)bytes[1];
    lookup.id = id;
    cpp = obj_bsearch(&probe, ssl3_sorted_ciphers, 0x23, 4, ssl_cipher_id_compare);
    if (cpp == 0 || !(*cpp)->valid) {
        return 0;
    }
    return *cpp;
}
