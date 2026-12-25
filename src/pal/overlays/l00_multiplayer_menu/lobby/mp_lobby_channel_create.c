#include "common.h"
#include "pal/dialog_71d890.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct PalMenuRequestText {
    char text[0x40];
    char detail[0x20];
    s32 f60;
    s32 kind;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} PalMenuRequestText;

struct Session { char pad[0x60]; u8 *f60; };

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern const char *func_0045E850(s32);
extern s32 func_L00_0077C8F8(u8 *st, PalMenuRequestText *info, s32 *out);
extern int func_L00_0077CB80(void *, int, char *, int);
extern struct Context *mp_menu_manager;
extern struct Session *D_002234A4;
extern s32 mp_lobby_slots[];
extern s8 D_004B79D0[];
extern char D_00220C70[];
extern u8 D_00220AD0;
extern u8 mp_chat_log_wrapped;
extern s32 mp_chat_log_next;
s32 mp_lobby_id = 0;
s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_channel_id = 0;
s32 mp_lobby_destination_channel = 0;
s32 mp_lobby_destination_game = 0;

static inline u8 swap_00220AD0(u8 value)
{
    u8 old = D_00220AD0;
    D_00220AD0 = value;
    return old;
}

/* Creates and then joins a chat channel for the lobby, retrying with dialogs, and records it as
   the destination. Returns 0 if the player gives up. */
s32 mp_lobby_channel_create(void)
{
    PalMenuRequestText request;
    u8 *channel_service = D_002234A4->f60;
    struct Context *ctx = mp_menu_manager;
    s32 result = 1;
    s32 done;
    u8 saved;
    const char *title;
    const char *detail;

    request.kind = 8;
    request.f60 = 0x14;
    request.detail[0] = 0;
    libc_sprintf((s8 *)request.text, D_004B79D0, mp_lobby_slots[0], mp_lobby_id);
    saved = swap_00220AD0(0);
    do {
        done = func_L00_0077C8F8(channel_service, &request, &mp_lobby_channel_id);
        if (done != 0)
            break;
        if (mp_lobby_channel_id != -1) {
            done = 1;
        } else {
            title = func_0045E850(0x2ED6);
            detail = func_0045E850(0x33FA);
            if (func_L00_0071D890(ctx, (s32)title, (s32)detail, 0x18, func_L00_0071DD50, 0, 0.6f, 0) == 0x10) {
                done = 1;
                result = 0;
            }
        }
    } while (done == 0);
    if (result) {
        channel_service[0x168] = 0;
        mp_chat_log_wrapped = 0;
        mp_chat_log_next = 0;
        do {
            done = func_L00_0077CB80(channel_service, mp_lobby_channel_id, D_00220C70, 1);
            if (done != 0)
                break;
            title = func_0045E850(0x2ED6);
            detail = func_0045E850(0x3400);
            if (func_L00_0071D890(ctx, (s32)title, (s32)detail, 0x18, func_L00_0071DD50, 0, 0.6f, 0) == 0x10) {
                done = 1;
                result = 0;
            }
        } while (done == 0);
        if (result) {
            mp_lobby_destination_game = -1;
            mp_lobby_destination_channel = mp_lobby_channel_id;
            mp_lobby_destination_kind = 1;
        }
    }
    D_00220AD0 = saved;
    return result;
}
