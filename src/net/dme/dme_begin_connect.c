/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 dme_join_session(void *arg0, void *arg1, void *arg2);
extern s32 dme_open_peer(void *arg0, void *arg1, void *arg2);
extern s32 net_latency_reset(void);
extern s32 dme_room_clock_running[];

/* Starts a connection from the settings and the target that follows them: target types 1, 3 and
   4 open a server connection and type 2 a peer connection. Writes the status into result and
   returns it; 0x2F when the key generator is already taken. */
s32 dme_begin_connect(u8 *settings, u8 *result) {
    u8 *target;
    s32 target_type;

    if (result == NULL) {
        return 0x17;
    }
    if (*(s32 *)(settings + 0xA4) == 0) {
        *(s32 *)(result + 4) = 0x17;
        return 0x17;
    }
    *(s32 *)(result + 4) = 3;
    *(s32 *)result = 1;
    if (settings == NULL) {
        *(s32 *)(result + 4) = 0x17;
        return 0x17;
    }
    if (*(s32 *)settings == 0) {
        *(s32 *)(result + 4) = 0x26;
        return 0x26;
    }
    if (*(s32 *)(settings + 0x158) != 0) {
        if (dme_room_clock_running[0] != 0) {
            *(s32 *)(result + 4) = 0x2F;
            return 0x2F;
        }
        net_latency_reset();
        dme_room_clock_running[0] = 1;
    }
    target = settings + 8;
    target_type = *(s32 *)target;
    if (target_type == 1 || target_type == 3 || target_type == 4) {
        *(s32 *)(result + 4) = dme_join_session(settings, target, result);
    } else if (target_type == 2) {
        *(s32 *)(result + 4) = dme_open_peer(settings, target, result);
    } else {
        *(s32 *)(result + 4) = 0x17;
    }
    return *(s32 *)(result + 4);
}
