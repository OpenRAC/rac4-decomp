/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u64 v;
} __attribute__((packed)) U64Pk;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Options;

typedef struct {
    u64 v;
    u64 f8;
} Address;

typedef struct {
    s8 name[0x100];
    U64Pk server;
    s32 callback;
} Query;

typedef struct {
    s32 socket;
    u8 f4[8];
    U64Pk server;
    u8 packet[0x200];
    s32 size;
    u16 id;
    s32 f21C;
    s32 callback;
} Lookup;

typedef struct {
    u8 pad00[0x50];
    void (*f50)(Address *);
    s32 (*f54)(u64);
} Driver;

extern Driver *D_00167F34;
extern Lookup D_001B2188;

extern s32 func_0011A518(void *, s32, s32);
extern s32 func_01EA75F8(Lookup *, u64, s32, Options *);
extern s32 func_01EA76E8(s32);
extern s32 func_01EA7830(s32, u64, s32, void *, s32, s32 *);
extern s32 func_01EA80F8(Lookup *, s8 *);
extern s32 func_01EA88A0(s32);
extern s32 func_01EAB270(void *);

/* Starts the lookup of a host name at the given server: one at a time; the answer goes to the query's callback. */
s32 func_01EA7F50(Query *query) {
    Options options;
    Address address;
    s32 sent = 0;
    s32 result;

    if (query == 0) {
        return 2;
    }
    if (query->callback == 0) {
        return 2;
    }
    if (query->name[0] == 0) {
        return 2;
    }
    if (D_00167F34->f54(query->server.v) != 0) {
        return 2;
    }
    if (D_001B2188.callback == 0) {
        D_001B2188.callback = query->callback;
        if (func_01EA88A0(query->name[0]) != 0 || D_00167F34->f54(query->server.v) != 0) {
            func_0011A518(&D_001B2188, 0, 0x224);
            return 2;
        }
        D_001B2188.server = query->server;
        func_0011A518(&options, 0, 0x10);
        options.f0 = 1;
        options.f4 = 0x200;
        D_00167F34->f50(&address);
        result = func_01EA75F8(&D_001B2188, address.v, 0, &options);
        if (result != 0) {
            func_0011A518(&D_001B2188, 0, 0x224);
            return result;
        }
        func_01EA80F8(&D_001B2188, query->name);
        result = func_01EA7830(D_001B2188.socket, D_001B2188.server.v, 0x35, D_001B2188.packet, D_001B2188.size, &sent);
        if (result != 0) {
            func_01EA76E8(D_001B2188.socket);
            func_0011A518(&D_001B2188, 0, 0x224);
            return result;
        }
        func_01EAB270(D_001B2188.f4);
        D_001B2188.f21C = 0;
        return 0;
    }
    return 0xC357;
}
