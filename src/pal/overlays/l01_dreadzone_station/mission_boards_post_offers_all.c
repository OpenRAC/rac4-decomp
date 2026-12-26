#include "pal/moby_class.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 *moby_array;
extern u8 *moby_array_end;
extern void mission_board_post_offers(u8 *moby, s32 arg0);

void mission_boards_post_offers_all(s32 arg0) {
    u8 *moby;

    moby = moby_array;
    if (moby < moby_array_end) {
        do {
            if (((PalMobyClassView *)moby)->classId == 0x26CA) {
                mission_board_post_offers(moby, arg0);
            }
            moby += sizeof(PalMobyClassView);
        } while (moby < moby_array_end);
    }
}
