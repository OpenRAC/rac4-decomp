/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x48]; s32 (*f48)(s32, s32 *); } Ctx;
typedef struct { char _p0[8]; s32 f8; s32 fC; char _p10[0x10]; s32 f20; } Obj;
extern Ctx *rt_socket_api;
s32 rt_socket_is_valid(Obj *);
/* Polls a stream socket until it has connected, then reuses the cached ready flag. Returns 0, 2
   for an invalid socket or 0xC355 for another mode. */
s32 rt_socket_ready(Obj *socket, s32 *ready) {
    s32 status;
    if (rt_socket_is_valid(socket) == 0) {
        return 2;
    }
    if (socket->fC != 0) {
        return 0xC355;
    }
    if (socket->f20 == 0) {
        status = rt_socket_api->f48(socket->f8, &socket->f20);
        if (status != 0) {
            return status;
        }
    }
    *ready = socket->f20;
    return 0;
}
