#include "common.h"

/* Returns the number of challenges listed for set value: 3 for set 2, 2 for sets 0, 1, 3 and 4,
   and 0 otherwise. */
s32 func_004C0F78(u32 set)
{
    s32 result = 0;
    switch (set) {
    case 2:
        result = 3;
        break;
    case 0:
    case 1:
    case 3:
    case 4:
        result = 2;
        break;
    }
    return result;
}
