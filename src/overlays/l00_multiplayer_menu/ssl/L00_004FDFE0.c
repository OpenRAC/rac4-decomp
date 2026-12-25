/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C21E0 */

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(void);
extern s32 func_L00_004FE0B0(void *, s32);

typedef struct {
    u8 pad0[0x94];
    u8 *f94;
    u8 pad98[0xAC - 0x98];
    void *fAC;
    u32 fB0;
} Type2;

typedef struct {
    u8 pad0[0x48];
    u8 *f48;
    u8 pad4C[0x54 - 0x4C];
    Type2 *f54;
    u8 pad58[0x110 - 0x58];
    u32 f110;
    s32 f114;
} Type1;

/* Prepare the connection buffers and set the current receive pointer. */
s32 func_L00_004FDFE0(Type1 *self)
{
    void *buffer;
    u32 length;
    u32 size;

    if (self->f54->f94 == 0 && func_L00_004FE0B0(self, self->f114) == 0) {
        goto failure;
    }
    if (self->f54->fAC == 0) {
        length = self->f110;
        if (length - 1 >= 0x4000) {
            self->f110 = 0x4000;
            length = 0x4000;
        }
        size = length + 0x39;
        buffer = ((void *(*)(u32))crypto_malloc)(size);
        if (buffer == 0) {
            goto failure;
        }
        self->f54->fAC = buffer;
        self->f54->fB0 = size;
    }
    self->f48 = self->f54->f94;
    return 1;

failure:
    ERR_put_error(20, 157, 33, 0, 0);
    return 0;
}
