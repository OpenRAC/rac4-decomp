/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct PalEncodedValue PalEncodedValue;

extern PalEncodedValue *func_L00_005461B0(PalEncodedValue **, u8 **, s64, u64);

PalEncodedValue *func_L00_005522F0(PalEncodedValue **out, u8 **input, s64 limit)
{
    return func_L00_005461B0(out, input, limit, 0x1D16);
}

s32 func_L00_00552310(s32 bufferAddress, s32 capacity, s8 *prompt, s32 verify)
{
    return -1;
}
