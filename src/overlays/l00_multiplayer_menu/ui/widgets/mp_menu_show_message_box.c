#include "common.h"
#include "names/levels.h"

extern void func_0072A128(void *);
extern void func_0072A150(void *, s32);
extern s32 func_0072A928(void *);
extern void mp_menu_run_modal_page(void *arg0, s32 arg1, s32 arg2);
extern void mp_button_prompt_screen_set_options(void *, s32, s32, f32);

/* Sets up the message box at +0x90 with the given text and settings, runs menu page 0xB modally
   until the poll answers, and returns the box's result. Returns 0 when there is no box. */
s32 mp_menu_show_message_box(void *menu, s32 arg1, s32 text, s32 arg3, s32 poll, s32 arg5, s32 arg6, f32 arg7) {
    u8 *box = *(u8 **)((u8 *)menu + 0x90);

    if (box != 0) {
        func_0072A128(box);
        func_0072A150(box, text);
        mp_button_prompt_screen_set_options(box, arg3, arg6, arg7);
        *(s8 *)(box + 0x269) = arg5;
        mp_menu_run_modal_page(menu, 0xB, poll);
        return func_0072A928(box);
    }
    return 0;
}
