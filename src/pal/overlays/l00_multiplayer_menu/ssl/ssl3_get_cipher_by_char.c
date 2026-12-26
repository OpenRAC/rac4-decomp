/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "pal/menu_dispatch.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004C2C10. */
extern s32 D_L00_004996FC __attribute__((section(".data")));
extern PalMenuDispatchRecord *ssl3_sorted_ciphers[];
extern PalMenuDispatchRecord ssl3_cipher_table[];
extern s32 ssl_cipher_ptr_compare(const void *, const void *);
extern void libc_qsort(void *, u32, u32, s32 (*)(const void *, const void *));
extern void *obj_bsearch(const void *, const void *, u32, u32, s32 (*)(const void *, const void *));

PalMenuDispatchRecord *ssl3_get_cipher_by_char(const u8 *bytes)
{
    PalMenuDispatchRecord query, *queryPointer = &query, **match;
    u64 key;
    s32 i;

    if (D_L00_004996FC) {
        D_L00_004996FC = 0;
        for (i = 0; i < 35; i++) {
            ssl3_sorted_ciphers[i] = &ssl3_cipher_table[i];
        }
        libc_qsort(ssl3_sorted_ciphers, 35, sizeof(*match), ssl_cipher_ptr_compare);
    }
    key = 0x03000000L | ((u64)bytes[0] << 8) | (u64)bytes[1];
    query.f08 = key;
    match = obj_bsearch(&queryPointer, ssl3_sorted_ciphers, 35, sizeof(*match), ssl_cipher_ptr_compare);
    if (match == NULL || !(*match)->f0) {
        return NULL;
    }
    return *match;
}
