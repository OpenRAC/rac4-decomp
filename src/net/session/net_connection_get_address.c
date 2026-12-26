/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 a, b; } P8;
typedef struct { char _p[8]; P8 p; s32 port; } Rec;
typedef struct { P8 p; s32 port; } Info;
typedef struct { char _p[0x38]; char *rec; } Own;
/* Writes the address and port of connection `connection`, or the endpoint's own when connection is null. Returns 3
   when the endpoint has none. */
s32 net_connection_get_address(Own *endpoint, Rec *connection, P8 *out_address, s32 *out_port) {
    char *q = 0;
    Info *in;
    if (endpoint == 0) {
        return 0xD2F2;
    }
    if (connection != 0) {
        *out_address = connection->p;
        *out_port = connection->port;
    } else {
        if ((char *)endpoint + 0x2C != 0) {
            q = endpoint->rec;
        }
        if (q == 0) {
            return 3;
        }
        in = (Info *)(q + 8);
        *out_address = in->p;
        *out_port = in->port;
    }
    return 0;
}
