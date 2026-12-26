#include "common.h"
#include "names/game.h"

typedef struct Record {
    u8 unknown00[0x3C];
    s32 previous;
    s32 current;
} Record;

extern Record *challenge_def_get(s32 type);

/* Gives the words at +0x40 and +0x3C of the challenge record for cup index 0 to 4, or 0 and -1
   for other indices. */
void cup_get_unlock_requirement(s32 cup, s32 *current, s32 *previous)
{
    s32 index;
    Record *record;

    *current = 0;
    *previous = -1;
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
        record = challenge_def_get(cup);
        *current = record->current;
        *previous = record->previous;
    }
}
