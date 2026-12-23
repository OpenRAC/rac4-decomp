/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_00533220(s32, s32, s32, s32, s32, s32, s32, s32);

/* Pass the call on to func_L00_00533220 for the part of the object at offset 0x20. */
s32 func_L00_00548360(s32 object, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    return func_L00_00533220(object + 0x20, a1, a2, a3, a4, a5, a6, a7);
}
