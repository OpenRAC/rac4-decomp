/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 references;
} S;
extern void *crypto_malloc(s32);

/* RSA_new: Allocates an RSA key (0x30 bytes) with every part empty, its flags at +8 and +0x28 set
 * to 1 and the reference count set to 1. Returns the key (the allocation is not checked). */
S *func_L00_00547EC8(void) {
    S *rsa = crypto_malloc(sizeof(S));
    rsa->f0 = 0;
    rsa->f4 = 0;
    rsa->f8 = 1;
    rsa->fC = 0;
    rsa->f10 = 0;
    rsa->f14 = 0;
    rsa->f18 = 0;
    rsa->f1C = 0;
    rsa->f20 = 0;
    rsa->f24 = 0;
    rsa->f2C = 0;
    rsa->f28 = 1;
    rsa->references = 1;
    return rsa;
}
