#include "common.h"
#include "names/game.h"

typedef struct Item {
    u8 prefix[0x38];
    s32 value;
} Item;

extern Item *challenge_def_get(s32 type);

/* Returns the word at +0x38 of the challenge record (2 to 6) for cup index 0 to 4, or 0 for
   other indices. */
s32 cup_get_entry_fee(s32 cup)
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
        result = challenge_def_get(cup)->value;
    }
    return result;
}
