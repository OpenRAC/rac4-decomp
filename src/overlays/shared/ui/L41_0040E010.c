#include "common.h"

extern s32 func_00540020(s32);
extern void func_L00_0069D028(s32, s32);
extern s32 func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern void func_L41_0040DCA0(s32, s32);
extern s32 D_00381550[];
s32 D_002212B0[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};
static inline s32 push_ctx(s32 c) {
    s32 old = func_L00_0069DC90();
    func_L00_0069DC48(c);
    return old;
}
/* Hides the player's four-button command menu (probably the D-pad menu): the root element,
   element 0xA0001 and the four buttons, then clears its state. */
void func_L41_0040E010(s32 player) {
    s32 previous_context = push_ctx(player);
    s32 screen_index;
    s32 i;
    screen_index = func_00540020(player);
    func_L00_0069D028(D_00381550[screen_index], 0);
    func_L00_0069D028(0xA0001, 0);
    for (i = 0; i < 4; i++) {
        func_L00_0069D028(D_00381550[screen_index] + D_002212B0[i], 0);
    }
    func_L41_0040DCA0(player, 0);
    func_L00_0069DC48(previous_context);
}
