/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef s32 (*Handler)();
typedef struct { void *f0; s32 f4; void *f8; s32 fC; void *f10; s32 f14; void *f18; s32 f1C; void *f20; s32 f24; s32 f28; } LobbyStartSettings;

extern s32 net_lobby_state[];
extern s8 net_msg_1_47_pending_id[];
extern s8 net_msg_1_47_second_pending_id[];
extern s32 D_00169D50;
extern s32 D_00169D54;
extern s32 D_001BC838[];
extern Handler D_001BCA30[];
extern void net_resolve_set_state(s32);
extern s32 net_register_msg_handlers(void);
extern s32 net_slot_system_init(void);

/* Stores the callbacks of a session and opens it once; *error is 0 on success and -1 on failure. */
s32 net_lobby_start(LobbyStartSettings *settings, s32 *error) {
    s32 result;

    if (net_lobby_state[0] == 1) {
        *error = -1;
        return -0x13;
    }
    D_00169D50 = settings->f28;
    D_00169D54 = 0;
    net_resolve_set_state(0);
    D_001BCA30[26] = (Handler)settings->f0;
    D_001BC838[26] = settings->f4;
    D_001BCA30[69] = (Handler)settings->f8;
    D_001BC838[69] = settings->fC;
    D_001BCA30[30] = (Handler)settings->f10;
    D_001BC838[30] = settings->f14;
    D_001BCA30[0] = (Handler)settings->f18;
    D_001BC838[0] = settings->f1C;
    D_001BCA30[49] = (Handler)settings->f20;
    D_001BC838[49] = settings->f24;
    result = net_register_msg_handlers();
    if (net_slot_system_init() != 0 || result != 0) {
        *error = -1;
        return -1;
    }
    net_lobby_state[0] = 1;
    *error = 0;
    net_msg_1_47_pending_id[0] = 0;
    net_msg_1_47_second_pending_id[0] = 0;
    return 0;
}
