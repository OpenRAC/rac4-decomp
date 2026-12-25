/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

s32 func_0047F768(s32, s32);
s32 func_0049EF30(s32);
extern s32 D_0021DDB4_[];
#define D_0021DDB4 (D_0021DDB4_[0])

/* Stops channel 4 and, when the menu mode is 4, closes the overlay. */
void func_0045C630(void) {
    func_0049EF30(4);
    if (game_state == 4) {
        func_0047F768(0, 0);
    }
}
