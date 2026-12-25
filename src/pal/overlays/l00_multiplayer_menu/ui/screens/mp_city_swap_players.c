#include "common.h"
#include "names/pal/levels.h"
typedef struct Record {
    u32 words[35];
} Record;
/* Swaps two 140-byte player detail records. */
void mp_city_swap_players(Record *left, Record *right)
{
    Record temporary = *left;
    *left = *right;
    *right = temporary;
}
