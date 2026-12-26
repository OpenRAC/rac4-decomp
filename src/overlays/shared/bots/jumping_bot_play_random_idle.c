#include "common.h"
#include "names/levels.h"



s32 func_0058FF08(s32);
void func_00591BD8(u8 *, s32, s32);


/* Sets the bot to state 4 or 5 depending on a random draw. */
void jumping_bot_play_random_idle(s32 moby) {
    if (func_0058FF08(5) == 0) {
        func_00591BD8((u8 *)moby, 4, -1);
        return;
    }
    func_00591BD8((u8 *)moby, 5, -1);
}
