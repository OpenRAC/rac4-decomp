#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/request_761c88.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_private_chat_message_type;

extern s32 mp_menu_play_sound(s32 identifier);
extern const char *text_get(s32 id);
extern s32 mp_news_check_text_pal(void *state, char *text, s32 option);
extern void text_to_utf8_n_mp_pal(char *dst, char *src, s32 n);
extern s32 mp_message_send(PalRequest761C88 *);

/* Checks the text with the messaging service and, if accepted, sends it to the target (up to
   0x180 bytes), showing a wait box and retrying until it goes through or the box is dismissed
   with 0x10; a rejected text gets an error box instead. Plays sound 0xC3 after a successful
   send. */
void mp_private_message_send(s32 value, char *text)
{
    PalRequest761C88 request;
    struct Context *context = mp_menu_manager;
    s32 result = mp_news_check_text_pal(*(void **)((u8 *)mp_session_pal + 0x68), text, 0);

    if (result != 0) {
        s32 finished;
        request.word_08 = value;
        request.word_04 = 1;
        request.word_00 = mp_private_chat_message_type;
        text_to_utf8_n_mp_pal(request.text_1b, text, 0x180);
        request.text_1b[383] = 0;
        finished = 0;
        do {
            result = mp_message_send(&request);
            if (result == 0) {
                const char *label = text_get(0x2ED6);
                if (mp_menu_show_message_box_pal(context, (s32)label, (s32)text_get(0x3430), 24, 0, 0, 0.6f, 0) == 16) {
                    finished = 1;
                }
            } else {
                finished = 1;
            }
        } while (!finished);
    } else {
        const char *label = text_get(0x3114);
        mp_menu_show_message_box_pal(context, (s32)label, (s32)text_get(0x3115), 4, 0, 0, 0.6f, 0);
    }
    if (result) {
        mp_menu_play_sound(0xC3);
    }
}
