/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void func_004FAD28(void *);
extern void *crypto_malloc();

/* Packs the data buffers of all entries into one new allocation, repoints the entries at it and
   frees the old storage. Returns 0, or 2 if allocation fails. */
s32 items_data_compact(u8 *items) {
    s32 i;
    s32 total_size;
    u8 **entries;
    u8 *buf;
    u8 *dst;
    u8 *e;
    u8 *f;

    total_size = 0;
    entries = *(u8 ***)(items + 0xC);
    for (i = 0; i < *(s32 *)(items + 4); i++) {
        f = entries[i];
        if (*(s32 *)(f + 0xC) != 0) {
            total_size += *(s32 *)(f + 0x10);
        }
    }
    dst = crypto_malloc(total_size);
    if (dst == 0) {
        return 2;
    }
    buf = dst;
    for (i = 0; i < *(s32 *)(items + 4); i++) {
        e = entries[i];
        if (*(s32 *)(e + 0xC) != 0 && *(s32 *)(e + 0x10) != 0) {
            libc_memcpy(dst, *(u8 **)(e + 0xC), *(s32 *)(e + 0x10));
            if (*(s32 *)(e + 0x14) & 2) {
                func_004FAD28(*(void **)(e + 0xC));
            }
            *(u8 **)(e + 0xC) = dst;
            *(s32 *)(e + 0x14) = *(s32 *)(e + 0x14) & ~2;
            dst += *(s32 *)(e + 0x10);
        }
    }
    if (*(void **)(items + 0x10) != 0) {
        func_004FAD28(*(void **)(items + 0x10));
    }
    *(u8 **)(items + 0x10) = buf;
    return 0;
}
