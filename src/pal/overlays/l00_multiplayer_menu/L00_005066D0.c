/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct Type1 {
    u8 pad0[0x10];
    u64 algorithms;
} Type1;

extern void *D_00499708[];
extern void *D_00499728[];
extern void *func_L00_0051A1E0(void);

/* Look up the cipher and digest methods selected by the cipher's algorithm bits; 1 when both exist. */
s32 func_L00_005066D0(Type1 *cipher, void **enc, void **md)
{
    s32 i;

    if (cipher == NULL) {
        return 0;
    }

    switch (cipher->algorithms & 0x1FC00) {
    case 0x400:
        i = 0;
        break;
    case 0x800:
        i = 1;
        break;
    case 0x1000:
        i = 2;
        break;
    case 0x2000:
        i = 3;
        break;
    case 0x4000:
        i = 4;
        break;
    case 0x10000:
        i = 6;
        break;
    default:
        i = -1;
        break;
    }

    if (i < 0 || i > 7) {
        *enc = NULL;
    } else if (i == 6) {
        *enc = func_L00_0051A1E0();
    } else {
        *enc = D_00499708[i];
    }

    switch (cipher->algorithms & 0x60000) {
    case 0x20000:
        i = 0;
        break;
    case 0x40000:
        i = 1;
        break;
    default:
        i = -1;
        break;
    }

    if (i < 0 || i > 2) {
        *md = NULL;
    } else {
        *md = D_00499728[i];
    }

    if (*enc != NULL && *md != NULL) {
        return 1;
    }
    return 0;
}
