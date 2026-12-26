#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct MpServerReply {
    u8 pad00[4];
    u8 result_code;
    u8 pad05[3];
    s32 state;
} MpServerReply;

typedef struct MpMenuManager {
    u8 pad00[0x118];
    s32 pending_page;
} MpMenuManager;

extern char mp_server_message_blank_title[];
extern char mp_server_message_text[];
extern s32 libc_strlen(const char *);
extern const char *text_get(s32);
extern void text_to_utf8_n_mp(s32, s32, s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);

/* Shows a server message box: copies the reply text (at most 0x3FF characters) when state +8 is
   2, replaces it with a stock string for codes 1 to 3, and for codes 2 and up also requests page
   0x1F. */
void mp_menu_show_server_message(MpMenuManager *menu, MpServerReply *reply, const char *text) {
    s32 text_id;
    const char *message;

    if (reply->state != 2) {
        message = text;
        goto choose;
    }
    {
        s32 length = libc_strlen(text);
        char *buffer = mp_server_message_text;

        if (length >= 0x400) {
            length = 0x3FF;
        }

        text_to_utf8_n_mp((s32)buffer, (s32)text, length);
        message = buffer;
    }

choose:
    switch (reply->result_code) {
        case 1:
            text_id = 0x1B91;
            break;
        case 2:
            text_id = 0x1B92;
            break;
        case 3:
            text_id = 0x1B93;
            break;
        default:
            goto render;
    }
    message = text_get(text_id);

render:
    mp_menu_show_message_box(menu, (s32)mp_server_message_blank_title, (s32)message, 4, 0, 1, 0, 1.0f);
    if (reply->result_code >= 2) {
        menu->pending_page = 0x1F;
    }
}
