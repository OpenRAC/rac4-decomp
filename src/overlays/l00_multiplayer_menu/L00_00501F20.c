/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
/* C adapted from rac3-decomp func_L39_004C6120 */

typedef struct Type1 Type1;
extern s32 func_L00_005017D8(Type1 *, s32, s32);
extern s32 func_L00_00516C48(void *arg0, s32 arg1, s32 arg2, s32 arg3);

typedef void (*Type3)(void *, s32, s32, s32);

typedef struct {
    u8 pad00[0x80];
    Type3 f80;
    s32 f84;
} Type2;

struct Type1 {
    u8 pad00[0x10];
    void *f10;
    u8 pad14[0x4];
    s32 f18;
    u8 pad1C[0xC4 - 0x1C];
    Type3 fC4;
    s32 fC8;
    u8 padCC[0xD4 - 0xCC];
    s32 fD4;
    s32 fD8;
    Type2 *fDC;
    s32 fE0;
};

/* Send the pending alert and notify the callback after a successful write. */
void func_L00_00501F20(Type1 *context)
{
    u8 buffer[3];
    u8 *cursor;
    s32 length;
    s32 written;
    Type3 callback = 0;
    s32 callbackArg = 0;

    length = context->fD4;
    context->fD4 = 0;
    cursor = buffer;
    *cursor++ = 0;
    *cursor++ = context->fD8 >> 8;
    *cursor++ = context->fD8;
    written = func_L00_005017D8(context, (s32)(cursor - length), length);
    if (written < 0) {
        context->fD4 = length;
        return;
    }
    if (written == context->fD4) {
        return;
    }
    context->fD4 = length - written;
    if (context->fE0 != 0) {
        context->f18 = 2;
        func_L00_00516C48(context->f10, 0xB, 0, 0);
        context->f18 = 1;
    }
    if (context->fC4 != 0) {
        callback = context->fC4;
        callbackArg = context->fC8;
    } else if (context->fDC->f80 != 0) {
        callback = context->fDC->f80;
        callbackArg = context->fDC->f84;
    }
    if (callback != 0) {
        callback(context, 0x4008, context->fD8, callbackArg);
    }
}
