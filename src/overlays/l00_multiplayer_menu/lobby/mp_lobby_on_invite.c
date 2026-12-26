#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 libc_sscanf(void *p, const char *fmt, ...);
extern s32 func_L00_005C9F50(s32);
extern s32 mp_message_send(void *);
extern void mp_lobby_join_player(s32, s32);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern void mp_lobby_must_abort(void);
extern char mp_lobby_id_format[];
extern s32 mp_lobby_invite_reply_format[];
extern void *mp_menu_manager;
extern s32 mp_session;
extern s32 mp_lobby_slots[];
extern s32 mp_lobby_invite_reply_message_type[];
s32 mp_lobby_id = 0;
u8 mp_lobby_invite_queued = 0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} NetMessage;

/* Handles a lobby invitation: asks the player to accept it and, if already in another lobby,
   answers with our name. Returns the menu action code. */
s32 mp_lobby_on_invite(s32 event, NetMessage *message) {
    u8 sp[0x2A0];
    s32 sp2A0;
    u8 *rec;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_s2;
    s32 temp_s3;
    s32 var_v0;

    temp_s3 = (s32)mp_menu_manager;
    temp_a3 = *(s32 *)((u8 *)mp_session + 0x34);
    if (event == 1) {
        if (libc_sscanf(message->f1B, mp_lobby_id_format, &sp2A0, temp_a3) == 1) {
            temp_s2 = message->f8;
            libc_sprintf((s8 *)sp, (s8 *)func_L00_005C9F50(0x340A), message->fC);
            if (mp_menu_show_message_box((void *)temp_s3, func_L00_005C9F50(0x33FE), (s32)sp, 3, (s32)mp_lobby_must_abort, 0, 0, 0.6f) == 1) {
                mp_lobby_join_player(temp_s2, sp2A0);
                mp_lobby_invite_queued = 0;
                return 2;
            }
            mp_lobby_invite_queued = 0;
            return 2;
        }
        mp_lobby_invite_queued = 0;
        return 2;
    }
    if (event == 0) {
        return 1;
    }
    temp_a1 = mp_lobby_slots[0];
    var_v0 = 1;
    if (~temp_a1 == 0) {
        var_v0 = 0;
    }
    if (var_v0 != 0) {
        temp_a0 = message->f8;
        if (temp_a0 != temp_a1) {
            rec = sp + 0x100;
            *(s32 *)(sp + 0x108) = temp_a0;
            *(s32 *)(sp + 0x100) = mp_lobby_invite_reply_message_type[0];
            *(s32 *)(sp + 0x104) = 1;
            libc_sprintf((s8 *)(sp + 0x11B), (s8 *)mp_lobby_invite_reply_format, mp_lobby_id, temp_a3 + 4);
            mp_message_send(rec);
        }
        return 2;
    }
    if (mp_lobby_invite_queued != 0) {
        return 1;
    }
    mp_lobby_invite_queued = 1;
    return 0;
}
