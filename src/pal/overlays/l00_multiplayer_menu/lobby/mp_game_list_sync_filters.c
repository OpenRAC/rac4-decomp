#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Ctx {
    u8 pad0[0x44];
    s32 x44;
    u8 pad48[0x1C];
    char *session_key;
} Ctx;

typedef struct Slot {
    u8 used;
    u8 pending;
    u8 pad2[0x2];
    s32 filter_handle;
    s32 x8;
    s32 xC;
    s32 x10;
} Slot;

typedef struct Req {
    u16 message_id;
    u8 pad2[0x13];
    char session_key[0x13];
    u8 pad28[0x8];
} Req;

extern Slot mp_game_setting_overrides[16];
extern u8 mp_lobby_request_reply_received;
extern u16 mp_game_list_filter_request_prefix[];
extern u8 mp_game_list_filter_reply[];
extern s32 mp_game_list_remove_filter(s32, s32);
extern s32 mp_game_list_add_filter(s32, s32, s32, s32, s32, s32 *);
extern char *libc_strcpy(char *, char *);
extern s32 net_send_request_1_52(void *, void *, s32);
extern void net_run_wait_update_callback_pal(void);

// slot sync
s32 mp_game_list_sync_filters(void) {
    Req r;
    s32 id;
    s32 ok;
    s32 i;
    s32 j;
    s32 k;

    ok = 1;
    id = ((Ctx *)mp_session_pal)->x44;
    for (j = 1; j < 16 && ok != 0; j++) {
        if (mp_game_setting_overrides[j].pending != 0) {
            ok = mp_game_list_remove_filter(id, mp_game_setting_overrides[j].filter_handle);
            if (ok != 0) {
                mp_game_setting_overrides[j].pending = 0;
            }
        }
    }
    i = 1;
    if (ok != 0) {
        for (; i < 16 && ok != 0; i++) {
            if (mp_game_setting_overrides[i].used != 0) {
                mp_game_setting_overrides[i].pending = mp_game_list_add_filter(id, i, mp_game_setting_overrides[i].xC, mp_game_setting_overrides[i].x10, mp_game_setting_overrides[i].x8, &mp_game_setting_overrides[i].filter_handle);
                ok = mp_game_setting_overrides[i].pending;
            }
        }
    }
    mp_lobby_request_reply_received = 0;
    r.message_id = mp_game_list_filter_request_prefix[0];
    libc_strcpy(r.session_key, ((Ctx *)mp_session_pal)->session_key);
    net_send_request_1_52(&r, mp_game_list_filter_reply, 0);
    for (k = 0; mp_lobby_request_reply_received == 0 && k < 200; k++) {
        net_run_wait_update_callback_pal();
    }
    return ok;
}
