/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x6A];
    u16 state_time;
    char _p6C[0x40];
    s32 vars;
};

s32 func_L00_005BC980(s32);
s32 func_L00_005F15B8();

/* Runs the moby's common update, advances its state timer (stopping at 0xFFFF) and updates the
   record at pvar 0x4A4. */
void func_L01_0050E338(Type1 *moby) {
    s32 vars;
    u16 state_time;

    vars = moby->vars;
    func_L00_005F15B8();
    state_time = moby->state_time;
    if (state_time <= 0xFFFEU) {
        moby->state_time = (u16) (state_time + 1);
    }
    func_L00_005BC980(vars + 0x4A4);
}
