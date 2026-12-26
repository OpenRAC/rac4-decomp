#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void *mp_menu_manager;
extern s32 mp_session;
extern s32 mp_private_chat_message_type;
extern void text_to_utf8_n_mp(s32 a0, s32 a1, s32 a2);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 mp_message_send(void *);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern s32 mp_menu_play_sound(s32 identifier);
extern s32 mp_news_check_text(u8 *arg0, u8 *arg1, s32 arg2);

typedef struct {
    s32 message_type;
    s32 f4;
    s32 target_id;
    char fC[0xF];
    char body[0x185];
} NetMessage;

/* Checks the text with the messaging service and, if accepted, sends it to the target (up to
   0x180 bytes), showing a wait box and retrying until it goes through or the box is dismissed
   with 0x10; a rejected text gets an error box instead. Plays sound 0xC3 after a successful
   send. */
void mp_private_message_send(s32 target_id, s32 text) {
    NetMessage message;
    s32 s0;
    s32 s1;
    s32 s2;
    s32 s3;
    s32 s4;

    s3 = (s32)mp_menu_manager;
    s2 = mp_news_check_text((u8 *)*(s32 *)((u8 *)mp_session + 0x68), (u8 *)text, 0);
    if (s2 != 0) {
        message.target_id = target_id;
        message.f4 = 1;
        message.message_type = mp_private_chat_message_type;
        text_to_utf8_n_mp((s32)message.body, text, 0x180);
        s1 = 0;
        message.body[0x17F] = 0;
        s4 = 1;
        do {
            s2 = mp_message_send(&message);
            if (s2 == 0) {
                s0 = func_L00_005C9F50(0x2ED6);
                if ((mp_menu_show_message_box((void *)s3, s0, func_L00_005C9F50(0x3430), 0x18, 0, 0, 0, 0.6f) ^ 0x10) == 0) {
                    s1 = s4;
                }
            } else {
                s1 = 1;
            }
        } while (s1 == 0);
    } else {
        s0 = func_L00_005C9F50(0x3114);
        mp_menu_show_message_box((void *)s3, s0, func_L00_005C9F50(0x3115), 4, 0, 0, 0, 0.6f);
    }
    if (s2 != 0) {
        mp_menu_play_sound(0xC3);
    }
}
