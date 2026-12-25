/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 buffer_record_release(s32, s32, s32, s32, s32, s32, s32, s32);

/* Pass the call on to `buffer_record_release` for the part of the object at offset 0x20. */
s32 func_L00_00548360(s32 object, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    return buffer_record_release(object + 0x20, a1, a2, a3, a4, a5, a6, a7);
}
