/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_memset(void *, s32, s32);
extern void func_L00_0051B938(void *);
extern void md5_context_update(void *, s32, s32);
extern void md5_final(void *, void *);
extern u8 D_00477188[];
/* Hashes a buffer in one call into the given output, or a static one when none is given, then
   wipes the context. Returns the output. */
u8 *digest_buffer_oneshot(s32 data, s32 length, u8 *output) {
    u8 *result = output;
    u8 frame[0x5C];
    if (result == 0) result = D_00477188;
    func_L00_0051B938(frame);
    md5_context_update(frame, data, length);
    md5_final(result, frame);
    libc_memset(frame, 0, 0x5C);
    return result;
}
