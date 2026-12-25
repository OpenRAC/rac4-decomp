/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type1 {
    char _p0[0xC];
    s32 (*fC)();
};
struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
};

s32 rt_socket_free(void *);
s32 rt_socket_is_valid();
extern Type1 *rt_socket_api;

/* Closes a socket through the driver and releases its record. Does nothing when the socket is
   not valid. */
void rt_socket_close(Type2 *socket) {
    if (rt_socket_is_valid() != 0) {
        rt_socket_api->fC(socket->f8);
        socket->f4 = 0;
        socket->f0 = 0;
        rt_socket_free(socket);
    }
}
