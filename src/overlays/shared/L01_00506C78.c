/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x6A];
    u16 state_time;
};

s32 func_L00_005FC990(void *);
s32 func_L01_00506E90();

/* Unless the moby is in mode 2 state 0x11, advances its state timer (stopping at 0xFFFF) and
   runs its update. */
void func_L01_00506C78(Type1 *moby) {
    u16 state_time;

    if (func_L01_00506E90() == 0) {
        state_time = moby->state_time;
        if (state_time <= 0xFFFEU) {
            moby->state_time = (u16) (state_time + 1);
        }
        func_L00_005FC990(moby);
    }
}
