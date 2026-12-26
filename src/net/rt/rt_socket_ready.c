/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x48]; s32 (*check_ready)(s32, s32 *); } RtSocketApi;
typedef struct { char _p0[8]; s32 connection; s32 kind; char _p10[0x10]; s32 is_ready; } RtStreamSocket;
extern RtSocketApi *rt_socket_api;
s32 rt_socket_is_valid(RtStreamSocket *);
/* Polls a stream socket until it has connected, then reuses the cached ready flag. Returns 0, 2
   for an invalid socket or 0xC355 for another mode. */
s32 rt_socket_ready(RtStreamSocket *socket, s32 *ready) {
    s32 status;
    if (rt_socket_is_valid(socket) == 0) {
        return 2;
    }
    if (socket->kind != 0) {
        return 0xC355;
    }
    if (socket->is_ready == 0) {
        status = rt_socket_api->check_ready(socket->connection, &socket->is_ready);
        if (status != 0) {
            return status;
        }
    }
    *ready = socket->is_ready;
    return 0;
}
