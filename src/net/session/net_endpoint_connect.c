/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 rt_addresses_equal(s64 arg0, s64 arg1);
extern s32 net_endpoint_open_connection(void *arg0, void *arg1, void **arg2);
extern s32 net_connection_accept(void *arg0, void *arg1);

typedef struct __attribute__((packed)) {
    s64 v;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    Type2 f8;
    s32 f10;
    char _p[0x5C - 0x14];
    u16 f5C;
    u16 f5E;
    char _q[0x70 - 0x60];
    s32 f70;
    char _r[0x7C - 0x74];
    s32 f7C;
    s32 f80;
    char _s[0x88 - 0x84];
    s32 f88;
    char _t[0x90 - 0x8C];
} Ent;

typedef struct {
    char _a[8];
    Ent *connections;
    char _b[0x60 - 0xC];
    u32 connection_count;
} NetEndpoint;

typedef struct {
    Type2 f0;
    s32 f8;
    s32 fC;
    u16 f10;
    char _p[0x1C - 0x12];
    s32 f1C;
    s32 f20;
    s32 f24;
} Req;

/* Connects to the address in the request. An incoming connection that matches address, port and
   token is accepted with the request's callbacks; otherwise a new one is opened. */
s32 net_endpoint_connect(NetEndpoint *endpoint, Req *request, Ent **out_connection) {
    s32 result;
    u32 i;
    Ent *connection;

    *out_connection = 0;
    if (endpoint == 0) {
        return 0xD2F2;
    }
    i = 0;
    connection = endpoint->connections;
    if (endpoint->connection_count != 0) {
        do {
            if (connection->f0 == 8) {
                if (rt_addresses_equal(connection->f8.v, request->f0.v) != 0) {
                    if (connection->f10 == request->f8) {
                        if (connection->f5C == request->f10) {
                            s32 a2 = request->fC;
                            s32 b = request->f1C;
                            s32 c = request->f20;
                            s32 a3 = request->f24;
                            *out_connection = connection;
                            connection->f70 = a2;
                            connection->f80 = b;
                            connection->f7C = c;
                            connection->f88 = a3;
                            return net_connection_accept(endpoint, connection);
                        }
                    }
                }
            }
            i++;
            connection++;
        } while (i < endpoint->connection_count);
    }
    result = net_endpoint_open_connection(endpoint, request, out_connection);
    if (result == 0) {
        (*out_connection)->f5E = 0;
    }
    return result;
}
