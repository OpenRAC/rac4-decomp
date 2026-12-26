#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_my_index(void *arg0, s32 arg1);
extern u8 online_session_state[];
extern u8 local_client_index[];

/* Connect completion callback: on success records the local client id and marks the state
   connected (0xA); otherwise sets state 0xB (failed). */
void net_on_connect_done(s32 *result) {
    u8 *client_info;
    u8 *state;

    if (result == 0 || *result != 0) {
        *(s32 *)online_session_state = 0xB;
        return;
    }
    client_info = local_client_index;
    state = client_info - 0x10;
    if (dme_my_index(client_info, *(s32 *)(state + 8)) != 0) {
        *(s32 *)(client_info - 0x10) = 0xB;
        return;
    }
    *(s32 *)(client_info - 0x10) = 0xA;
    state[0x265] = 1;
    *(s32 *)(*(s32 *)(state + 0x1C) * 4 + 0x218 + (s32)local_client_index) = *(s32 *)(state + 0x10);
    *(u8 *)(*(s32 *)(state + 0x10) + 0x6B9 + (s32)local_client_index) = state[0x1C];
    *(s32 *)(state + 0x1C) = *(s32 *)(state + 0x1C) + 1;
}
