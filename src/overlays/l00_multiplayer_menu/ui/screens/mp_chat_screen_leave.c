#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 mp_message_deferred_dispatch_enabled;
extern void mp_unread_message_icon_set(s32);
extern void mp_unread_message_label_set(s32);
extern void mp_screen_close_widgets(u8 *);
extern void mp_screen_release_resources(u8 *);
u8 D_gp_a = 0;

/* Leaves the chat screen: unregisters the header widgets, gives the borrowed text entry widget
   its saved settings back and runs the page cleanup. */
void mp_chat_screen_leave(u8 *screen) {
    u8 *p;

    mp_message_deferred_dispatch_enabled = 0;
    D_gp_a = 0;
    mp_unread_message_icon_set(0);
    mp_unread_message_label_set(0);
    p = *(u8 **)(screen + 0x2870);
    (*(void (**)(u8 *))(*(u8 **)(p + 0x58) + 0x140))(p);
    *(u8 *)(*(u8 **)(screen + 0x2870) + 0x264) = 1;
    {
        u8 t = screen[0x2874];
        *(u8 *)(*(u8 **)(screen + 0x2870) + 0xA8) = t;
    }
    {
        u8 t = screen[0x2875];
        *(u8 *)(*(u8 **)(screen + 0x2870) + 0xA9) = t;
    }
    *(s32 *)(*(u8 **)(screen + 0x2870) + 0x250) = *(s32 *)(screen + 0x2878);
    *(s32 *)(*(u8 **)(screen + 0x2870) + 0x254) = *(s32 *)(screen + 0x287C);
    mp_screen_close_widgets(screen);
    mp_screen_release_resources(screen);
}
