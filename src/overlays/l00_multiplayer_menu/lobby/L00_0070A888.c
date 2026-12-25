#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"

extern char *libc_strcpy(char *, const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern const char *text_get(s32);
extern void func_L00_00709AC8(void *);
extern void func_L00_0070ADF0(void);

typedef struct {
    s8 pad[0x3C];
    s32 *f3C;
} Glob;

typedef struct {
    s32 kind;
    s32 type;
    s32 id;
    u8 pad[0xF];
    char text[0x185];
} Request;

extern Glob *mp_session;
extern s32 D_003F3D64[];
extern char D_003F3D78[];
s32 mp_clan_challenge_game = -1;
s32 mp_clan_challenge_target = -1;
s32 D_00220A4C = -1;
s32 D_00220A54 = -1;
s32 D_00220A58 = -1;
u8 D_00220A5C = 0;
u8 D_00220A60 = 0;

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
s32 func_L00_0070A888(s32 event, s32 *entry) {
    Request request;
    s32 result = 2;

    if (event == 1) {
        func_L00_0070ADF0();
        D_00220A5C = 0;
    } else if (event == 0) {
        result = 1;
    } else if (*mp_session->f3C == -1) {
        request.id = entry[2];
        request.kind = D_003F3D64[0];
        request.type = 1;
        libc_strcpy(request.text, text_get(0x33E3));
        func_L00_00709AC8(&request);
    } else if (picked(mp_clan_challenge_target, &mp_clan_challenge_game).on) {
        request.id = entry[2];
        request.kind = D_003F3D64[0];
        request.type = 1;
        libc_sprintf(request.text, text_get(0x33E2), (char *)mp_session->f3C + 4);
        func_L00_00709AC8(&request);
    } else if (D_00220A60 != 0 || picked(D_00220A58, &D_00220A54).on) {
        request.id = entry[2];
        request.kind = D_003F3D64[0];
        request.type = 1;
        libc_sprintf(request.text, text_get(0x33E5), (char *)mp_session->f3C + 4);
        func_L00_00709AC8(&request);
    } else if (D_00220A5C != 0) {
        result = 1;
        if (D_00220A4C == entry[2]) {
            result = 2;
        }
    } else {
        D_00220A5C = 1;
        result = 0;
        D_00220A4C = entry[2];
        libc_sprintf(D_003F3D78, text_get(0x33E6), (char *)entry + 0x1B);
    }
    return result;
}
