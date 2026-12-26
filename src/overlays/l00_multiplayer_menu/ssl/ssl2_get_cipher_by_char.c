/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C1DC8 */

typedef struct {
    s32 is_valid;
    char *f04;
    u64 id;
    u8 pad10[0x28 - 0x10];
} SslCipher;

typedef struct {
    u8 pad00[0x28];
} Type2;

typedef s32 (*CmpFn)(void *, void *);

extern s32 D_004990C4 __attribute__((section(".data")));
extern Type2 ssl2_cipher_table[];
extern SslCipher *ssl2_sorted_ciphers[];
extern s32 ssl_cipher_ptr_compare(void *, void *);
extern void libc_qsort(void *a, u32 n, u32 es, CmpFn cmp);
extern void *obj_bsearch(void *key, u8 *base, s32 n, s32 size, s32 (*cmp)(void *, void *));

/* Looks up an enabled entry by its three-byte identifier. */
SslCipher *ssl2_get_cipher_by_char(const u8 *p) {
    SslCipher c, *cp = &c, **cpp;
    u64 id;
    s32 i;

    if (D_004990C4) {
        D_004990C4 = 0;
        for (i = 0; i < 8; i++) {
            ssl2_sorted_ciphers[i] = (SslCipher *)&ssl2_cipher_table[i];
        }
        libc_qsort(ssl2_sorted_ciphers, 8, 4, ssl_cipher_ptr_compare);
    }
    id = 0x02000000L | ((u64)p[0] << 16) | ((u64)p[1] << 8) | (u64)p[2];
    c.id = id;
    cpp = obj_bsearch(&cp, (u8 *)ssl2_sorted_ciphers, 8, 4, ssl_cipher_ptr_compare);
    if (cpp == 0 || !(*cpp)->is_valid) {
        return 0;
    }
    return *cpp;
}
