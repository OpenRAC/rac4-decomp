#include "common.h"
#include "names/levels.h"

/* Maps a mod index 0 to 3 to the mod numbers 1, 3, 7 and 5; returns 0 for other values. */
s32 weapon_pad_mod_from_index(s32 index)
{
    switch (index) {
    case 0:
        return 1;
    case 1:
        return 3;
    case 2:
        return 7;
    case 3:
        return 5;
    }
    return 0;
}
