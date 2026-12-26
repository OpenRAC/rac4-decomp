#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"

extern s32 *mp_session;
extern s32 D_00172284[];

extern char *libc_strcpy(char *, char *);
extern void net_leave_game(void);
extern void net_set_last_result(s32 val);
extern s32 net_get_last_result(void);
extern void net_game_set_world_id(s32 val);
extern void net_set_game_creator(u8 val);
extern s32 net_send_request_1_49(u8 *arg0);

/* Leaves the current game: clears the world id and team channel state, then sends two leave
   requests for the local player. Returns 0 and records error 4 if either fails. */
s32 mp_game_leave(void) {
    u8 request[0x20];
    s32 *lobby;
    s32 name;
    s32 ok = 1;

    lobby = mp_session;
    name = lobby[25];
    net_leave_game();
    net_set_game_creator(0);
    net_game_set_world_id(-1);
    D_00172284[0] = -1;
    libc_strcpy((char *)request, (char *)name);
    *(s32 *)(request + 0x14) = 2;
    net_set_last_result(net_send_request_1_49(request));
    if (net_get_last_result() != 0) {
        lobby[4] = 4;
        if (lobby[5] == 0) {
            lobby[5] = 4;
        }
        ok = 0;
    }
    *(s32 *)(request + 0x14) = 1;
    net_set_last_result(net_send_request_1_49(request));
    if (net_get_last_result() != 0) {
        lobby[4] = 4;
        if (lobby[5] == 0) {
            lobby[5] = 4;
        }
        ok = 0;
    }
    return ok;
}
