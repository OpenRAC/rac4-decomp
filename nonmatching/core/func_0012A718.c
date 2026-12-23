/* Not matching yet: SIZE ours 532 / disc 512 (tools/try_func.py func_0012A718 --diff). Not part of the build. */
typedef struct {
    u8 pad0[0x14];
    void *paddr;
    s32 rpcId;
    void *client;
    s32 number;
    s32 sendSize;
    void *receive;
    s32 receiveSize;
    s32 mode;
    void *server;
} RpcPacket;

typedef struct {
    RpcPacket *packet;
    s32 rpcId;
    s32 semaphore;
    u8 padC[8];
    void *buffer;
    s32 gp;
    void *callback;
    void *argument;
    void *server;
} RpcClient;

typedef struct {
    s32 count;
    s32 maxCount;
    s32 initCount;
    s32 waitThreads;
    s32 attr;
    const char *option;
} SemaphoreSetup;

/* The compiler has no name for the global pointer. */
static __inline__ s32 get_gp(void) {
    s32 value;
    __asm__("move %0,$28" : "=r"(value));
    return value;
}

extern u8 D_001A7AC0[];
extern const char D_00193008[];
extern s32 func_00126BA0(SemaphoreSetup *);
extern s32 func_00126BB0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_00129B18(u32, void *, s32, void *, void *, s32);
extern void func_00129CE0(void *, s32);
extern RpcPacket *func_00129F58(void *);
extern void func_0012A000(RpcPacket *);

/* Call function number of the bound server on the other processor: send sendSize bytes and take
 * receiveSize back. Bit 0 of mode does not wait, bit 1 skips the cache write-back. Return 0, -1
 * without a free packet, -2 when it is not sent or -3 without a semaphore. */
s32 func_0012A718(RpcClient *client, s32 number, s32 mode, void *send, s32 sendSize, void *receive,
                  s32 receiveSize, void *callback, void *argument) {
    RpcPacket *packet;
    SemaphoreSetup setup;

    packet = func_00129F58(D_001A7AC0);
    if (packet == 0) {
        return -1;
    }
    client->argument = argument;
    client->rpcId = packet->rpcId;
    client->packet = packet;
    client->callback = callback;
    client->gp = get_gp();
    packet->number = number;
    packet->sendSize = sendSize;
    packet->receive = receive;
    packet->receiveSize = receiveSize;
    packet->paddr = packet;
    packet->client = client;
    packet->server = client->server;
    if (!(mode & 2)) {
        if (send == receive) {
            func_00129CE0(send, sendSize < receiveSize ? receiveSize : sendSize);
        } else {
            if (sendSize > 0) {
                func_00129CE0(send, sendSize);
            }
            if (receiveSize > 0) {
                func_00129CE0(receive, receiveSize);
            }
        }
    }
    if (mode & 1) {
        if (callback == 0) {
            packet->mode = 0;
        } else {
            packet->mode = 1;
        }
        client->semaphore = -1;
        if (func_00129B18(0x8000000A, packet, 0x40, send, client->buffer, sendSize) != 0) {
            return 0;
        }
        func_0012A000(packet);
        return -2;
    }
    setup.initCount = 0;
    setup.maxCount = 1;
    setup.option = D_00193008;
    client->semaphore = func_00126BA0(&setup);
    if (client->semaphore < 0) {
        func_0012A000(packet);
        return -3;
    }
    packet->mode = 1;
    if (func_00129B18(0x8000000A, packet, 0x40, send, client->buffer, sendSize) == 0) {
        func_00126BB0(client->semaphore);
        func_0012A000(packet);
        return -2;
    }
    func_00126BE0(client->semaphore);
    func_00126BB0(client->semaphore);
    return 0;
}
