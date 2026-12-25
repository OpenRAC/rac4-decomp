#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char *libc_strcpy(char *, char *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_00709AC8(void *);
extern void mp_message_queue_remove(s32, s32);

extern s32 D_003F3D58[];

typedef struct {
    s8 pad[0x3C];
    s8 *f3C;
} Glob;
extern Glob *mp_session;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s8 pad[0xF];
    s8 name[0x1A0 - 0x1B];
} State;

typedef struct Obj {
    s32 f0;
    s32 f4;
    s32 f8;
    s8 pad[0x19C - 0xC];
    struct Obj *f19C;
} Obj;

s32 mp_clan_challenge_game = 0x73;
s32 mp_clan_challenge_target = -1;
Obj *mp_message_queue_head = 0;
u8 D_00220A5C = 0;

/* Sends a clan challenge to a player and remembers it as pending. If a challenge to us was
   awaiting confirmation, sends that challenger a refusal and drops their message. Returns
   whether the send succeeded. */
s32 func_L00_0070A668(s32 game_id, s32 target_id) {
    State request;
    State reply;
    Obj *queued;
    s32 sent;

    request.f0 = D_003F3D58[0];
    request.f4 = 1;
    request.f8 = target_id;
    libc_strcpy(request.name, (char *)mp_session->f3C + 4);
    mp_clan_challenge_game = game_id;
    mp_clan_challenge_target = target_id;
    sent = func_L00_00709AC8(&request);
    if (sent == 0) {
        mp_clan_challenge_game = -1;
        mp_clan_challenge_target = -1;
    } else if (D_00220A5C != 0) {
        queued = mp_message_queue_head;
        if (queued != 0) {
            while (1) {
                if (queued->f0 == D_003F3D58[0]) {
                    reply.f8 = queued->f8;
                    reply.f0 = D_003F3D58[3];
                    reply.f4 = 1;
                    libc_sprintf(reply.name, (s8 *)func_L00_005C9F50(0x33E2),
                                  (s8 *)mp_session->f3C + 4);
                    func_L00_00709AC8(&reply);
                    mp_message_queue_remove(D_003F3D58[0], queued->f8);
                    D_00220A5C = 0;
                    break;
                } else {
                    queued = queued->f19C;
                    if (queued == 0) {
                        break;
                    }
                }
            }
        }
    }
    return sent;
}
