#include "common.h"
#include "names/levels.h"

/* Maps a key type or one of its aliases to the RSA (6), DSA (0x74) or DH (0x1C) id, or 0 if
   unknown. */
s32 evp_pkey_type(s32 type)
{
    switch (type) {
    case 6:
    case 0x13:
        return 6;
    case 0x42:
    case 0x43:
    case 0x46:
    case 0x71:
    case 0x74:
        return 0x74;
    case 0x1C:
        return 0x1C;
    default:
        return 0;
    }
}
