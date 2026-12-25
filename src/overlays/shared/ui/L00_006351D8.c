#include "common.h"

s32 func_L00_00631CD0(s32);
void func_L00_00635138();
s32 func_00699138(s32);
s32 func_0069DC48(s32);
s32 func_0069DC90();
s32 func_0069DE78(s32);
extern s32 D_0030E960[];
#define D_307B30 (D_0030E960[0])

/* Shows a player's map screen: shows the shared screen on first use, marks the player in the
   screen mask, then starts and queues the player's own screen on their GUI page. */
void func_L00_006351D8(s32 player) {
    s32 previous_context;

    if (D_307B30 == 0) {
        func_L00_00635138();
    }
    D_307B30 |= 1 << player;
    previous_context = func_0069DC90();
    func_0069DC48(player);
    func_00699138(func_L00_00631CD0(player));
    func_0069DE78(func_L00_00631CD0(player));
    func_0069DC48(previous_context);
}
