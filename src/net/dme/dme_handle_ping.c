/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 words[2];
} NetAddress;

typedef struct {
    u8 pad0[0x20];
    s32 connected;
} Client;

typedef struct {
    u8 pad0[0x460];
    s32 handle;
} Connection;

typedef struct {
    s32 time;
    u8 index;
    s8 request;
} Ping;

typedef struct {
    Connection *connection;
    s8 kind;
    u8 pad5[3];
    s32 message;
    s32 target;
    u8 pad10[0x24];
    s32 handle;
    s32 size;
    void *payload;
} Request;

typedef struct {
    u8 pad0[0x30];
} Response;

typedef struct {
    NetAddress address;
    s32 port;
    s32 fC;
    void (*answered)(s32, char *, s32);
    s32 started;
    u8 pad18[8];
} Probe;

typedef struct {
    u8 pad0[0x18];
    NetAddress address;
    s32 port;
} State;

extern State *dme_runtime;
extern Probe D_001BB858[];
extern void libc_memset(void *, s32, s32);
extern s32 dme_get_clock_ms(void);
extern s32 dme_room_milliseconds(Connection *);
extern s32 dme_route_message(Request *, Response *, s32);
extern Client *dme_get_client(Connection *, s32);
extern char *rt_address_format(char *, NetAddress);

/* Handles a ping: a request is sent back to the client that it came from, an answer ends the probe that waits for it. */
s32 dme_handle_ping(Connection *connection, s32 index, s32 client, Ping *ping)
{
    if (ping->request != 0) {
        if (connection != 0 && client != 0x100) {
            Client *sender = dme_get_client(connection, client);

            if (sender == 0) {
                return 8;
            }
            if (sender->connected != 0) {
                Ping answer;
                Request request;
                Response response;
                s32 now;

                now = dme_room_milliseconds(connection);
                answer.index = ping->index;
                answer.time = now;
                answer.request = 0;
                libc_memset(&request, 0, sizeof(request));
                request.connection = connection;
                request.kind = -0x80;
                request.target = client;
                request.handle = connection->handle;
                request.message = 1;
                request.size = sizeof(answer);
                request.payload = &answer;
                dme_route_message(&request, &response, 0);
            }
        }
    } else {
        void (*answered)(s32, char *, s32);
        char address[0x10];
        s32 elapsed;

        dme_get_clock_ms();
        answered = D_001BB858[ping->index].answered;
        if (answered != 0) {
            elapsed = dme_get_clock_ms() - D_001BB858[ping->index].started;
            rt_address_format(address, D_001BB858[ping->index].address);
            dme_runtime->address = D_001BB858[ping->index].address;
            dme_runtime->port = D_001BB858[ping->index].port;
            answered(0, address, elapsed);
            D_001BB858[ping->index].answered = 0;
        }
    }
    return 8;
}
