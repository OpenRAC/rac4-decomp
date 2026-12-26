#include "common.h"
#include "names/game.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 online_session_state[];
extern s32 juggernaut_dme_message_type[];
extern s32 juggernaut_player_receive(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void dme_send_app(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1);

/* Passes a flag byte from the device block to `dme_send_app` when its word at 0x258 is zero, then calls `juggernaut_player_receive` with the same byte's address. */
void juggernaut_send_player(void *arg0) {
    u8 local;
    u8 *dev;

    dev = online_session_state;
    local = *(u8 *)((u8 *) arg0 + 0x2F10);
    if (*(s32 *)(dev + 0x258) == 0) {
        dme_send_app(*(u8 *)(dev + 0x7F8) | 0x40, *(s32 *)(dev + 0x8), -1, juggernaut_dme_message_type[0], 1, &local);
    }
    juggernaut_player_receive(0, 0, 0, (s32) &local);
}
