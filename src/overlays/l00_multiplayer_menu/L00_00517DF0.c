/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    void *ctx;
} CipherBio;
extern s32 func_L00_0051A4D0(void *, s32, s32, s32, s32);

/* Start the cipher of bio with a type, key, initial value and direction. Return zero. */
s32 func_L00_00517DF0(CipherBio *bio, s32 key, s32 iv, s32 type, s32 encrypt) {
    func_L00_0051A4D0(bio->ctx, type, encrypt, key, iv);
    return 0;
}
