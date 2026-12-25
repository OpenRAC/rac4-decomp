/* cflags: -G0 */
#include "common.h"

extern s32 func_0011D9A8(void *, const char *, ...);
extern const char D_L00_002218B8[];

/* Parses a tag string into a record index and a serial number. */
s32 func_L00_00772EE0(void *a0, s32 a1, s32 a2)
{
    return func_0011D9A8(a0, D_L00_002218B8, a1, a2);
}
