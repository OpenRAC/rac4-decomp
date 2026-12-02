/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 368 / disc 372. Flushes the final block, checks the repeated trailing byte and copies the remaining data. Saved registers and loop branches differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00540F90.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00540F90
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00540F90.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 368 / disc 376. */
#include "common.h"

typedef struct {
    s32 f0;
    s32 blockSize;
} PalBlockMethods;

typedef struct {
    PalBlockMethods *methods;
    s32 f04;
    s32 pending;
    u8 pad0C[0x40];
    u8 buffer[1];
} PalBlockBuffer;

extern void func_L00_0051A4D0(u8 *, s32, s32 *, u8 *, s32);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

s32 func_L00_00540F90(PalBlockBuffer *context, u8 *output, s32 *length)
{
    s32 written;
    s32 size;
    s32 i;
    u8 *tail;
    u8 *buffer;

    *length = 0;
    size = context->methods->blockSize;
    if (size < 2) {
        return 1;
    }
    if (context->pending != size) {
        func_L00_004F89C8(6, 0x6F, 0x79, 0, 0);
        return 0;
    }
    buffer = context->buffer;
    func_L00_0051A4D0((u8 *)context, (s32)buffer, &written, buffer, 0);
    if (written != size) {
        return 0;
    }
    tail = buffer + size - 1;
    written = *tail;
    if (size < written) {
        func_L00_004F89C8(6, 0x6F, 0x74, 0, 0);
        return 0;
    }
    for (i = 0; i < written; i++) {
        if (*tail-- != written) {
            func_L00_004F89C8(6, 0x6F, 0x74, 0, 0);
            return 0;
        }
    }
    written = context->methods->blockSize - written;
    for (i = 0; i < written; i++) {
        output[i] = buffer[i];
    }
    *length = written;
    return 1;
}
