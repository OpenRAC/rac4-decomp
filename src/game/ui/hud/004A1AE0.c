/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/game_data.h"



s32 func_004A1A78();
void func_00501498(s32);
s32 func_00505C90(s32);
extern s32 card_check_state;
extern s32 D_0021F65C;


/* Opens the screen from func_004A1A78 and starts its memory card check at state 1. */
s32 func_004A1AE0(void) {
    s32 result;
    func_00501498(func_004A1A78());
    result = func_00505C90(func_004A1A78());
    D_0021F65C = 0;
    card_check_state = 1;
    return result;
}
