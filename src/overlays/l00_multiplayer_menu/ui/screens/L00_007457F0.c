#include "common.h"
#include "names/level_00.h"

extern void func_0015E718();
extern s32 func_L00_0071B550();
extern s32 func_L00_007647B0(s32 identifier);
extern void func_L00_0076F280(void *);
extern s32 mp_session;
extern s32 *mp_menu_manager;

/* Handles input on the results screen. Back leaves for screen 0x17 after shutting down the
   match; other buttons go to the base menu handler. Returns 1 when the event is used up. */
s32 func_L00_007457F0(s32 menu, s32 button) {
    s32 temp_s1;
    s32 next_screen;
    s32 handled;
    s32 *context;

    context = mp_menu_manager;
    handled = 0;
    next_screen = 0x18;
    temp_s1 = ((s32 *)mp_session)[18];
    if (button == 5) {
        next_screen = 0x17;
        handled = 1;
    }
    if (next_screen != 0x18) {
        func_0015E718();
        func_L00_0076F280((void *)temp_s1);
        func_L00_007647B0(0x13);
        context[70] = next_screen;
        handled = 1;
    }
    if (handled == 0) {
        handled = func_L00_0071B550(menu, button);
    }
    return handled;
}
