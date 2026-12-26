/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/levels.h"

extern void mp_menu_run_modal_page(void *arg0, s32 arg1, s32 arg2);
extern void mp_text_entry_set_prompt(void *);
extern void mp_text_entry_set_initial_text(void *, s32);
extern void mp_text_entry_set_keyboard_type(void *, s32);
extern void mp_text_entry_set_connection_check(void *, s32);
extern s32 mp_text_entry_get_result(void *);

s32 mp_menu_show_text_entry(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8) STACK_ARGS;

/* Sets up the text entry screen at +0x100 (maximum length clamped to 199, keyboard type and two
   flags), runs menu page 0x27 modally with the given poll and returns the screen's result, or 0
   when there is no screen. */
s32 mp_menu_show_text_entry(void *menu, s32 arg1, s32 destination, s32 arg3, s32 max_length, s32 keyboard_type, s32 check_connection, s32 poll, u8 flag_278) {
    u8 *entry = *(u8 **)((u8 *)menu + 0x100);
    s32 last_index;
    u8 saved_flag;

    if (entry != 0) {
        mp_text_entry_set_prompt(entry);
        mp_text_entry_set_initial_text(entry, destination);
        mp_text_entry_set_keyboard_type(entry, keyboard_type);
        last_index = max_length - 1;
        *(s32 *)(entry + 0x358) = last_index < 200 ? last_index : 199;
        mp_text_entry_set_connection_check(entry, check_connection);
        saved_flag = *(entry + 0x278);
        *(entry + 0x278) = flag_278;
        mp_menu_run_modal_page(menu, 0x27, poll);
        *(entry + 0x278) = saved_flag;
        return mp_text_entry_get_result(entry);
    }
    return 0;
}
