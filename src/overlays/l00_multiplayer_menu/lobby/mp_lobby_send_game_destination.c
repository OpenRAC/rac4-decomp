#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_L00_00709AC8();
extern char D_00220B90[];
extern char D_00220BA0[];
extern s32 D_003F41F0[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type1;

/* Sends a player the game destination: two ids and a password, in one of two formats depending
   on whether there is a password. */
void mp_lobby_send_game_destination(s32 player_id, s32 channel_id, s32 game_id, s32 locked, s32 password) {
    Type1 request;

    request.f0 = D_003F41F0[0];
    request.f4 = 1;
    request.f8 = player_id;
    if (locked != 0) {
        libc_sprintf(request.f1B, D_00220B90, channel_id, game_id, password);
    } else {
        libc_sprintf(request.f1B, D_00220BA0, channel_id, game_id, password);
    }
    func_L00_00709AC8(&request);
}
