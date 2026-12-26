#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_L00_005C9F50(s32);
extern char mp_unread_message_label_saved_text[];
s32 mp_message_queue_head = 0;
s32 mp_unread_blink_frame = 0;
void *mp_unread_message_icon = 0;
void *mp_unread_message_label = 0;

/* Steps a 30-slot counter, then drives the two owner objects' vtable hooks with a mode value or `mp_unread_message_label_saved_text`. */
void mp_unread_message_blink_update(void) {
    s32 temp_v0;
    void *temp_s0;

    temp_v0 = mp_unread_blink_frame + 1;
    mp_unread_blink_frame = temp_v0;
    if (temp_v0 >= 0x1E) {
        mp_unread_blink_frame = 0;
    }
    if (mp_unread_message_icon != 0) {
        if (mp_message_queue_head != 0) {
            if ((u32)mp_unread_blink_frame < 0xF) {
                (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)mp_unread_message_icon + 0x58) + 0x20))(mp_unread_message_icon, 2, 0);
                (*(void (**)(void *, s32))((u8 *)*(void **)((u8 *)mp_unread_message_icon + 0x58) + 0x64))(mp_unread_message_icon, 0x70B6AB9E);
            } else {
                (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)mp_unread_message_icon + 0x58) + 0x20))(mp_unread_message_icon, 2, 0);
                (*(void (**)(void *, s32))((u8 *)*(void **)((u8 *)mp_unread_message_icon + 0x58) + 0x64))(mp_unread_message_icon, 0x80404040);
            }
        } else {
            (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)mp_unread_message_icon + 0x58) + 0x20))(mp_unread_message_icon, 1, 0);
        }
    }
    if (mp_unread_message_label != 0) {
        if (mp_message_queue_head != 0) {
            temp_s0 = *(void **)((u8 *)mp_unread_message_label + 0x58);
            (*(void (**)(void *, s32))((u8 *)temp_s0 + 0xE8))(mp_unread_message_label, func_L00_005C9F50(0x33B9));
            (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)mp_unread_message_label + 0x58) + 0x20))(mp_unread_message_label, 2, 0);
        } else {
            (*(void (**)(void *, char *))((u8 *)*(void **)((u8 *)mp_unread_message_label + 0x58) + 0xE8))(mp_unread_message_label, mp_unread_message_label_saved_text);
        }
    }
}
