#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"

extern s32 libc_sprintf(char *, const char *, ...);
extern const char *func_0045E850(s32);
extern void func_L00_0070D8B0(void *);
extern void func_L00_0070EBD0(void);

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

extern Glob *D_002234A4;
extern s32 D_L00_003F3D64[];
extern char D_L00_003F3D78[];
extern char D_L00_00220B18[];
extern char D_L00_00220B20[];
s32 mp_clan_challenge_game = -1;
s32 mp_clan_challenge_target = -1;
s32 D_L00_00220AFC = -1;
s32 D_L00_00220B04 = -1;
s32 D_L00_00220B08 = -1;
u8 D_L00_00220B0C = 0;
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
s32 func_L00_0070E668(s32 event, s32 *entry) {
    Request request;
    s32 result = 2;

    if (event == 1) {
        func_L00_0070EBD0();
        D_L00_00220B0C = 0;
    } else if (event == 0) {
        result = 1;
    } else if (*D_002234A4->f3C == -1) {
        request.id = entry[2];
        request.kind = D_L00_003F3D64[0];
        request.type = 1;
        libc_sprintf(request.text, D_L00_00220B20, 0x33E3);
        func_L00_0070D8B0(&request);
    } else if (picked(mp_clan_challenge_target, &mp_clan_challenge_game).on) {
        request.id = entry[2];
        request.kind = D_L00_003F3D64[0];
        request.type = 1;
        libc_sprintf(request.text, D_L00_00220B18, 0x33E2, (char *)D_002234A4->f3C + 4);
        func_L00_0070D8B0(&request);
    } else if (D_L00_00220B10 != 0 || picked(D_L00_00220B08, &D_L00_00220B04).on) {
        request.id = entry[2];
        request.kind = D_L00_003F3D64[0];
        request.type = 1;
        libc_sprintf(request.text, D_L00_00220B18, 0x33E5, (char *)D_002234A4->f3C + 4);
        func_L00_0070D8B0(&request);
    } else if (D_L00_00220B0C != 0) {
        result = 1;
        if (D_L00_00220AFC == entry[2]) {
            result = 2;
        }
    } else {
        D_L00_00220B0C = 1;
        result = 0;
        D_L00_00220AFC = entry[2];
        libc_sprintf(D_L00_003F3D78, func_0045E850(0x33E6), (char *)entry + 0x1B);
    }
    return result;
}
