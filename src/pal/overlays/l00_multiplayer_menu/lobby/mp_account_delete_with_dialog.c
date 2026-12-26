#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

u8 D_L00_00220A98 = 1;

extern s32 mp_account_delete(void *data, char *name, char *detail, void *argument, s32 option);
extern const char *text_get(s32 id);

/* Report a failed menu request when dialogs are enabled. */
s32 mp_account_delete_with_dialog(char *name, char *detail, void *argument, s32 option)
{
    struct Context *context = mp_menu_manager;
    s32 result = mp_account_delete(*(void **)((u8 *)mp_session_pal + 0x34), name, detail, argument, option);
    if (!result && D_L00_00220A98) {
        const char *label = text_get(0x12D3);
        mp_menu_show_message_box_pal(context, (s32)label, (s32)text_get(0x12D0), 4, 0, 0, 0.6f, 0);
    }
    return result;
}

typedef struct {
    u16 header;
    char data[0x13];
    char name[0x11];
    u8 tail[0x2A];
} MenuRecord;

extern u16 mp_join_by_name_request_prefix[];

extern char *libc_strcpy(char *, const char *);
extern s32 mp_session_lookup_and_join(char *, s32, char *, s32);
extern void func_L00_007367A8(u8 *);
extern s32 net_send_request_4_0a(char *);

s32 mp_session_join_by_name(const char *input, s32 option)
{
    char request[16];
    MenuRecord record;
    char *service = *(char **)((u8 *)mp_session_pal + 0x64);
    struct Context *ctx = mp_menu_manager;
    s32 result;
    s32 finished;

    libc_strcpy(request, input);
    do {
        result = mp_session_lookup_and_join(service, online_session_state_pal.pad261[0], request, option);
        finished = 1;
        if (result) {
            record.header = mp_join_by_name_request_prefix[0];
            libc_strcpy(record.name, *(char **)((u8 *)mp_session_pal + 0x64));
            func_L00_007367A8((u8 *)&record);
            net_send_request_4_0a((char *)&record);
        } else if (D_L00_00220A98) {
            const char *title = text_get(0x2ED6);
            const char *detail = text_get(0x130E);
            if (mp_menu_show_message_box_pal(ctx, (s32)title, (s32)detail, 24, NULL, 0, 0.6f, 0) == 8) {
                finished = 0;
            }
        }
    } while (finished == 0);
    return result;
}
