/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct HttpsConnection HttpsConnection;
struct HttpsConnection {
    char _p0[0x8AC4];
    s32 secure_session;
};

extern s32 (*https_link_destroy_hook)(s32);

/* Releases the connection's secure session handle and clears it. */
void https_connection_close_session(HttpsConnection *connection) {
    https_link_destroy_hook(connection->secure_session);
    connection->secure_session = 0;
}
