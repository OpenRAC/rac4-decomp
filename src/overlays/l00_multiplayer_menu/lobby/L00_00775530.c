#include "common.h"

extern s32 func_L00_00775238(u8 *request);
extern s32 func_L00_00775320(u8 *request);
extern s32 func_L00_00775440(u8 *request);

/* Starts the operation the entry's flags ask for (0x200, 8 or 0x40). Returns 1 only when flag 2
   is the first one set. */
s32 func_L00_00775530(u8 *entry)
{
    s32 result = 0;
    u32 flags = *(u32 *)entry;
    if (flags & 0x200)
        func_L00_00775238(entry);
    else if (flags & 8)
        func_L00_00775320(entry);
    else if (flags & 2)
        result = 1;
    else if (flags & 0x40)
        func_L00_00775440(entry);
    return result;
}
