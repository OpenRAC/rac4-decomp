/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 valid;
    char *name;
    u64 id;
    u8 pad10[0x28 - 0x10];
} SSL_CIPHER;
extern s32 D_004996FC __attribute__((section(".data")));
extern SSL_CIPHER *D_00466B50[];
extern SSL_CIPHER D_004990D0[];
extern s32 D_004FFF30[];
extern void libc_qsort(void *, s32, s32, void *);
extern void *func_L00_0051CB60(void *, void *, s32, s32, void *);

/* Look up the two bytes at bytes in the sorted SSLv3 cipher index.
 * Return a valid match or null. */
SSL_CIPHER *func_L00_004FEA10(const u8 *bytes) {
    SSL_CIPHER lookup, *probe = &lookup, **cpp;
    u64 id;
    s32 i;

    if (D_004996FC) {
        D_004996FC = 0;
        for (i = 0; i < 0x23; i++) {
            D_00466B50[i] = &D_004990D0[i];
        }
        libc_qsort(D_00466B50, 0x23, 4, D_004FFF30);
    }
    id = 0x03000000L | ((u64)bytes[0] << 8) | (u64)bytes[1];
    lookup.id = id;
    cpp = func_L00_0051CB60(&probe, D_00466B50, 0x23, 4, D_004FFF30);
    if (cpp == 0 || !(*cpp)->valid) {
        return 0;
    }
    return *cpp;
}
