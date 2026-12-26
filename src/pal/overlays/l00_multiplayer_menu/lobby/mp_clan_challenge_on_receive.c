#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 libc_sprintf(char *, const char *, ...);
extern const char *text_get(s32);
extern void mp_message_send(void *);
extern void mp_clan_challenge_show_confirm(void);

typedef struct {
    s8 pad[0x3C];
    s32 *clan;
} MpSessionData;

typedef struct {
    s32 kind;
    s32 type;
    s32 id;
    u8 pad[0xF];
    char text[0x185];
} Request;

extern MpSessionData *mp_session_pal;
extern s32 mp_clan_challenge_unavailable_message_type[];
extern char mp_clan_challenge_text[];
extern char D_L00_00220B18[];
extern char D_L00_00220B20[];
s32 mp_clan_challenge_game = -1;
s32 mp_clan_challenge_target = -1;
s32 mp_clan_incoming_challenge_id = -1;
s32 mp_clan_challenge_accepted_game_id = -1;
s32 mp_clan_challenge_accepted_world_id = -1;
u8 mp_clan_incoming_challenge_prompted = 0;
u8 D_L00_00220B10 = 0;

typedef struct {
    u8 on;
} Flag;

static inline Flag picked(s32 first, const s32 *second) {
    Flag valid;

    valid.on = 0;
    if (first != -1) {
        valid.on = *second != -1;
    }
    return valid;
}

/* Handles an incoming clan challenge: replies that we cannot accept when we have no clan or are
   already busy, otherwise asks for confirmation on the first press and keeps the message on
   later ones. Returns the menu action code. */
s32 mp_clan_challenge_on_receive(s32 event, s32 *entry) {
    Request request;
    s32 result = 2;

    if (event == 1) {
        mp_clan_challenge_show_confirm();
        mp_clan_incoming_challenge_prompted = 0;
    } else if (event == 0) {
        result = 1;
    } else if (*mp_session_pal->clan == -1) {
        request.id = entry[2];
        request.kind = mp_clan_challenge_unavailable_message_type[0];
        request.type = 1;
        libc_sprintf(request.text, D_L00_00220B20, 0x33E3);
        mp_message_send(&request);
    } else if (picked(mp_clan_challenge_target, &mp_clan_challenge_game).on) {
        request.id = entry[2];
        request.kind = mp_clan_challenge_unavailable_message_type[0];
        request.type = 1;
        libc_sprintf(request.text, D_L00_00220B18, 0x33E2, (char *)mp_session_pal->clan + 4);
        mp_message_send(&request);
    } else if (D_L00_00220B10 != 0 || picked(mp_clan_challenge_accepted_world_id, &mp_clan_challenge_accepted_game_id).on) {
        request.id = entry[2];
        request.kind = mp_clan_challenge_unavailable_message_type[0];
        request.type = 1;
        libc_sprintf(request.text, D_L00_00220B18, 0x33E5, (char *)mp_session_pal->clan + 4);
        mp_message_send(&request);
    } else if (mp_clan_incoming_challenge_prompted != 0) {
        result = 1;
        if (mp_clan_incoming_challenge_id == entry[2]) {
            result = 2;
        }
    } else {
        mp_clan_incoming_challenge_prompted = 1;
        result = 0;
        mp_clan_incoming_challenge_id = entry[2];
        libc_sprintf(mp_clan_challenge_text, text_get(0x33E6), (char *)entry + 0x1B);
    }
    return result;
}
