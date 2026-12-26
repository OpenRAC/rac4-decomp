#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x74];
    u16 f74;
} PartMoby;

/* Sets one bit in the +0x74 halfword of one of two objects and clears it in the other: index 0
   to 4 picks the first object, 5 to 7 the second. */
void shop_menu_show_bot_part(PartMoby *first, PartMoby *second, u32 index)
{
    if (index < 5) {
        first->f74 = 1U << index;
        second->f74 = 0;
    } else {
        index -= 5;
        if (index < 3) {
            first->f74 = 0;
            second->f74 = 1U << index;
        }
    }
}
