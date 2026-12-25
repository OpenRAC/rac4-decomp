#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 voice_headset_is_open(void);
extern s32 dme_my_index(s32 arg0, s32 arg1);
extern void func_L00_00709AC8(void *);

extern char D_00220BC0[];
extern char D_00220BD0[];
extern s32 D_003F41D8[];
extern s32 D_172160[];

s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_id = 0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type1;

typedef struct {
    s8 a;
    s8 b;
} Two;

/* Sends the answer to a lobby state message: an accept carries the headset flag, local player
   count, lobby id and connection index, otherwise a refusal. */
void mp_lobby_send_state_reply(s32 player_id, s32 accept) {
    Type1 request;
    s32 dme_index;

    request.f0 = D_003F41D8[0];
    request.f4 = 1;
    request.f8 = player_id;
    if (accept != 0) {
        dme_index = -1;
        if (mp_lobby_destination_kind == 1) {
            dme_my_index((s32)&dme_index, D_172160[3]);
        }
        libc_sprintf(request.f1B, D_00220BC0,
                      voice_headset_is_open() != 0 ? 0x2B : 0x2D,
                      D_172160[5] == 1 ? 0x31 : 0x32,
                      mp_lobby_id, dme_index);
    } else {
        *(Two *)request.f1B = *(Two *)D_00220BD0;
    }
    func_L00_00709AC8(&request);
}
