#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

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
    char s[0x16];
} Name;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    Name f1B;
    char pad[0x185 - 0x16];
} Type2;

extern s32 func_L00_00709AC8(void *);

extern Type1 mp_lobby_slots[];
extern s32 mp_lobby_message_types[];
extern Name D_004B78F0;
extern u8 mp_lobby_status_text[];
extern s32 D_003F41B8[];
extern u8 mp_lobby_destination_password;
s32 mp_lobby_reply_tries[1] = {4};
u8 D_00220B0A = 0;
s32 mp_lobby_id = -1;
u8 D_00220B14 = 0;
u8 D_00220B15 = 0;
s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_channel_id = -1;
s32 mp_lobby_destination_channel = -1;
s32 mp_lobby_destination_game = -1;
u8 mp_lobby_destination_locked = 0;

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

static __inline__ void reset_state(void) {
    s32 i;
    s32 none;

    reset_slot(&mp_lobby_slots[0]);
    none = -1;
    mp_lobby_status_text[0] = 0;
    D_00220B0A = 0;
    for (i = 4; i >= 0; i--) {
        D_003F41B8[i] = none;
    }
    D_00220B14 = 0;
    D_00220B15 = 0;
    mp_lobby_destination_kind = 0;
    mp_lobby_channel_id = -1;
    mp_lobby_destination_channel = -1;
    mp_lobby_destination_game = -1;
    mp_lobby_id = -1;
    mp_lobby_destination_locked = 0;
    mp_lobby_destination_password = 0;
}

/* Sends each other member a disband message and resets the lobby state. Returns 0 if any send
   failed. */
s32 mp_lobby_disband(void) {
    Type2 request;
    Type1 *p;
    s32 result = 1;
    s32 i;

    i = 1;
    do {
        p = &mp_lobby_slots[i];
        if (p->f0 != -1) {
            request.f0 = mp_lobby_message_types[7];
            request.f4 = 1;
            request.f8 = p->f0;
            request.f1B = D_004B78F0;
            if (func_L00_00709AC8(&request) != 0) {
                reset_slot(p);
            } else {
                result = 0;
            }
        }
        i++;
    } while (i < 5);

    reset_state();
    return result;
}
