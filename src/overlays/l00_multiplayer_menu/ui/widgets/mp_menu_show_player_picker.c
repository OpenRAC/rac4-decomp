#include "common.h"
#include "names/levels.h"

extern void func_00739B20(void *);
extern void mp_menu_run_modal_page(void *arg0, s32 arg1, s32 arg2);

/* Resets the object at +0xA8, stores its mode byte and two floats, runs menu page 0x11 modally
   with the given poll and returns the object's field +0x264, or -1 when there is no object. */
s32 mp_menu_show_player_picker(void *menu, s32 arg1, s32 mode, s32 poll, f32 arg4, f32 arg5) {
    u8 *popup = *(u8 **)((u8 *)menu + 0xA8);

    if (popup != 0) {
        func_00739B20(popup);
        *(s8 *)(popup + 0x26C) = mode;
        *(f32 *)(popup + 0xE64) = arg4;
        *(f32 *)(popup + 0xE68) = arg5;
        mp_menu_run_modal_page(menu, 0x11, poll);
        return *(s32 *)(popup + 0x264);
    }
    return -1;
}
