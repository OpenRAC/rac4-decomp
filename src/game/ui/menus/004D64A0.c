#include "common.h"
#include "names/game.h"

/* Clears a field of the per-index record in D_31D100 and calls two functions with it. */
extern void func_00499CE0(s32);
extern s32 gui_context_current(void);
extern void func_00505D30(s32 arg0);
extern u8 D_31D100[];

/* Releases the screen object in slot 15 and the picture of the current player's results screen. */
void func_004D64A0(void) {
    u8 *page;

    page = D_31D100 + gui_context_current() * 0x528;
    func_00505D30(0xF);
    func_00499CE0(*(s32 *)(page + 8));
    *(s32 *)(page + 8) = 0;
}
