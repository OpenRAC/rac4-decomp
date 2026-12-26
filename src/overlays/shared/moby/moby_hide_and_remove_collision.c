#include "common.h"
#include "names/levels.h"

typedef struct HiddenMoby HiddenMoby;
struct HiddenMoby {
    char _p0[0x34];
    u16 mode_flags;
    char _p36[0x62];
    s32 collision;
};

s32 func_00626818(void *, s32);


/* Removes the moby's collision, sets flag bits 0x41, clears bit 0x1000 and calls func_00626818
   with 1. */
void moby_hide_and_remove_collision(HiddenMoby *moby) {
    moby->collision = 0;
    moby->mode_flags = (u16) ((moby->mode_flags | 0x41) & 0xEFFF);
    func_00626818(moby, 1);
}
