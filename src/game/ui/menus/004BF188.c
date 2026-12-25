#include "common.h"

typedef struct Item {
    u8 prefix[0x38];
    s32 value;
} Item;

extern Item *func_0054A998(s32 type);

/* Returns the word at +0x38 of the challenge record (2 to 6) for cup index 0 to 4, or 0 for
   other indices. */
s32 func_004BF188(s32 cup)
{
    s32 index;
    s32 result = 0;

    index = cup;
    cup = -1;
    switch (index) {
    case 0:
        cup = 2;
        break;
    case 1:
        cup = 3;
        break;
    case 2:
        cup = 4;
        break;
    case 3:
        cup = 5;
        break;
    case 4:
        cup = 6;
        break;
    }
    if (cup != -1) {
        result = func_0054A998(cup)->value;
    }
    return result;
}
