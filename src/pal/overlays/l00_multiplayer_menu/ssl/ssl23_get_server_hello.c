/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

/* Reads the 7-byte server hello and switches the connection to SSLv2, SSLv3 or TLS1, or reports an alert. */

typedef struct HelloConnection HelloConnection;
typedef void (*HelloInfoCallback)(HelloConnection *, s32, s32);
typedef void (*HelloEventCallback)(HelloConnection *, s32, s32, s32);

typedef struct {
    u8 pad00[0xC];
    s32 rollback;
    u8 pad10[0x18];
    s32 bufferLeft;
    s32 bufferOffset;
    u8 *buffer;
    u8 pad34[0x38];
    s32 challengeLength;
    u8 challenge[0x70];
    u64 writeSequence;
} HelloV2State;

typedef struct {
    u8 pad00[0x64];
    u8 clientRandom[32];
    u8 pad84[8];
    s32 bufferLeft;
    s32 bufferOffset;
    u8 *buffer;
} HelloV3State;

typedef struct {
    u8 pad00[0x7C];
    HelloInfoCallback infoCallback;
    HelloEventCallback eventCallback;
    s32 eventArg;
} HelloContext;

struct HelloConnection {
    s32 version;
    u8 pad04[4];
    void *method;
    u8 pad0C[0xC];
    s32 rwState;
    u8 pad1C[4];
    s32 (*handshake)(void *);
    u8 pad24[0xC];
    s32 state;
    u8 pad34[4];
    s32 readState;
    void *initBuffer;
    s32 initCount;
    u8 pad44[4];
    u8 *packet;
    s32 packetLength;
    HelloV2State *v2;
    HelloV3State *v3;
    u8 pad58[0x68];
    HelloInfoCallback infoCallback;
    HelloEventCallback eventCallback;
    s32 eventArg;
    u8 padCC[0x10];
    HelloContext *context;
    u8 padE0[0x20];
    u64 options;
    s32 firstPacket;
};

extern void *libc_memcpy(void *, const void *, u32);
extern s32 ERR_put_error(s32 lib, s32 func, s32 reason, s32 file, s32 line);
extern s32 ssl23_read_bytes(HelloConnection *connection, u32 length);
extern s32 func_L00_004FDF60(HelloConnection *connection);
extern void func_L00_004FE038(HelloConnection *connection);
extern void func_L00_004FE388(HelloConnection *connection);
extern s32 func_L00_005174C0(void *, s32);
extern s32 ssl2_setup_buffers(HelloConnection *connection);
extern s32 ssl2_grow_read_buffer(HelloConnection *connection, s32 size);
extern void *func_L00_004FC290(void);
extern s32 func_L00_00501048(HelloConnection *connection, s32 attach);
extern void *func_L00_00502550(void);
extern void *func_L00_005088B8(void);
extern s32 ssl_get_new_session(HelloConnection *connection, s32 session);
extern s32 SSL_connect(void *connection);

/* Reads the first bytes of the server reply, picks SSLv2, SSLv3 or TLS from them and switches
   the connection to that method, or records an alert or protocol error. Returns the handshake
   result or -1. */
s32 ssl23_get_server_hello(HelloConnection *connection)
{
    u8 header[8];
    u8 *p;
    s32 n;
    s32 challengeLength;
    s32 i;
    HelloInfoCallback info;
    HelloEventCallback event = NULL;
    s32 eventArg = 0;

    if (connection->eventCallback != NULL) {
        event = connection->eventCallback;
        eventArg = connection->eventArg;
    } else if (connection->context->eventCallback != NULL) {
        event = connection->context->eventCallback;
        eventArg = connection->context->eventArg;
    }

    n = ssl23_read_bytes(connection, 7);
    if (n != 7) {
        return n;
    }
    p = connection->packet;
    libc_memcpy(header, p, n);

    if ((p[0] & 0x80) && p[2] == 4 && p[5] == 0 && p[6] == 2) {
        if (connection->options & 0x01000000) {
            if (event != NULL) {
                event(connection, 0x4004, 0, eventArg);
            }
            ERR_put_error(0x14, 0x77, 0x102, 0, 0);
            goto err;
        }
        if (connection->v2 == NULL) {
            if (!func_L00_004FDF60(connection)) {
                goto err;
            }
        } else {
            func_L00_004FE038(connection);
        }
        if (connection->options & 2) {
            challengeLength = 0x10;
        } else {
            challengeLength = 0x20;
        }
        i = (32 < challengeLength) ? 32 : challengeLength;
        connection->v2->challengeLength = i;
        libc_memcpy(connection->v2->challenge, &connection->v3->clientRandom[32 - i], i);
        if (connection->v3 != NULL) {
            func_L00_004FE388(connection);
        }
        if (!func_L00_005174C0(connection->initBuffer, 0x800)) {
            if (event != NULL) {
                event(connection, 0x4004, 0, eventArg);
            }
            ERR_put_error(0x14, 0x77, 0x807, 0, 0);
            goto err;
        }
        connection->state = 0x1020;
        connection->v2->rollback = 1;
        if (!ssl2_setup_buffers(connection)) {
            goto err;
        }
        if (!ssl2_grow_read_buffer(connection, n + 0x12C)) {
            goto err;
        }
        connection->packetLength = n;
        connection->readState = 0xF0;
        connection->packet = connection->v2->buffer;
        libc_memcpy(connection->packet, header, n);
        connection->v2->bufferLeft = n;
        connection->v2->bufferOffset = 0;
        connection->v2->writeSequence = 1;
        connection->method = func_L00_004FC290();
        connection->handshake = SSL_connect;
    } else if (p[0] == 0x16 && p[1] == 3 && (p[2] == 0 || p[2] == 1) && p[5] == 2) {
        if (!func_L00_00501048(connection, 1)) {
            goto err;
        }
        connection->state = 0x1120;
        connection->readState = 0xF0;
        connection->packetLength = n;
        connection->packet = connection->v3->buffer;
        libc_memcpy(connection->packet, header, n);
        connection->v3->bufferLeft = n;
        connection->v3->bufferOffset = 0;
        if (p[2] == 0 && !(connection->options & 0x02000000)) {
            connection->version = 0x300;
            connection->method = func_L00_00502550();
        } else if (p[2] == 1 && !(connection->options & 0x04000000)) {
            connection->version = 0x301;
            connection->method = func_L00_005088B8();
        } else {
            if (event != NULL) {
                event(connection, 0x4004, 0, eventArg);
            }
            ERR_put_error(0x14, 0x77, 0x102, 0, 0);
            goto err;
        }
        connection->handshake = SSL_connect;
    } else if (p[0] == 0x15 && p[1] == 3 && (p[2] == 0 || p[2] == 1) && p[3] == 0 && p[4] == 2) {
        if (connection->infoCallback != NULL) {
            info = connection->infoCallback;
        } else {
            info = connection->context->infoCallback;
        }
        i = p[5];
        if (info != NULL) {
            info(connection, 0x4004, (i << 8) | p[6]);
        }
        if (event != NULL) {
            event(connection, 0x4004, (i << 8) | p[6], eventArg);
        }
        connection->rwState = 1;
        ERR_put_error(0x14, 0x77, p[6] + 1000, 0, 0);
        goto err;
    } else {
        ERR_put_error(0x14, 0x77, 0xFC, 0, 0);
        goto err;
    }

    connection->initCount = 0;
    if (!ssl_get_new_session(connection, 0)) {
        goto err;
    }
    connection->firstPacket = 1;
    return SSL_connect(connection);
err:
    return -1;
}
