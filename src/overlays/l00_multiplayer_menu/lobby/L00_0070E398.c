#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type2;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_00709AC8(void *);
extern void func_L00_0070D1F0(void);

extern char D_00220B30[];
extern Type1 mp_lobby_slots[];
extern s32 D_003F41E8[];
s32 mp_lobby_id = 0;
s32 mp_lobby_reply_tries[1] = {4};

static __inline__ void reset_slot(Type1 *p) {
    p->f0 = -1;
    p->f4 = 0;
    p->f8 = 0;
    p->fC = -1;
    p->f10 = 0;
    p->f20 = 0;
    p->f24 = -1;
    p->f28 = mp_lobby_reply_tries[0];
}

/* Removes a player from the lobby: sends them the removal message carrying the lobby id and
   empties their slot. */
s32 func_L00_0070E398(s32 player_id) {
    Type2 request;
    s32 i;
    s32 result = 0;
    s32 none;

    for (i = 0; i < 5; i++) {
        if (player_id == mp_lobby_slots[i].f0) {
            break;
        }
    }
    none = -1;
    i = i == 5 ? none : i;
    if (i != none) {
        request.f0 = D_003F41E8[0];
        request.f4 = 1;
        request.f8 = player_id;
        libc_sprintf(request.f1B, D_00220B30, mp_lobby_id);
        result = func_L00_00709AC8(&request);

        reset_slot(&mp_lobby_slots[i]);
        func_L00_0070D1F0();
    }
    return result;
}
