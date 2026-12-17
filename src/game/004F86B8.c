#include "common.h"

s32 D_002209DC = 0;

/* Returns the group (1 to 3) of the current kind D_002209DC, or 0. */
s32 func_004F86B8(void)
{
    switch (D_002209DC) {
    case 1:
    case 2:
        return 1;
    case 3:
    case 4:
        return 2;
    case 5:
    case 11:
    case 16:
        return 3;
    }
    return 0;
}
