/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_socket_list[];

/* Copies an open reply status into the matching socket and marks it ready on success. Returns 0. */
s32 net_apply_open_reply(s32 *reply) {
    char *socket;
    s32 status;

    for (socket = (char *)net_socket_list[0]; socket != 0; ) {
        if (*(s32 *)(socket + 0x10) == reply[1]) {
            status = reply[2];
            *(s32 *)(socket + 0x8) = status;
            if (status == 0) {
                *(s32 *)(socket + 0xC) = 1;
            }
            socket = 0;
        } else {
            socket = *(char **)(socket + 0x3C);
        }
    }
    return 0;
}
