#include "common.h"
#include "names/levels.h"

extern void *crypto_malloc(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} PublicKey;

// Allocates 0x18 bytes and sets its words to 0, 1, 1, 0 and 0 (at 0, 8, 0x10, 0xC and 0x14); when the allocation fails, calls `ERR_put_error` and returns NULL.
PublicKey *evp_pkey_new(void) {
    PublicKey *temp_v0;

    temp_v0 = crypto_malloc(0x18);
    if (temp_v0 != 0) {
        temp_v0->f0 = 0;
        temp_v0->f8 = 1;
        temp_v0->f10 = 1;
        temp_v0->fC = 0;
        temp_v0->f14 = 0;
        return temp_v0;
    }
    ERR_put_error(6, 0x6B, 0x21, 0, 0);
    return 0;
}
