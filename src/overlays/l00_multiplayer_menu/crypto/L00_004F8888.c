/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004BCA88 (the same code in both games; it is OpenSSL's lh_new). */

typedef struct {
    void **f00;
    s32  (*f04)(void *, void *);
    unsigned long (*f08)(void *);
    unsigned int f0C;
    unsigned int f10;
    unsigned int f14;
    unsigned int f18;
    char _p1C[4];
    unsigned long f20;
    unsigned long f24;
    unsigned long f28;
    unsigned long f2C;
    unsigned long f30;
    unsigned long f34;
    unsigned long f38;
    unsigned long f3C;
    unsigned long f40;
    unsigned long f44;
    unsigned long f48;
    unsigned long f4C;
    unsigned long f50;
    unsigned long f54;
    unsigned long f58;
    unsigned long f5C;
    int f60;
} Type1;

extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern s32 libc_strcmp(void *, void *);
extern unsigned long func_L00_004F9080(void *);

/* Allocates a table with 16 empty buckets and its default hash and compare callbacks. */
Type1 *func_L00_004F8888(unsigned long (*arg0)(void *), s32 (*arg1)(void *, void *)) {
    Type1 *ret;
    int i;

    ret = crypto_malloc(sizeof(Type1));
    if (ret == 0) {
        goto err0;
    }
    ret->f00 = crypto_malloc(sizeof(void *) * 16);
    if (ret->f00 == 0) {
        goto err1;
    }
    for (i = 0; i < 16; i++) {
        ret->f00[i] = 0;
    }
    ret->f04 = (arg1 == 0) ? libc_strcmp : arg1;
    ret->f08 = (arg0 == 0) ? func_L00_004F9080 : arg0;
    ret->f0C = 16 / 2;
    ret->f10 = 16;
    ret->f14 = 0;
    ret->f18 = 16 / 2;
    ret->f20 = 512;
    ret->f24 = 256;
    ret->f28 = 0;
    ret->f2C = 0;
    ret->f30 = 0;
    ret->f34 = 0;
    ret->f38 = 0;
    ret->f3C = 0;
    ret->f40 = 0;
    ret->f44 = 0;
    ret->f48 = 0;
    ret->f4C = 0;
    ret->f50 = 0;
    ret->f54 = 0;
    ret->f58 = 0;
    ret->f5C = 0;
    ret->f60 = 0;
    return ret;
err1:
    crypto_free(ret);
err0:
    return 0;
}
