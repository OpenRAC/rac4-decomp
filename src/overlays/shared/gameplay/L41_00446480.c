#include "common.h"

/* Returns 1 when the class id is 0x1B0C, 0x1BDD or 0x1BDE. */
s32 func_L41_00446480(s32 class_id)
{
    s32 matches = 0;
    switch (class_id) {
    case 0x1B0C:
    case 0x1BDD:
    case 0x1BDE:
        matches = 1;
        break;
    }
    return matches;
}
