#include "pal/moby_class.h"
#include "names/pal/level_01.h"

extern u8 *moby_array;
extern u8 *moby_array_end;
extern void func_L01_00517700(u8 *moby, s32 arg0);

void func_L01_00517950(s32 arg0) {
    u8 *moby;

    moby = moby_array;
    if (moby < moby_array_end) {
        do {
            if (((PalMobyClassView *)moby)->classId == 0x26CA) {
                func_L01_00517700(moby, arg0);
            }
            moby += sizeof(PalMobyClassView);
        } while (moby < moby_array_end);
    }
}
