/* cflags: -mno-split-addresses */
#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"

#include "pal/multiplayer_menu.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern u8 D_L00_00220A98;
extern const char *text_get(s32);
extern s32 mp_dns_resolve_host(void *, s32);
extern s32 mp_session_connect_server(void *, void *, s32);

/* Converts the input, sends it through `mp_session_connect_server` and asks in a message box whether to
   retry while that fails. Shows another message when the input cannot be converted. Returns the
   last result. */
s32 mp_session_connect_by_name(s32 index, s32 option) {
    u8 request[16];
    void *service = *(void **)((u8 *)mp_session_pal + 0x64);
    struct Context *ctx = mp_menu_manager;
    s32 result;
    s32 finished;
    const char *title;
    const char *detail;

    result = mp_dns_resolve_host(request, index);
    if (result) {
        do {
            result = mp_session_connect_server(service, request, option);
            finished = 1;
            if (!result && D_L00_00220A98) {
                title = text_get(0x2ED6);
                detail = text_get(0x130E);
                if (mp_menu_show_message_box_pal(ctx, (s32)title, (s32)detail, 24, NULL, 0, 0.6f, 0) == 8) {
                    finished = 0;
                }
            }
        } while (finished == 0);
    } else {
        title = text_get(0x2ED6);
        detail = text_get(0x118F);
        mp_menu_show_message_box_pal(ctx, (s32)title, (s32)detail, 4, NULL, 0, 0.6f, 0);
    }
    return result;
}
