/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Socket Socket;

typedef struct {
    u8 pad0[0x3C];
    s32 (*window)(Socket *);
    u8 pad40[4];
    s32 (*kind)(Socket *);
} SocketMethods;

struct Socket {
    u8 pad0[8];
    SocketMethods *methods;
    s32 connection;
    u8 f10[0x7C - 0x10];
    s32 buffer;
};

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Settings;

typedef struct {
    s32 id;
    s32 f4;
    s32 f8;
} Connection;

typedef struct {
    u8 pad0[8];
    s64 address;
} Peer;

typedef union {
    s64 value;
    s32 words[2];
} __attribute__((packed)) PackedAddress;

extern char D_0019C8C0[];
extern u32 D_0016E4C8;
extern void libc_memset(void *, s32, s32);
extern s32 dme_ring_init(void *, s64, s32);
extern s32 func_01EA6D50(void *);
extern s32 func_01EA7538(void);
extern s32 rt_socket_create(Connection *, PackedAddress, s32, Settings *);
extern s32 dme_heap_alloc(s32 *, u64);
extern void func_01EED528(s32);
extern void assert_fail(char *, s32);

/* Opens the connection of a socket to a peer with the settings of its kind and gives it a receive buffer; returns 1 when all went well. */
s32 func_01EF5388(Socket *socket, Peer *peer, s32 port)
{
    Settings settings;
    Connection connection;
    u8 scratch[0x28] __attribute__((aligned(16)));
    s32 failed;
    s32 window = socket->methods->window(socket);

    if (port <= 0) {
        assert_fail(D_0019C8C0, 0x142);
    }
    if (peer == 0) {
        assert_fail(D_0019C8C0, 0x143);
    }
    libc_memset(&settings, 0, 0x10);
    settings.f0 = 0;
    settings.f4 = 0x200;
    settings.f8 = window;
    switch (socket->methods->kind(socket)) {
    case 0:
        assert_fail(D_0019C8C0, 0x151);
        break;
    case 1:
        settings.fC = 0;
        break;
    case 2:
        settings.fC = 1;
        break;
    case 3:
        break;
    case 0xFF: /* The disc's tests show one more label here; its value does not. */
    default:
        assert_fail(D_0019C8C0, 0x160);
        break;
    }
    *(s64 *)scratch = peer->address;
    connection.id = 0;
    *(PackedAddress *)(scratch + 0x20) = *(PackedAddress *)scratch;
    failed = rt_socket_create(&connection, *(PackedAddress *)(scratch + 0x20), port, &settings);
    socket->connection = connection.id;
    peer->address = *(s64 *)scratch;
    if (failed != 0) {
        return 0;
    }
    func_01EA7538();
    socket->buffer = 0;
    if (dme_heap_alloc(&socket->buffer, D_0016E4C8) != 0) {
        func_01EED528(0x22);
        return 0;
    }
    dme_ring_init(socket->f10, (s32)D_0016E4C8, socket->buffer);
    func_01EA6D50(socket->f10);
    return 1;
}
