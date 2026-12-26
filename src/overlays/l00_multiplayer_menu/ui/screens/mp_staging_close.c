/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void *mp_unread_message_icon_set(void *value);
void *mp_unread_message_label_set(void *value);
void mp_screen_close_widgets(void *object);
void mp_screen_release_resources(s32 object);
extern s8 mp_message_deferred_dispatch_enabled;
extern s8 mp_message_prompt_dispatch_enabled;

/* Closes the staging screen: clears the menu flags, restores the saved settings of the shared
   text entry widget and runs the common page shutdown. */
void mp_staging_close(void *screen)
{
    u8 *screen_bytes = (u8 *)screen;
    void *text_entry;

    mp_unread_message_icon_set(0);
    mp_unread_message_label_set(0);
    mp_message_prompt_dispatch_enabled = 0;
    mp_message_deferred_dispatch_enabled = 0;
    text_entry = *(void **)(screen_bytes + 0x740);
    (*(s32 (**)(void *))(*(u8 **)((u8 *)text_entry + 0x58) + 0x140))(text_entry);
    {
        u8 value = screen_bytes[0x744];
        (*(u8 **)(screen_bytes + 0x740))[0xA8] = value;
    }
    {
        u8 value = screen_bytes[0x745];
        (*(u8 **)(screen_bytes + 0x740))[0xA9] = value;
    }
    *(s32 *)(*(u8 **)(screen_bytes + 0x740) + 0x250) = *(s32 *)(screen_bytes + 0x748);
    *(s32 *)(*(u8 **)(screen_bytes + 0x740) + 0x254) = *(s32 *)(screen_bytes + 0x74C);
    mp_screen_close_widgets(screen);
    mp_screen_release_resources((s32)screen);
}
