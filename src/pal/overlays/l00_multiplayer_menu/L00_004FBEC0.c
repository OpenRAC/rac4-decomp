/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_dispatch.h"

extern s32 func_L00_004FE768(void);
extern PalMenuDispatchRecord *func_L00_004FE0C8(u8 *bytes);
extern PalMenuDispatchRecord *func_L00_004FEF10(u8 *bytes);

PalMenuDispatchRecord *func_L00_004FBEC0(u8 *bytes)
{
    PalMenuDispatchRecord query;
    PalMenuDispatchRecord *found;

    func_L00_004FE768();
    {
        s64 first = bytes[0];
        s64 middle = bytes[1];
        s64 last = bytes[2];
        first <<= 16;
        middle <<= 8;
        first |= last;
        middle |= 0x03000000;
        query.f08 = first | middle;
    }
    found = func_L00_004FEF10(bytes);
    if (found == NULL) {
        found = func_L00_004FE0C8(bytes);
    }
    return found;
}

s32 func_L00_004FF018(PalMenuDispatchRecord *record, u8 *destination)
{
    if (destination != NULL) {
        s64 key = record->f08;

        if ((key & ((s64)0xFF00 << 16)) != 0x03000000) {
            return 0;
        }
        destination[0] = key >> 8;
        destination[1] = key;
    }
    return 2;
}
