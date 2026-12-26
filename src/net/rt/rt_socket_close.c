/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct RtSocketApi RtSocketApi;
typedef struct RtSocketCloseRecord RtSocketCloseRecord;
struct RtSocketApi {
    char _p0[0xC];
    s32 (*close_socket)();
};
struct RtSocketCloseRecord {
    s32 is_allocated;
    s32 is_open;
    s32 connection;
};

s32 rt_socket_free(void *);
s32 rt_socket_is_valid();
extern RtSocketApi *rt_socket_api;

/* Closes a socket through the driver and releases its record. Does nothing when the socket is
   not valid. */
void rt_socket_close(RtSocketCloseRecord *socket) {
    if (rt_socket_is_valid() != 0) {
        rt_socket_api->close_socket(socket->connection);
        socket->is_open = 0;
        socket->is_allocated = 0;
        rt_socket_free(socket);
    }
}
