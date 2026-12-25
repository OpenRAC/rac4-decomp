#include "common.h"
#include "names/levels.h"

/* Maps an SSL 2 protocol error code (1, 2, 4 or 6) to the library's reason code, returning 0xFD
   for any other value. */
s32 ssl2_error_reason(s32 error_code)
{
    switch (error_code) {
    case 1:
        return 0xCB;
    case 2:
        return 0xCA;
    case 4:
        return 0xC9;
    case 6:
        return 0xCC;
    default:
        return 0xFD;
    }
}
