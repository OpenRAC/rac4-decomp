/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s8 mp_message_deferred_dispatch_enabled[];
extern s8 mp_message_prompt_dispatch_enabled;
extern s32 mp_session[];
extern void mp_screen_close_widgets(void *arg0);

// Stores zero into the byte at 0x220A20 and 0x220A21, calls `mp_unread_message_label_set`(0)
// and `mp_unread_message_icon_set`(0), zeroes a byte of a sub-object of `mp_session`, then
// calls `mp_screen_close_widgets` and func_0071BE80 with its own argument.
void game_list_menu_close(s32 arg0) {
    u8 *base;

    mp_message_deferred_dispatch_enabled[0] = 0;
    mp_message_prompt_dispatch_enabled = 0;
    mp_unread_message_label_set((void *)0);
    mp_unread_message_icon_set((void *)0);
    base = *(s32 *)((u8 *)mp_session[0] + 0x44);
    base[0x14] = 0;
    mp_screen_close_widgets((void *)arg0);
    func_0071BE80(arg0);
}
