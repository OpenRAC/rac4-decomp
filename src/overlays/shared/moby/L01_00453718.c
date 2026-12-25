#include "common.h"

typedef struct HiddenMoby HiddenMoby;
struct HiddenMoby {
    char _p0[0x34];
    u16 f34;
    char _p36[0x62];
    s32 f98;
};

s32 func_00626818(void *, s32);


/* Removes the moby's collision, sets flag bits 0x41, clears bit 0x1000 and calls func_00626818
   with 1. */
void func_L01_00453718(HiddenMoby *moby) {
    moby->f98 = 0;
    moby->f34 = (u16) ((moby->f34 | 0x41) & 0xEFFF);
    func_00626818(moby, 1);
}
