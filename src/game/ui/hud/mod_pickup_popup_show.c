#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void hud_queue_message(const char *, s32, s32), hud_popup_show_message_forward(s32, const char *);
extern char mod_pickup_popup_format[], hud_popup_message_text[];
extern s32 D_0022206C;
/* Shows a popup naming a mod that was picked up, then passes the first popup's slot and text to
   `hud_popup_show_message_forward`. */
void mod_pickup_popup_show(s16 name_text_id, s32 popup_slot, s32 duration)
{
    char message[128];
    const char *format;
    if (duration > 0 && name_text_id > 0 && popup_slot >= 0) {
        const char *heading;
        format = mod_pickup_popup_format;
        heading = text_get(0x2558);
        libc_sprintf(message, format, heading, text_get(name_text_id));
        hud_queue_message(message, popup_slot, duration);
    }
    hud_popup_show_message_forward(D_0022206C, hud_popup_message_text);
}
